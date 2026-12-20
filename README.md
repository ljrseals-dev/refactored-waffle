# refactored-waffle — RF-SH4-02

SH-4 vectorized `njIsParallelPL2PL` optimization (Sega Ninja / Dreamcast).

## Contract

    |dot(n1, n2) / (|n1| * |n2|)| > 0.975F

- Anti-parallel normals count as parallel.
- Perpendicular normals do not.
- Plane distance `d` is ignored.
- Zero / subnormal-squared / NaN / Inf normals return `FALSE`.

## Host quick start

    make test          # 1,000,000 differential + deterministic table
    make brute         # ±256 ULP boundary sweep (1,026 cases)
    make bench         # HOST-ONLY microbenchmark; not SH-4 data
    make model         # honest NOT RUN signpost; no cycle estimates
    make test-sanitize
    make test-strict

## SH-4 targets (require KallistiOS / SH-4 toolchain)

    make sh4-build        # compiles; prints NOT RUN if sh-elf-gcc absent
    make sh4-disassembly  # objdump; prints NOT RUN if object/tool unavailable

## Feature gates

| Macro | Effect |
|---|---|
| `SHZ_VEC3_FAST_PARALLEL` | Enable SH-4 fast path with `SH4_TARGET` |
| `SH4_TARGET` | Confirm target is SH-4 |
| `NONMATCHING` | Select original scalar path |
| `SHZ_VEC3_TEST_HOOKS` | Export reference/fast entry points for tests |

## Status

**PARTIAL.** Host source and test targets are present. SH-4 compilation,
FIPR/FSRRA disassembly verification, and Dreamcast/emulator benchmarks
remain **NOT RUN** until a real target toolchain or device is available.

`tests/bench_model.c` is restored as an explanatory stub. It prints no
cycle counts, latency estimates, or speedup ratios. It is not a model of
the SH-4 pipeline. `make bench` is host-only and must not be presented
as Dreamcast performance evidence.

## Language and ABI

The production entry point remains C99 to preserve the Sega Ninja C ABI.
Do not mechanically convert the target implementation to C++ or change
the exported function signature. C++ host tools or wrappers may be added
only if they preserve the C linkage and are separately tested.

## License

MIT (see `LICENSE`).
