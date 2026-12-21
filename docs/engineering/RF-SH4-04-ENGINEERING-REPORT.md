# RF-SH4-04 Engineering Report

Repository: `ljrseals-dev/refactored-waffle`
Branch: `feat/rf-sh4-04-toolchain-and-strictness`
Base: `2d675a26f3443d73607ba6987d4e2783fbe29fa6`
Final commit: PENDING
Pull request: PENDING

## Scope

Host compiler strictness, sanitizers, C++20 ABI assertions, big-endian
cross-compilation probe, 32-bit host test, and a KallistiOS SH-4 launcher.
The production C99 source is intentionally untouched. The benchmark model
remains the honest NOT RUN stub.

## Evidence status

All new execution outcomes are pending exact-head CI.

| Gate | Status |
|---|---|
| Main baseline and feature branch | VERIFIED |
| C99 source unchanged by this milestone | VERIFIED by intended scope; verify PR diff |
| GCC 13 host tests | NOT RUN |
| Clang 18 host tests | NOT RUN |
| ASan/UBSan | NOT RUN |
| Standalone UBSan | NOT RUN |
| MemorySanitizer | NOT RUN |
| Strict FP/conversion | NOT RUN |
| C++20 ABI compile/runtime test | WRITTEN — NOT RUN |
| 32-bit host test | NOT RUN |
| Big-endian cross-compile | NOT RUN |
| SH-4 cross-compile | BLOCKED: KOS compiler and real SH4ZAM headers required |
| SH-4 disassembly | NOT RUN |
| FIPR/FSRRA | NOT VERIFIED |
| Dreamcast/emulator benchmark | NOT RUN |
| Independent review | NOT RUN |

## Target integration finding

The repository's `include/sg_xpt.h` is a host shim. A SH-4 build must
select the real SDK header before the repository include directory. A KOS
compiler alone is insufficient to establish SH4ZAM API availability.
