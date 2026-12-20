CC       ?= cc
CFLAGS   ?= -std=c99 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -Iinclude

BUILD := build
TEST_BIN  := $(BUILD)/test_parallel
BRUTE_BIN := $(BUILD)/brute_boundary
BENCH_BIN := $(BUILD)/benchmark_parallel

SRC := src/ninja/plane_parallel.c

.PHONY: all clean test brute bench test-sanitize test-strict test-differential sh4-build sh4-disassembly

all: $(TEST_BIN) $(BRUTE_BIN) $(BENCH_BIN)

$(BUILD):
	@mkdir -p $(BUILD)

$(TEST_BIN): $(SRC) tests/test_parallel.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS \
	      $(SRC) tests/test_parallel.c -lm -o $@

$(BRUTE_BIN): $(SRC) tests/brute_boundary.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SRC) tests/brute_boundary.c -lm -o $@

$(BENCH_BIN): $(SRC) tests/benchmark_parallel.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) \
	      $(SRC) tests/benchmark_parallel.c -lm -o $@

# Failure propagation: NO `|| true`
test: $(TEST_BIN)
	./$(TEST_BIN)

brute: $(BRUTE_BIN)
	./$(BRUTE_BIN)

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

test-differential: test

test-strict: | $(BUILD)
	$(CC) $(CFLAGS) -Wpedantic -Werror \
	      $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS \
	      $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_strict
	./$(BUILD)/test_strict

test-sanitize: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer \
	      $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS \
	      $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_san
	./$(BUILD)/test_san

SH_CC     ?= sh-elf-gcc
SH_OBJDUMP ?= sh-elf-objdump
SH_CFLAGS ?= -ml -m4-single-only -O2 -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL

sh4-build: | $(BUILD)
	@command -v $(SH_CC) >/dev/null || { \
	   echo "sh4-build: $(SH_CC) not found — NOT RUN"; exit 0; }
	$(SH_CC) $(SH_CFLAGS) $(CPPFLAGS) -c $(SRC) -o $(BUILD)/plane_parallel.o
	@echo "sh4-build: compiled"

sh4-disassembly: sh4-build
	@command -v $(SH_OBJDUMP) >/dev/null || { \
	   echo "sh4-disassembly: $(SH_OBJDUMP) not found — NOT RUN"; exit 0; }
	$(SH_OBJDUMP) -d $(BUILD)/plane_parallel.o > $(BUILD)/plane_parallel.dis
	@grep -E '\b(fipr|fsrra)\b' $(BUILD)/plane_parallel.dis | head -5 \
	   || echo "sh4-disassembly: FIPR/FSRRA not observed — see analysis doc"

clean:
	rm -rf $(BUILD)
