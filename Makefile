CC ?= clang
CFLAGS ?= -std=c23 -O2
BUILD_DIR ?= tmp
BATT ?= $(BUILD_DIR)/batt
CLANG_TIDY ?= $(shell command -v clang-tidy 2>/dev/null || (command -v brew >/dev/null 2>&1 && echo "$$(brew --prefix llvm)/bin/clang-tidy"))
CPPCHECK ?= $(shell command -v cppcheck 2>/dev/null)

COMPILER_SRCS := $(wildcard compiler/batt.toml compiler/*.bt compiler/*/*.bt compiler/assets/* modules/*/* modules/*/*/* effects/*/* effects/*/*/* platforms/sys/* platforms/sys/impl/*)
EFFECT_SRCS := effects/cli/impl/cli.c effects/fs/impl/fs.c effects/proc/impl/proc.c effects/env/impl/env.c
BOOTSTRAP_SRCS := $(wildcard bootstrap/*.c)
BOOTSTRAP_HDRS := $(wildcard bootstrap/*.h bootstrap/embeds/*)

.PHONY: all bootstrap selfhost test test-combo test-rewrite test-rewrite-random lint loc update-bootstrap clean

all: $(BATT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Stage 0: build seed compiler directly from checked-in C23 bootstrap sources (no Go needed)
$(BUILD_DIR)/batt_stage0: $(BOOTSTRAP_SRCS) $(BOOTSTRAP_HDRS) $(EFFECT_SRCS) platforms/sys/impl/sys.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I bootstrap $(BOOTSTRAP_SRCS) $(EFFECT_SRCS) platforms/sys/impl/sys.c -o $@

# Real file target: only rebuilds tmp/batt when compiler/ or platforms/sys/ changes
$(BATT): $(BUILD_DIR)/batt_stage0 $(COMPILER_SRCS)
	$(BUILD_DIR)/batt_stage0 build -o $(BATT) compiler

bootstrap: $(BATT)

# 3-stage self-hosting fixed-point verification
selfhost: $(BATT)
	rm -rf $(BUILD_DIR)/s1 $(BUILD_DIR)/s2 $(BUILD_DIR)/s3
	$(BATT) build -o $(BUILD_DIR)/batt_s2 compiler
	$(BUILD_DIR)/batt_s2 build -o $(BUILD_DIR)/batt_s3 compiler
	$(BATT) emit -o $(BUILD_DIR)/s1 compiler
	$(BUILD_DIR)/batt_s2 emit -o $(BUILD_DIR)/s2 compiler
	$(BUILD_DIR)/batt_s3 emit -o $(BUILD_DIR)/s3 compiler
	diff -ru $(BUILD_DIR)/s1 $(BUILD_DIR)/s2
	diff -ru $(BUILD_DIR)/s2 $(BUILD_DIR)/s3
	@echo "SELF-HOST FIXED POINT OK"

# Run full batt-native test suite (includes 3-stage self-host fixed-point check)
# and the two below
test: $(BATT)
	$(BATT) run tests/e2e -- $(BATT)
	$(BATT) run tests/combo -- $(BATT)
	$(BATT) run tests/rewrite -- $(BATT)

# Every combination of what the specification names together, one small program each
test-combo: $(BATT)
	$(BATT) run tests/combo -- $(BATT)

# Correct programs with one place changed: the compiler has to stay well-behaved, and
# a program written in another way that means the same has to do the same
test-rewrite: $(BATT)
	$(BATT) run tests/rewrite -- $(BATT)

# The same with other changes every time, before a release
SEED ?= $(shell date +%s)
test-rewrite-random: $(BATT)
	$(BATT) run tests/rewrite -- $(BATT) 3000 $(SEED) 2000

# Run C23 linters (clang-tidy + cppcheck) on bootstrap/, effects/, and platforms/sys/impl/sys.c
JOBS ?= $(shell getconf _NPROCESSORS_ONLN 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
lint:
	@test -x "$(CLANG_TIDY)" || { echo "error: clang-tidy not found (install llvm)"; exit 1; }
	@test -x "$(CPPCHECK)" || { echo "error: cppcheck not found (install cppcheck)"; exit 1; }
	printf '%s\n' $(BOOTSTRAP_SRCS) $(EFFECT_SRCS) platforms/sys/impl/sys.c | xargs -P $(JOBS) -I {} "$(CLANG_TIDY)" {} -- -std=c23 -I bootstrap
	"$(CPPCHECK)" -j $(JOBS) --std=c23 --enable=warning,performance,portability --suppress=missingIncludeSystem --error-exitcode=1 -I bootstrap $(BOOTSTRAP_SRCS) $(EFFECT_SRCS) platforms/sys/impl/sys.c
	"$(CPPCHECK)" -j $(JOBS) --std=c23 --enable=style --suppress=missingIncludeSystem --suppress=unusedStructMember --suppress-xml=effects/cli/impl/cppcheck-suppressions.xml --error-exitcode=1 -I bootstrap $(EFFECT_SRCS) platforms/sys/impl/sys.c

# Count repository lines of code using examples/loc
LOC_TARGETS ?= compiler modules effects platforms examples docs tests bootstrap CHANGELOG.md Makefile
loc: $(BATT)
	$(BATT) run examples/loc -- $(LOC_TARGETS)

# Regenerate bootstrap C23 seed from current compiler/
update-bootstrap: $(BATT)
	rm -rf bootstrap/*.c bootstrap/*.h bootstrap/embeds
	$(BATT) emit -o bootstrap compiler
	@echo "Updated bootstrap/ split C23 sources"

clean:
	rm -rf $(BUILD_DIR)/batt $(BUILD_DIR)/batt_stage0 $(BUILD_DIR)/batt_s1 $(BUILD_DIR)/batt_s2 $(BUILD_DIR)/batt_s3 $(BUILD_DIR)/s1 $(BUILD_DIR)/s2 $(BUILD_DIR)/s3 $(BUILD_DIR)/s1.* $(BUILD_DIR)/s2.* $(BUILD_DIR)/s3.* $(BUILD_DIR)/e2e_work_* $(BUILD_DIR)/combo_work_* $(BUILD_DIR)/rewrite_work_*
