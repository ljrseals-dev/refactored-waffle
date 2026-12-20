# RF-SH4-02 Design

## Contract

`abs(dot(n1,n2) / (|n1|*|n2|)) > 0.975F`

- Anti-parallel normals count as parallel.
- Perpendicular normals do not.
- Plane distance `d` is ignored.
- The separately gated fast path rejects degenerate/non-finite squared magnitudes before reciprocal-square-root use.

## Implementation paths

- `SHZ_VEC3_FAST_PARALLEL && SH4_TARGET`: experimental SH-4 fast path using SH4ZAM vector operations, a degenerate guard, and a conservative threshold fallback.
- `!NONMATCHING`: SH4ZAM matched path; preserve its shipped instruction behavior.
- `NONMATCHING`: original scalar implementation.

The fallback-band arithmetic is a design heuristic, not a proven worst-case numerical error bound. FSRRA behavior must be checked against the target SH-4 documentation and measured/verified on the target.

## Benchmark policy

- `make bench` is a host wall-clock microbenchmark only.
- `make model` runs an explanatory NOT RUN stub. It is not a pipeline simulator and emits no cycle counts, latency estimates, or speedup ratios.
- Target performance claims require actual Dreamcast or cycle-tracing emulator evidence.

## Language and ABI

The current production implementation is C99 and exports the existing Sega Ninja C function. Do not convert it to C++ or change linkage/signatures without an explicit migration plan and ABI tests. A C++ compatibility layer can be evaluated independently.
