# RF-SH4-02 Engineering Report

PROJECT:       RF-SH4-02
REPOSITORY:    ljrseals-dev/refactored-waffle
BASE BRANCH:   main
BASE COMMIT:   c36264eef246ae00c10861326c65aab1406320d3
WORK BRANCH:   fix/rf-sh4-02-ci-and-sh4-skip
PULL REQUEST:  https://github.com/ljrseals-dev/refactored-waffle/pull/1
PR STATUS:     OPEN — NOT MERGED

## Repair contents

- Restored `tests/bench_model.c` as an honest NOT RUN signpost.
- Restored `MODEL_BIN`, the `model` target, and inclusion in `all`.
- Updated README quick-start and language/ABI notes.
- Corrected reconnaissance and design documents to distinguish the stub from a real SH-4 cycle model.
- Retained the C99 production ABI; no unapproved C-to-C++ conversion was made.

## Evidence status

HOST TESTS:              NOT RUN for the latest repair head in this record
GCC / CLANG CI:          NOT REPORTED for latest repair head
ASAN / UBSAN:            NOT REPORTED for latest repair head
SH-4 CROSS-COMPILATION:  NOT RUN
FIPR / FSRRA DISASSEMBLY: NOT RUN
DREAMCAST BENCHMARK:     NOT RUN
CYCLE MODEL:             NOT IMPLEMENTED; explanatory stub only
C++ MIGRATION:           NOT PERFORMED; ABI scope requires confirmation

Earlier successful CI runs validate only the exact commit SHAs named in their run records. They do not automatically validate this later repair head.

FINAL STATUS: PARTIAL — repair branch updated; current-head CI and target evidence pending.
