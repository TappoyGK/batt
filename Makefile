CC ?= clang
CFLAGS ?= -std=c23 -O2
BUILD_DIR ?= tmp
BATT ?= $(BUILD_DIR)/batt

COMPILER_SRCS := $(wildcard compiler/batt.toml compiler/*.bh compiler/*.bt compiler/*/*.bt compiler/assets/* platforms/sys/* platforms/sys/impl/*)
BOOTSTRAP_SRCS := $(wildcard bootstrap/*.c)
BOOTSTRAP_HDRS := $(wildcard bootstrap/*.h bootstrap/embeds/*)

.PHONY: all bootstrap selfhost test loc update-bootstrap clean

all: $(BATT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Stage 0: build seed compiler directly from checked-in C23 bootstrap sources (no Go needed)
$(BUILD_DIR)/batt_stage0: $(BOOTSTRAP_SRCS) $(BOOTSTRAP_HDRS) platforms/sys/impl/sys.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I bootstrap $(BOOTSTRAP_SRCS) platforms/sys/impl/sys.c -o $@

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

# Run full Go-free test suite (includes 3-stage self-host fixed-point check)
test: $(BATT)
	bash tests/run_tests.sh $(BATT)

# Count repository lines of code using examples/loc
LOC_TARGETS ?= compiler platforms examples docs tests CHANGELOG.md Makefile
loc: $(BATT)
	$(BATT) run examples/loc -- $(LOC_TARGETS)

# Regenerate bootstrap C23 seed from current compiler/
update-bootstrap: $(BATT)
	rm -rf bootstrap/*.c bootstrap/*.h bootstrap/embeds
	$(BATT) emit -o bootstrap compiler
	@echo "Updated bootstrap/ split C23 sources"

clean:
	rm -rf $(BUILD_DIR)/batt $(BUILD_DIR)/batt_stage0 $(BUILD_DIR)/batt_s1 $(BUILD_DIR)/batt_s2 $(BUILD_DIR)/batt_s3 $(BUILD_DIR)/s1 $(BUILD_DIR)/s2 $(BUILD_DIR)/s3 $(BUILD_DIR)/s1.* $(BUILD_DIR)/s2.* $(BUILD_DIR)/s3.*
