# RF-SH4-04 host validation and SH-4 cross-build targets.
CC ?= cc
CXX ?= c++
NM ?= nm
SH_CC ?= sh-elf-gcc
SH_OBJDUMP ?= sh-elf-objdump
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2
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
SH4_CFLAGS ?= -ml -m4-single-only -O2 -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL
SH4_CPPFLAGS = -I$(SH4ZAM_INCLUDE) $(CPPFLAGS)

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
	$(CC) $(CFLAGS) -fsanitize=undefined -fno-sanitize-recover=all $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_ubsan
	./$(BUILD)/test_ubsan

MSAN_CC ?= clang
test-msan: | $(BUILD)
	@if ! command -v $(MSAN_CC) >/dev/null 2>&1; then echo "test-msan: $(MSAN_CC) unavailable — NOT RUN"; exit 0; fi
	$(MSAN_CC) $(CFLAGS) -fsanitize=memory -fno-sanitize-recover=all -fno-omit-frame-pointer $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_msan
	./$(BUILD)/test_msan

test-32bit: | $(BUILD)
	@if ! command -v gcc >/dev/null 2>&1; then echo "test-32bit: gcc unavailable — NOT RUN"; exit 0; fi
	@if ! printf 'int main(void){return 0;}\n' | gcc -m32 -x c - -o $(BUILD)/probe32 >/dev/null 2>&1; then echo "test-32bit: 32-bit compiler/runtime unavailable — NOT RUN"; exit 0; fi
	gcc $(CFLAGS) -m32 $(CPPFLAGS) $(TEST_DEFS) $(SRC) tests/test_parallel.c -lm -o $(BUILD)/test_32
	./$(BUILD)/test_32

BE_CC ?= s390x-linux-gnu-gcc
test-big-endian: | $(BUILD)
	@if ! command -v $(BE_CC) >/dev/null 2>&1; then echo "test-big-endian: $(BE_CC) unavailable — NOT RUN"; exit 0; fi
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

# Requires real target SDK headers; include path precedes the host shim.
sh4-build: | $(BUILD)
	@rm -f $(BUILD)/plane_parallel.o
	@if ! command -v $(SH_CC) >/dev/null 2>&1; then echo "sh4-build: $(SH_CC) unavailable — NOT RUN"; exit 0; fi
	@if test -z "$(SH4ZAM_INCLUDE)" || test ! -f "$(SH4ZAM_INCLUDE)/sg_xpt.h"; then echo "sh4-build: set SH4ZAM_INCLUDE to real target SDK headers — NOT RUN"; exit 0; fi
	$(SH_CC) $(SH4_CFLAGS) $(SH4_CPPFLAGS) -c $(SRC) -o $(BUILD)/plane_parallel.o
	@echo "sh4-build: compiled $(BUILD)/plane_parallel.o"

sh4-disassembly: sh4-build
	@if test ! -f $(BUILD)/plane_parallel.o; then echo "sh4-disassembly: target object unavailable — NOT RUN"; exit 0; fi
	@if ! command -v $(SH_OBJDUMP) >/dev/null 2>&1; then echo "sh4-disassembly: $(SH_OBJDUMP) unavailable — NOT RUN"; exit 0; fi
	$(SH_OBJDUMP) -d $(BUILD)/plane_parallel.o > $(BUILD)/plane_parallel.dis
	@echo "--- FIPR / FSRRA ---"
	@if grep -nE '(^|[[:space:]])(fipr|fsrra)([[:space:]]|$$)' $(BUILD)/plane_parallel.dis; then :; else echo "No FIPR/FSRRA observed"; fi
	@echo "--- FSQRT / FDIV ---"
	@if grep -nE '(^|[[:space:]])(fsqrt|fdiv)([[:space:]]|$$)' $(BUILD)/plane_parallel.dis; then :; else echo "No FSQRT/FDIV observed"; fi
	@sha256sum $(BUILD)/plane_parallel.o

clean:
	rm -rf $(BUILD)
