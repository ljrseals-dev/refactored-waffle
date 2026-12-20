# SH-4 Assembly Analysis

Status: NOT RUN (no sh-elf-gcc / sh-elf-objdump).

## Required verification
- FIPR for three dots
- FSRRA twice
- No FSQRT / FDIV in fast-path common case

    make sh4-disassembly
