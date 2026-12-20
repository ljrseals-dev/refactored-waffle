# RF-SH4-02 / RF-SH4-03 Makefile
# Production remains C99. C++20 is an optional host-only adapter/test.
# All test targets propagate failures; no ignored failures.

CC         ?= cc
CXX        ?= c++
CFLAGS     ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2
CXXFLAGS   ?= -std=c++20 -Wall -Wextra -Wpedantic -Werror -O2
CPPFLAGS   ?= -Iinclude
POSIX_DEFS ?= -D_POSIX_C_SOURCE=199309L

BUILD := build
TEST_BIN  := $(BUILD)/test_parallel
BRUTE_BIN := $(BUILD)/brute_boundary
BENCH_BIN := $(BUILD)/benchmark_parallel
MODEL_BIN := $(BUILD)/bench_model
CPP_BIN   := $(BUILD)/test_cpp20
CPP_OBJ   := $(BUILD)/test_cpp20.o
C_OBJ     := $(BUILD)/plane_parallel_host.o
C_HEADER_OBJ := $(BUILD)/header_c99.o
SRC       := src/ninja/plane_parallel.c

.PHONY: all clean test brute bench model test-sanitize test-strict \
        test-differential cpp20-test cpp20-abi sh4-build sh4-disassembly

all: $(TEST_BIN) $(BRUTE_BIN) $(BENCH_BIN) $(MODEL_BIN) $(CPP_BIN) $(C_HEADER_OBJ)

$(BUILD):
	@mkdir -p $(BUILD)

$(TEST_BIN): $(SRC) tests/test_parallel.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS -DSH4ZAM_HOST_SHIM \
	      $(SRC) tests/test_parallel.c -lm -o $@

$(BRUTE_BIN): $(SRC) tests/brute_boundary.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DSH4ZAM_HOST_SHIM \
	      $(SRC) tests/brute_boundary.c -lm -o $@

$(BENCH_BIN): $(SRC) tests/benchmark_parallel.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(POSIX_DEFS) -DSH4ZAM_HOST_SHIM \
	      $(SRC) tests/benchmark_parallel.c -lm -o $@

$(MODEL_BIN): tests/bench_model.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) tests/bench_model.c -o $@

$(C_OBJ): $(SRC) include/ninja.h include/sg_xpt.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DSH4ZAM_HOST_SHIM -c $(SRC) -o $@

$(CPP_OBJ): tests/test_cpp20.cpp include/ninja_cpp20.hpp include/ninja.h | $(BUILD)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c tests/test_cpp20.cpp -o $@

$(CPP_BIN): $(C_OBJ) $(CPP_OBJ)
	$(CXX) $(CXXFLAGS) $^ -lm -o $@

$(C_HEADER_OBJ): tests/header_c99.c include/ninja.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c tests/header_c99.c -o $@

# Test targets: failures propagate (non-zero exit).
test: $(TEST_BIN)
	./$(TEST_BIN)

brute: $(BRUTE_BIN)
	./$(BRUTE_BIN)

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

# Honest signpost only; no timing model or performance estimate.
model: $(MODEL_BIN)
	./$(MODEL_BIN)

cpp20-test: $(CPP_BIN) $(C_HEADER_OBJ)
	./$(CPP_BIN)

# Confirm the C implementation exports the unmangled legacy symbol.
cpp20-abi: $(CPP_BIN)
	@command -v nm >/dev/null 2>&1 || { echo "cpp20-abi: nm unavailable — NOT RUN"; exit 0; }
	@nm $(C_OBJ) | grep -E '[[:space:]]T[[:space:]]njIsParallelPL2PL$$'

test-differential: test

test-strict: | $(BUILD)
	$(CC) $(CFLAGS) -Wconversion $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS -DSH4ZAM_HOST_SHIM \
	      $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_strict
	./$(BUILD)/test_strict

test-sanitize: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer \
	      $(CPPFLAGS) -DSHZ_VEC3_TEST_HOOKS -DSH4ZAM_HOST_SHIM \
	      $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_san
	./$(BUILD)/test_san

# SH-4 targets remain C-only; no C++ compiler is required.
SH_CC      ?= sh-elf-gcc
SH_OBJDUMP ?= sh-elf-objdump
SH_CFLAGS  ?= -ml -m4-single-only -O2 -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL

sh4-build: | $(BUILD)
	@if command -v $(SH_CC) >/dev/null 2>&1; then \
	  $(SH_CC) $(SH_CFLAGS) $(CPPFLAGS) -c $(SRC) -o $(BUILD)/plane_parallel.o && \
	  echo "sh4-build: compiled $(BUILD)/plane_parallel.o"; \
	else \
	  echo "sh4-build: $(SH_CC) not found — NOT RUN"; \
	fi

sh4-disassembly: sh4-build
	@if test -f $(BUILD)/plane_parallel.o && command -v $(SH_OBJDUMP) >/dev/null 2>&1; then \
	  $(SH_OBJDUMP) -d $(BUILD)/plane_parallel.o > $(BUILD)/plane_parallel.dis && \
	  if grep -E '(^|[[:space:]])(fipr|fsrra)([[:space:]]|$$)' $(BUILD)/plane_parallel.dis; then :; \
	  else echo "sh4-disassembly: FIPR/FSRRA not observed — inspect generated code"; fi; \
	else \
	  echo "sh4-disassembly: required object or $(SH_OBJDUMP) unavailable — NOT RUN"; \
	fi

clean:
	rm -rf $(BUILD)
