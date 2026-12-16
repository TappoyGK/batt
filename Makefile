CC ?= clang
CFLAGS ?= -std=c23 -O2
BUILD_DIR ?= tmp
BATT ?= $(BUILD_DIR)/batt

COMPILER_SRCS := $(wildcard compiler/*.bh compiler/*.bt compiler/*/*.bt platforms/sys/* platforms/sys/impl/*)

.PHONY: all bootstrap selfhost test loc update-bootstrap clean

all: $(BATT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Stage 0: build seed compiler directly from checked-in C23 bootstrap source (no Go needed)
$(BUILD_DIR)/batt_stage0: bootstrap/batt.c bootstrap/sys.h platforms/sys/impl/sys.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I bootstrap bootstrap/batt.c platforms/sys/impl/sys.c -o $@

# Real file target: only rebuilds tmp/batt when compiler/ or platforms/sys/ changes
$(BATT): $(BUILD_DIR)/batt_stage0 $(COMPILER_SRCS)
	$(BUILD_DIR)/batt_stage0 build -P platforms -o $(BATT) compiler/main.bt

bootstrap: $(BATT)

# 3-stage self-hosting fixed-point verification
selfhost: $(BATT)
	$(BATT) build -P platforms -o $(BUILD_DIR)/batt_s2 compiler/main.bt
	$(BUILD_DIR)/batt_s2 build -P platforms -o $(BUILD_DIR)/batt_s3 compiler/main.bt
	$(BATT) emit platforms/sys/sys.bp > $(BUILD_DIR)/s1.h
	$(BUILD_DIR)/batt_s2 emit platforms/sys/sys.bp > $(BUILD_DIR)/s2.h
	$(BUILD_DIR)/batt_s3 emit platforms/sys/sys.bp > $(BUILD_DIR)/s3.h
	$(BATT) emit -P platforms compiler/main.bt > $(BUILD_DIR)/s1.c
	$(BUILD_DIR)/batt_s2 emit -P platforms compiler/main.bt > $(BUILD_DIR)/s2.c
	$(BUILD_DIR)/batt_s3 emit -P platforms compiler/main.bt > $(BUILD_DIR)/s3.c
	diff -u $(BUILD_DIR)/s1.h $(BUILD_DIR)/s2.h
	diff -u $(BUILD_DIR)/s2.h $(BUILD_DIR)/s3.h
	diff -u $(BUILD_DIR)/s1.c $(BUILD_DIR)/s2.c
	diff -u $(BUILD_DIR)/s2.c $(BUILD_DIR)/s3.c
	@echo "SELF-HOST FIXED POINT OK"

# Run full Go-free test suite (includes 3-stage self-host fixed-point check)
test: $(BATT)
	bash tests/run_tests.sh $(BATT)

# Count repository lines of code using examples/loc
LOC_TARGETS ?= compiler platforms examples docs tests CHANGELOG.md Makefile
loc: $(BATT)
	$(BATT) run -P examples examples/loc/loc.bt -- $(LOC_TARGETS)

# Regenerate bootstrap C23 seed from current compiler/
update-bootstrap: $(BATT)
	$(BATT) emit platforms/sys/sys.bp > bootstrap/sys.h
	$(BATT) emit -P platforms compiler/main.bt > bootstrap/batt.c
	@echo "Updated bootstrap/sys.h and bootstrap/batt.c"

clean:
	rm -rf $(BUILD_DIR)/batt $(BUILD_DIR)/batt_stage0 $(BUILD_DIR)/batt_s1 $(BUILD_DIR)/batt_s2 $(BUILD_DIR)/batt_s3 $(BUILD_DIR)/s1.* $(BUILD_DIR)/s2.* $(BUILD_DIR)/s3.*
