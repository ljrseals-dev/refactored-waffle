# RF-SH4-01 Benchmarks

**Status:** Host microbenchmark WRITTEN — NOT RUN.  
SH-4 cycle measurements: NOT AVAILABLE in authoring environment.

## Theoretical gain (SH-4)

| Path          | Key ops                          | Approx latency |
|---------------|----------------------------------|----------------|
| Scalar        | 2×FSQRT + FDIV + scalar mul/add  | ~35+ cycles   |
| Fast (FSRRA)  | 3×FIPR + 2×FSRRA + FMUL          | ~12–15 cycles |

FSRRA does not contend for the divide pipeline; subsequent code in the caller is less likely to stall.

## Host benchmark (desktop only)

```sh
make bench
```

Reports ns/call for public path vs reference. **Do not quote these numbers as Dreamcast performance.**

## Required target harness (future)

- Use SH-4 performance counter / timer_ms / emulator cycle tracing.
- Measure warm-cache loop of the public entry point.
- Report min / avg / max cycles, compiler flags, and whether fallback band was exercised.
- Measure both random inputs (rarely inside the 1e-5 band) and adversarial inputs
  deliberately clustered near |cos| = 0.975 so the fallback cost is visible.

## Acceptance

Measurable improvement on target **or** documented reason why the change does not improve the hot path. Correctness is never sacrificed for theoretical speed.
