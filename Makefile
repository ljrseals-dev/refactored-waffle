# RF-SH4-01 host build / test / bench / model
# For real SH-4 use the project's kos-cc / sh-elf-gcc toolchain.

CC       ?= cc
CFLAGS   ?= -std=c99 -Wall -Wextra -O2
INCLUDES  = -Iinclude
DEFINES   = -DSHZ_VEC3_TEST_HOOKS

SRC       = src/ninja/plane_parallel.c include/math_stubs.c
TEST_SRC  = tests/test_parallel.c
BRUTE_SRC = tests/brute_boundary.c
BENCH_SRC = tests/benchmark_parallel.c
MODEL_SRC = tests/bench_model.c

BUILD     = build
TEST_BIN  = $(BUILD)/test_parallel
BRUTE_BIN = $(BUILD)/brute_boundary
BENCH_BIN = $(BUILD)/benchmark_parallel
MODEL_BIN = $(BUILD)/bench_model

.PHONY: all test brute model bench clean dirs

all: test brute model

dirs:
	@mkdir -p $(BUILD)

$(TEST_BIN): $(SRC) $(TEST_SRC) | dirs
	$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) $^ -lm -o $@

$(BRUTE_BIN): $(SRC) $(BRUTE_SRC) | dirs
	$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) $^ -lm -o $@

$(BENCH_BIN): $(SRC) $(BENCH_SRC) | dirs
	$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) $^ -lm -o $@

$(MODEL_BIN): $(MODEL_SRC) | dirs
	$(CC) $(CFLAGS) $^ -o $@

test: $(TEST_BIN)
	@echo "=== Running regression suite ==="
	@./$(TEST_BIN) || true

brute: $(BRUTE_BIN)
	@echo "=== Running brute-force boundary sweep ==="
	@./$(BRUTE_BIN) || true

model: $(MODEL_BIN)
	@echo "=== SH-4 cycle model (NOT hardware) ==="
	@./$(MODEL_BIN)

bench: $(BENCH_BIN)
	@echo "=== Host micro-benchmark (NOT SH-4) ==="
	@./$(BENCH_BIN)

clean:
	rm -rf $(BUILD)

# Example SH-4 cross-compile (adjust to real toolchain)
# sh-elf-gcc -ml -m4-single-only -O2 -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL \
#   -Iinclude src/ninja/plane_parallel.c -c -o build/plane_parallel.o
# sh-elf-objdump -d build/plane_parallel.o | grep -E 'fsrra|fipr|fsqrt|fdiv'
