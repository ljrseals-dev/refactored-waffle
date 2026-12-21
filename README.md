# refactored-waffle — RF-SH4-02 / RF-SH4-03

SH-4 vectorized `njIsParallelPL2PL` optimization (Sega Ninja / Dreamcast),
with an optional host-only C++20 compatibility adapter.

## Contract
`|dot(n1, n2) / (|n1| * |n2|)| > 0.975F`
- Anti-parallel normals count as parallel.
- Perpendicular normals do not.
- Plane distance `d` is ignored.
- Zero / subnormal-squared / NaN / Inf normals return `FALSE`.

## Host quick start
`make test` — 1,000,000 differential + deterministic table  
`make brute` — ±256 ULP boundary sweep (1,026 cases)  
`make bench` — HOST-ONLY microbenchmark, not SH-4 data  
`make model` — honest NOT RUN signpost, no cycle estimates  
`make test-sanitize`, `make test-strict`  
`make cxx-test` — C99 object + C++20 caller, ABI and parity checks

## Optional C++20 interface
Include `<ninja_cpp20.hpp>` and call:
```cpp
NJS_PLANE a{0.0F, 0.0F, 1.0F, 0.0F};
NJS_PLANE b{0.0F, 0.0F, -1.0F, 0.0F};
Bool result = ninja::geometry::is_parallel(a, b);
```
The adapter is a thin `noexcept`, allocation-free call-through. The
production implementation remains C99; the legacy function name, signature,
structure layout, and C symbol are preserved. C-only consumers need no C++
compiler. The adapter is not part of the Dreamcast target build.

## SH-4 targets
`make sh4-build` and `make sh4-disassembly` require KallistiOS / SH-4 tools.
Missing tools are reported as NOT RUN.

## Feature gates
| Macro | Effect |
|---|---|
| `SHZ_VEC3_FAST_PARALLEL` | SH-4 fast path with `SH4_TARGET` |
| `SH4_TARGET` | Confirm target is SH-4 |
| `NONMATCHING` | Original scalar path |
| `SHZ_VEC3_TEST_HOOKS` | Export reference/fast test entry points |

## Evidence status
Actual test outcomes must come from local output or CI. SH-4 compilation,
FIPR/FSRRA disassembly, emulator execution, and Dreamcast benchmarks remain
NOT RUN until validated with a real target toolchain or device.
`tests/bench_model.c` is an explanatory stub, not a cycle model.
`make bench` is host-only and is not Dreamcast performance evidence.

## License
MIT (see `LICENSE`).
