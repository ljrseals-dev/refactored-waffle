# RF-SH4-05 Assembly Analysis

Status: NOT RUN — real SH-4 compiler and real SH4ZAM headers required.

- Base commit: `7329693ce345240bf50466ccc8e72583138477f8`
- RF-SH4-05 head: PENDING
- KallistiOS revision: NOT CAPTURED
- `sh-elf-gcc` version: NOT RUN
- `sh-elf-objdump` version: NOT RUN
- Target triple: NOT RUN
- Compile flags: declared in Makefile; target compile NOT RUN
- Object SHA-256: NOT RUN
- Disassembly SHA-256: NOT RUN
- FIPR occurrences: NOT VERIFIED
- FSRRA occurrences: NOT VERIFIED
- FSQRT occurrences: NOT VERIFIED
- FDIV occurrences: NOT VERIFIED
- Register allocation / spills: NOT ANALYZED
- Stack usage: NOT ANALYZED
- Fast-path and reference-fallback control flow: NOT ANALYZED

When dependencies are available, run `bash scripts/kos-build.sh`. Inspect the actual function body and attach excerpts from `build/plane_parallel.dis`; do not infer instructions from source intrinsics.
