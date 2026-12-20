# RF-SH4-03 Engineering Report

PROJECT:       RF-SH4-03 — C++20 Compatibility Layer
REPOSITORY:    ljrseals-dev/refactored-waffle
BASE BRANCH:   main
BASE COMMIT:   73fe706ae0fb3694671096031add90f9ac4cf4e5 (RF-SH4-03 prompt PR #2 merge)
WORK BRANCH:   feat/rf-sh4-03-cpp20-abi-wrapper
PULL REQUEST:  NOT CREATED YET
HEAD COMMIT:   see branch after final commit; do not infer a SHA

## Reconnaissance

Inspected the live `main` versions of:
- `include/ninja.h`
- `include/sg_xpt.h`
- `src/ninja/plane_parallel.c`
- `tests/test_parallel.c`
- `Makefile`
- `.github/workflows/ci.yml`
- `README.md`
- `docs/engineering/RF-SH4-02-ENGINEERING-REPORT.md`
- RF-SH4-03 prompt from PR #2

The public C entry point is `Bool njIsParallelPL2PL(NJS_PLANE*, NJS_PLANE*)`.
The production implementation remains C99. The optional adapter uses the
existing mutable C parameter types to avoid casting away const.

## Implementation

- Added `include/ninja_cpp20.hpp`: header-only, `noexcept`, allocation-free
  call-through in `ninja::geometry`.
- Added conventional C linkage guards around exported function declarations
  in `include/ninja.h`; C structure layout and function signature unchanged.
- Added `tests/test_cpp20.cpp`: edge corpus plus 100,000 deterministic
  randomized direct-C versus C++ wrapper parity pairs.
- Added `tests/header_c99.c`: C99 public-header compile smoke test.
- Extended Makefile with separate CXX/CXXFLAGS, C object + C++20 test link,
  `cpp20-test`, and `cpp20-abi` symbol inspection.
- Extended CI with independent GCC and Clang C++20 legs and sanitizer
  validation.
- Updated README with commands and scope.

## Validation

Implementation status: WRITTEN.
Local test execution: NOT RUN in this authoring session.
GCC C99: NOT RUN here; CI pending.
Clang C99: NOT RUN here; CI pending.
GCC C++20 mixed-language link/parity: NOT RUN here; CI pending.
Clang C++20 mixed-language link/parity: NOT RUN here; CI pending.
C ABI nm inspection: NOT RUN here; CI pending.
ASan/UBSan: NOT RUN here; CI pending.
SH-4 cross-compilation: NOT RUN.
FIPR/FSRRA disassembly: NOT RUN.
Dreamcast/emulator benchmark: NOT RUN.

## Compatibility notes

The C++ adapter accepts non-const `NJS_PLANE&` because the established C
API takes mutable pointers. The current C implementation does not mutate
the planes, but the wrapper does not pretend the legacy signature is
const-correct. It forwards to the exact C symbol and does not implement
parallelism independently.

The C++ test compares wrapper results against direct calls to the same C
function. It validates linkage and adapter parity, not independent numeric
correctness; the existing RF-SH4-02 double-precision differential suite
remains the numeric oracle.

## Remaining gates

1. Verify Makefile targets from a clean host build.
2. Inspect GCC and Clang workflow results for the exact PR head SHA.
3. Resolve any compiler/test failures before requesting merge.
4. Keep all SH-4 target evidence explicitly NOT RUN until produced by
   the actual SH-4 toolchain and hardware/emulator.

FINAL STATUS: IMPLEMENTATION WRITTEN — VALIDATION PENDING.
