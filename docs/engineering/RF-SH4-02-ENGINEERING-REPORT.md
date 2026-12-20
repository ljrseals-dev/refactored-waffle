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

CI RUN #9 (50681023436): PASS on source/docs head c5a9181ef7951b9c53be8738164fcbe12384ed6b
HOST GCC:                PASS — build, 1M differential, boundary, strict warnings
HOST CLANG:              PASS — build, differential, boundary
ASAN / UBSAN:            PASS — 1M differential suite, no findings in run #9
SH-4 WORKFLOW JOB:       PASS as a job; compiler/object/objdump steps NOT RUN
SH-4 CROSS-COMPILATION:  NOT RUN
FIPR / FSRRA DISASSEMBLY: NOT RUN
DREAMCAST BENCHMARK:     NOT RUN
CYCLE MODEL:             NOT IMPLEMENTED; explanatory stub only
C++ MIGRATION:           NOT PERFORMED; ABI scope requires confirmation

Run #9 validates the exact source head shown above. The subsequent CI workflow change adds execution of `make model`; its own run is required to validate that added workflow step.

FINAL STATUS: PARTIAL — repair branch updated; current-head CI and target evidence pending.
