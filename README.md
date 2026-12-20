# reimagined-fiesta — RF-SH4-01

**SH-4 Vectorized Plane Parallelism Optimization**

This repository captures the complete engineering process for replacing the scalar  
`njIsParallelPL2PL` routine (Sega Ninja math library / Dreamcast) with an  
architecture-aware implementation that uses SH-4 FIPR and FSRRA via the SH4ZAM  
vector API.

## Contract

```
|dot(n1, n2) / (|n1| * |n2|)| > 0.975F
```

- Anti-parallel normals count as parallel.
- Plane distance `d` is ignored.
- Degenerate (zero / subnormal / NaN / Inf) normals return `FALSE`.

## Quick start (host)

```sh
make test    # correctness + differential
make bench   # host micro-benchmark (not SH-4 cycles)
```

## Feature gates

| Macro                        | Effect                                              |
|------------------------------|-----------------------------------------------------|
| `SHZ_VEC3_FAST_PARALLEL`     | Enable the new fast path                            |
| `SH4_TARGET`                 | Confirm target is SH-4 (required with above)        |
| `NONMATCHING`                | Original scalar path for matched decomp builds      |
| `SHZ_VEC3_TEST_HOOKS`        | Export reference / fast entry points for tests      |

## Layout

```
src/ninja/plane_parallel.c   # implementation
tests/test_parallel.c        # regression suite
tests/benchmark_parallel.c   # host micro-bench
include/                     # host stubs (real headers come from SDK / SH4ZAM)
docs/engineering/            # RF-SH4-01 design, recon, validation, benchmarks
```

## Status

All source and documentation is written for drop-in use.  
Live repository reconnaissance, SH-4 toolchain compilation, cycle measurements,  
and PR creation require an environment with those tools (see the master  
engineering prompt and the ENGINEERING REPORT).

## License

MIT (or the license of the parent Ninja / SH4ZAM tree when integrated).
