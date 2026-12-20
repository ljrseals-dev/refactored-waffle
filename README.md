# refactored-waffle — RF-SH4-02

SH-4 vectorized `njIsParallelPL2PL` optimization (Sega Ninja / Dreamcast).

## Contract

```
|dot(n1, n2) / (|n1| * |n2|)| > 0.975F
```

## Host quick start

```sh
make test    # 1M differential + deterministic table (failures propagate)
make brute   # ±256 ULP boundary (1026 cases)
make bench   # HOST-ONLY microbench (not SH-4 data)
```

## Status

**BLOCKED** for target evidence. Host tests and sources are complete.
No cycle estimates. No fabricated models. `tests/bench_model.c` deleted.
Makefile no longer uses `|| true`.

Claimed upstream `ljrseals-dev/refactored-waffle` was not found on GitHub
at authoring time. This tree is a local, host-validated artifact only.
