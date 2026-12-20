# refactored-waffle — RF-SH4-03

SH-4 vectorized `njIsParallelPL2PL` optimization (Sega Ninja / Dreamcast),
with an optional C++20 host compatibility adapter.

## Contract

    |dot(n1, n2) / (|n1| * |n2|)| > 0.975F

- Anti-parallel normals count as parallel.
- Perpendicular normals do not.
- Plane distance `d` is ignored.
- Zero / subnormal-squared / NaN / Inf normals return `FALSE`.

## Host quick start

    make clean
    make all             # C99 baseline plus optional C++20 host executable
    make test            # 1,000,000 C differential cases
    make brute           # ±256 ULP boundary sweep (1,026 cases)
    make cpp20-test      # mixed C99/C++20 link + 100,000 parity pairs
    make cpp20-abi       # inspect unmangled C symbol with nm
    make bench           # HOST-ONLY microbenchmark; not SH-4 data
    make model           # honest NOT RUN signpost; no cycle estimates
    make test-sanitize
    make test-strict

The C++20 adapter is in `include/ninja_cpp20.hpp`, namespace
`ninja::geometry`, function `is_parallel(NJS_PLANE&, NJS_PLANE&)`.
It is a thin, `noexcept` call-through. It does not own memory, normalize
vectors, change tolerances, or replace the C entry point.

The production implementation remains C99. The public
`njIsParallelPL2PL(NJS_PLANE*, NJS_PLANE*)` symbol and signature remain
unchanged; `include/ninja.h` declares it with C linkage for C++ consumers.
C++ is host-only and is not required by SH-4 target rules.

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

RF-SH4-03 C++20 adapter and host tests are **WRITTEN**. Compiler and CI
results must be taken from the exact branch/head workflow runs; no test
result is claimed by this documentation alone.

SH-4 compilation, FIPR/FSRRA disassembly verification, and
Dreamcast/emulator benchmarks remain **NOT RUN** until a real target
toolchain or device is available.

`tests/bench_model.c` is an explanatory stub. It prints no cycle counts,
latency estimates, or speedup ratios. `make bench` is host-only and must
not be presented as Dreamcast performance evidence.

## License

MIT (see `LICENSE`).
