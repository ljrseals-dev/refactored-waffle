# RF-SH4-05 compiler qualification and evidence-gated SH-4 targets.
CC ?= cc
CXX ?= c++
NM ?= nm
SH_CC ?= sh-elf-gcc
SH_OBJDUMP ?= sh-elf-objdump
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2 -fno-fast-math -ffp-contract=off
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -Werror -O2
CPPFLAGS ?= -Iinclude
POSIX_DEFS ?= -D_POSIX_C_SOURCE=199309L
BUILD := build
SRC := src/ninja/plane_parallel.c
HOST_DEFS := -DSH4ZAM_HOST_SHIM
TEST_DEFS := $(HOST_DEFS) -DSHZ_VEC3_TEST_HOOKS
TEST_BIN := $(BUILD)/test_parallel
BRUTE_BIN := $(BUILD)/brute_boundary
BENCH_BIN := $(BUILD)/benchmark_parallel
MODEL_BIN := $(BUILD)/bench_model
CXX_OBJ := $(BUILD)/plane_parallel_c.o
CXX_TEST := $(BUILD)/test_cpp20_compat
SH4ZAM_INCLUDE ?=
SH4_CFLAGS ?= -std=c99 -ml -m4-single-only -O2 -fno-fast-math -ffp-contract=off -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL
SH4_CPPFLAGS = -I$(SH4ZAM_INCLUDE) $(CPPFLAGS)
CC_32 ?= gcc
BE_CC ?= s390x-linux-gnu-gcc

.PHONY: all clean test brute bench model test-sanitize test-ubsan test-msan test-strict test-strict-ext test-differential test-32bit test-big-endian cxx-test sh4-build sh4-disassembly
all: $(TEST_BIN) $(BRUTE_BIN) $(BENCH_BIN) $(MODEL_BIN)
$(BUILD):
	@mkdir -p $(BUILD)

$(TEST_BIN): $(SRC) tests/test_parallel.c include/ninja.h include/sg_xpt.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $@
$(BRUTE_BIN): $(SRC) tests/brute_boundary.c include/ninja.h include/sg_xpt.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(HOST_DEFS) $(SRC) tests/brute_boundary.c -lm -o $@
$(BENCH_BIN): $(SRC) tests/benchmark_parallel.c include/ninja.h include/sg_xpt.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(POSIX_DEFS) $(HOST_DEFS) $(SRC) tests/benchmark_parallel.c -lm -o $@
$(MODEL_BIN): tests/bench_model.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $< -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)
brute: $(BRUTE_BIN)
	./$(BRUTE_BIN)
bench: $(BENCH_BIN)
	./$(BENCH_BIN)
model: $(MODEL_BIN)
	./$(MODEL_BIN)
test-differential: test

test-strict: | $(BUILD)
	$(CC) $(CFLAGS) -Wconversion $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_strict
	./$(BUILD)/test_strict

test-strict-ext: | $(BUILD)
	$(CC) $(CFLAGS) -Wconversion -fno-fast-math -ffp-contract=off -fno-sanitize-recover=all $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_strict_ext
	./$(BUILD)/test_strict_ext

test-sanitize: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_san
	./$(BUILD)/test_san

test-ubsan: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=undefined -fno-sanitize-recover=all -fno-omit-frame-pointer $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_ubsan
	./$(BUILD)/test_ubsan

MSAN_CC ?= clang
test-msan: | $(BUILD)
	@if ! command -v $(MSAN_CC) >/dev/null 2>&1; then echo "BLOCKED: MemorySanitizer compiler $(MSAN_CC) unavailable"; if test "$(MSAN_REQUIRED)" = "1"; then exit 2; else exit 0; fi; fi
	$(MSAN_CC) $(CFLAGS) -fsanitize=memory -fno-sanitize-recover=all -fno-omit-frame-pointer $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_msan
	./$(BUILD)/test_msan

test-32bit: | $(BUILD)
	@if ! command -v $(CC_32) >/dev/null 2>&1; then echo "BLOCKED: 32-bit compiler $(CC_32) unavailable"; if test "$(32BIT_REQUIRED)" = "1"; then exit 2; else exit 0; fi; fi
	@if ! printf 'int main(void){return 0;}\n' | $(CC_32) -m32 -x c - -o $(BUILD)/probe32 >/dev/null 2>&1; then echo "BLOCKED: 32-bit compiler/runtime unavailable"; if test "$(32BIT_REQUIRED)" = "1"; then exit 2; else exit 0; fi; fi
	$(CC_32) $(CFLAGS) -m32 $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_32
	./$(BUILD)/test_32

test-big-endian: | $(BUILD)
	@if ! command -v $(BE_CC) >/dev/null 2>&1; then echo "BLOCKED: big-endian compiler $(BE_CC) unavailable"; if test "$(BE_REQUIRED)" = "1"; then exit 2; else exit 0; fi; fi
	$(BE_CC) $(CFLAGS) $(CPPFLAGS) $(HOST_DEFS) -c $(SRC) -o $(BUILD)/plane_parallel_be.o
	$(BE_CC) $(CFLAGS) $(CPPFLAGS) $(HOST_DEFS) -c tests/brute_boundary.c -o $(BUILD)/brute_boundary_be.o

$(CXX_OBJ): $(SRC) include/ninja.h include/sg_xpt.h | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(HOST_DEFS) -c $(SRC) -o $@
$(CXX_TEST): $(CXX_OBJ) tests/test_cpp20_compat.cpp include/ninja_cpp20.hpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) tests/test_cpp20_compat.cpp $(CXX_OBJ) -lm -o $@
cxx-test: $(CXX_TEST)
	./$(CXX_TEST)
	@$(NM) -g $(CXX_OBJ) | grep -Eq '[[:space:]]T[[:space:]]_?njIsParallelPL2PL$$'
	@echo "C ABI symbol: PASS (unmangled njIsParallelPL2PL)"

# Real SH4ZAM headers must precede the repository's host-only include/sg_xpt.h.
sh4-build: | $(BUILD)
	@rm -f $(BUILD)/plane_parallel.o $(BUILD)/sh4-includes.txt
	@if ! command -v $(SH_CC) >/dev/null 2>&1; then echo "BLOCKED: $(SH_CC) unavailable"; if test "$(SH4_REQUIRED)" = "1"; then exit 2; else echo "NOT RUN"; exit 0; fi; fi
	@if test -z "$(SH4ZAM_INCLUDE)" || test ! -f "$(SH4ZAM_INCLUDE)/sg_xpt.h"; then echo "BLOCKED: SH4ZAM_INCLUDE must identify the real target SDK sg_xpt.h"; if test "$(SH4_REQUIRED)" = "1"; then exit 2; else echo "NOT RUN"; exit 0; fi; fi
	$(SH_CC) $(SH4_CFLAGS) $(SH4_CPPFLAGS) -H -c $(SRC) -o $(BUILD)/plane_parallel.o 2>$(BUILD)/sh4-includes.txt
	@grep -F "$(SH4ZAM_INCLUDE)" $(BUILD)/sh4-includes.txt >/dev/null || { echo "FAILED: compiler include trace did not select SH4ZAM_INCLUDE"; exit 2; }
	@echo "sh4-build: compiled against requested SH4ZAM include path"

sh4-disassembly: sh4-build
	@if test ! -f $(BUILD)/plane_parallel.o; then echo "BLOCKED: SH-4 target object unavailable"; if test "$(SH4_REQUIRED)" = "1"; then exit 2; else echo "NOT RUN"; exit 0; fi; fi
	@if ! command -v $(SH_OBJDUMP) >/dev/null 2>&1; then echo "BLOCKED: $(SH_OBJDUMP) unavailable"; if test "$(SH4_REQUIRED)" = "1"; then exit 2; else echo "NOT RUN"; exit 0; fi; fi
	$(SH_OBJDUMP) -drwC $(BUILD)/plane_parallel.o > $(BUILD)/plane_parallel.dis
	@echo "--- SH-4 instruction occurrences ---"
	@grep -nE '(^|[[:space:]])(fipr|fsrra|fsqrt|fdiv)([[:space:]]|$$)' $(BUILD)/plane_parallel.dis || true
	@sha256sum $(BUILD)/plane_parallel.o $(BUILD)/plane_parallel.dis

clean:
	rm -rf $(BUILD)
