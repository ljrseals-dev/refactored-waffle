# RF-SH4-02 Design

## Contract
|dot(n1,n2) / (|n1|*|n2|)| > 0.975F
- anti-parallel -> TRUE; perpendicular -> FALSE; d ignored
- zero / subnormal-squared / NaN / Inf -> FALSE

## Paths
- SHZ_VEC3_FAST_PARALLEL && SH4_TARGET: FIPR + FSRRA + guard + 2e-6 fallback
- !NONMATCHING: SH4ZAM matched path (unchanged)
- NONMATCHING: original scalar path (unchanged)

## Numerical argument
3u + 2*(2^-22) + 2u ~= 13u ~= 7.75e-7. Band 2e-6 => ~2.5x margin.
Double-precision oracle in tests/test_parallel.c corroborates.

## Equivalence matrix
| Input class            | R | M         | F | Equiv      |
|------------------------|---|-----------|---|------------|
| Normal, well-classified| b | same      | b | R=M=F      |
| Normal, near threshold | b | same (~u) | b | R=M=F      |
| Zero / subnormal DN=1  | F | undefined | F | R=F, M div |
| NaN / Inf              | F | F         | F | R=M=F      |

## Removed
tests/bench_model.c — fabricated cycle estimate; deleted. No replacement model.
