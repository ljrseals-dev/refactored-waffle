# RF-SH4-02 Design

## Contract
|dot(n1,n2) / (|n1|*|n2|)| > 0.975F
- anti-parallel -> TRUE
- perpendicular -> FALSE
- d ignored
- zero / subnormal-squared / NaN / Inf -> FALSE

## Paths
- SHZ_VEC3_FAST_PARALLEL && SH4_TARGET: FIPR + FSRRA + degenerate guard +
  2e-6 boundary fallback to Float reference.
- !NONMATCHING: SH4ZAM matched path, unchanged from shipped binary.
- NONMATCHING: original scalar path, unchanged.

## Numerical argument (boundary region)
3u (dots) + 2*(2^-22) (FSRRA) + 2u (muls) ~= 13u ~= 7.75e-7.
Fallback band 2e-6 => ~2.5x margin.
Independent double-precision oracle in tests/test_parallel.c corroborates.
Hardware FSRRA corner-case confirmation: NOT RUN.

## Equivalence matrix (R = ref, M = matched, F = fast)
| Input class            | R    | M         | F    | Equiv         |
|------------------------|------|-----------|------|---------------|
| Normal, well-classified| bool | same      | same | R=M=F         |
| Normal, near threshold | bool | same (~u) | same | R=M=F         |
| Zero normal            | F    | undefined | F    | R=F, M div    |
| Subnormal (DN=1)       | F    | undefined | F    | R=F, M div    |
| NaN                    | F    | F         | F    | R=M=F         |
| Inf                    | F    | F         | F    | R=M=F         |

M's divergence on zero/subnormal is inferred from screenshot source;
matched builds are intentionally left unchanged (bug-compatible).

## Fabricated artifact removed
tests/bench_model.c from RF-SH4-01 has been deleted. No cycle estimates.
