# refactored-waffle — RF-SH4-02

SH-4 vectorized `njIsParallelPL2PL` optimization (Sega Ninja / Dreamcast).

## Contract

    |dot(n1, n2) / (|n1| * |n2|)| > 0.975F

- Anti-parallel normals count as parallel.
- Perpendicular normals do not.
- Plane distance `d` is ignored.
- Zero / subnormal-squared / NaN / Inf normals return `FALSE`.

## Host quick start

    make test      # 1,000,000 differential + deterministic table (failures propagate)
    make brute     # ±256 ULP boundary (1,026 cases)
    make bench     # HOST-ONLY microbench (not SH-4 data)
    make test-sanitize
    make test-strict

## SH-4 targets (require KallistiOS toolchain)

    make sh4-build        # compiles; prints NOT RUN if sh-elf-gcc absent
    make sh4-disassembly  # objdump; prints NOT RUN if sh-elf-objdump absent

## Feature gates

| Macro                    | Effect                                         |
|--------------------------|------------------------------------------------|
| `SHZ_VEC3_FAST_PARALLEL` | Enable SH-4 fast path (with `SH4_TARGET`)      |
| `SH4_TARGET`             | Confirm target is SH-4                        |
| `NONMATCHING`            | Original scalar path for matched builds        |
| `SHZ_VEC3_TEST_HOOKS`    | Export reference/fast entry points for tests   |

## Status

**PARTIAL** — host tests and sources complete. Target evidence
(SH-4 compile, FIPR/FSRRA disassembly, Dreamcast benchmarks) is
**NOT RUN** pending a KallistiOS toolchain or SH-4 emulator.

This repository is the canonical RF-SH4-02 tree, seeded from the
RF-SH4-01 local artifact. `tests/bench_model.c` from RF-SH4-01 has been
deleted (fabricated cycle estimate). No cycle counts are claimed.

## License

MIT (see `LICENSE`).
