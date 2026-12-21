# RF-SH4-05 Engineering Report

Status: PARTIALLY VERIFIED — exact-head CI pending; SH-4 SDK and runtime evidence blocked.

- Repository: `ljrseals-dev/refactored-waffle`
- Branch: `feat/rf-sh4-05-compiler-qualification`
- Base commit: `7329693ce345240bf50466ccc8e72583138477f8`
- Head commit: `b6c0a20becd883e1dbd22f2279d067747e186cf3`
- Parent PR #5: MERGED at `7329693ce345240bf50466ccc8e72583138477f8`\n- Draft PR #6: https://github.com/ljrseals-dev/refactored-waffle/pull/6
- Prior RF-SH4-04 CI run: `50698897547` (failure)

## Scope

RF-SH4-05 corrects the 32-bit threshold-test false expectation, strengthens numerical edge coverage, tightens the compiler flags, and makes missing required CI dependencies fail with an explicit BLOCKED message. It also captures KallistiOS/compiler metadata when the target toolchain is available.

The production C99 entry point, public signature, scalar NONMATCHING path, matched SH4ZAM path, and benchmark stub are protected. No SH-4 runtime claim is made.

## Prior failure investigation

RF-SH4-04 run `50698897547`:
- GCC 13 host: PASS
- Clang 18 host: PASS
- GCC 13 C++20 ABI: PASS
- Clang 18 C++20 ABI: PASS
- ASan/UBSan, standalone UBSan, MSan: PASS
- Big-endian cross-compile: PASS
- 32-bit: FAILED at `cos == 0.975 exactly`; the rounded float vector's represented cosine is slightly greater than the threshold.
- SH-4: BLOCKED; logs report `sh-elf-gcc unavailable` and no configured real SH4ZAM include path.

## Evidence ledger

| Gate | Status |
|---|---|
| Base commit | VERIFIED |
| GCC 13 C99 | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| Clang 18 C99 | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| GCC 13 C++20 ABI | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| Clang 18 C++20 ABI | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| ASan / UBSan / MSan | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| 32-bit host | FAILED on RF-SH4-04; corrected test WRITTEN — NOT RUN |
| Big-endian cross-compile | VERIFIED on RF-SH4-04 head; RF-SH4-05 rerun pending |
| Real SH-4 compile | BLOCKED — KOS sh-elf toolchain and real SH4ZAM headers not provisioned |
| SH-4 disassembly and hashes | NOT RUN |
| FIPR / FSRRA / FSQRT / FDIV analysis | NOT RUN |
| Numerical differential validation on SH-4 | NOT RUN |
| Host benchmark | RF-SH4-05 CI pending |
| Dreamcast / emulator benchmark | NOT RUN — SH-4 execution environment unavailable |
| Independent review | NOT RUN |
| Draft PR | VERIFIED — PR #6 open, draft, not merged |

## Acceptance

No merge recommendation is made until the exact-head CI results and independent review are available. SH-4 compile, disassembly, and target runtime remain separate acceptance gates.
