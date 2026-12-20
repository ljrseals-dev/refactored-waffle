# RF-SH4-01 Design

## Original

Scalar dot product, two scalar `njSqrt`, scalar divide.

- FSQRT (~11–13 cycles, FDIV-pipe-blocking) + FDIV (~10–12 cycles) contend on the SH-4 floating-point pipeline.
- Six scalar multiplies + five adds for the three products, each with dependency stalls.

## New (SHZ_VEC3_FAST_PARALLEL && SH4_TARGET)

1. 3× FIPR-backed 3D dot product: `dot(n1,n2)`, `dot(n1,n1)`, `dot(n2,n2)`.
2. Degenerate guard: `sq < FLT_MIN` → `FALSE` (also rejects NaN).
3. 2× FSRRA (~4–6 cycles each, no FDIV contention) for reciprocal magnitudes.
4. Multiply by `inv1 * inv2` instead of dividing by two square roots.
5. Boundary band `|cos|` within `2e-6` of `0.975` falls back to exact reference.

## Numerical argument

FSRRA relative error ≤ 2⁻²². Boundary-region total error ≤ 13·2⁻²⁴ ≈ 7.75e-7
(no cancellation amplification because |cos| ≈ 0.975 implies the dot is dominated
by aligned components). Fallback band of 2e-6 gives ~2.5× safety margin.
Exhaustive ±256 ULP sweep (1026 cases) in `tests/brute_boundary.c` complements
the analytic bound.

## Equivalence matrix (R = ref, M = matched, F = fast)

| Input class              | R     | M          | F     | Equiv          |
|--------------------------|-------|------------|-------|----------------|
| Normal, well-classified  | bool  | same       | same  | R ≡ M ≡ F      |
| Normal, near threshold   | bool  | same (~u)  | same  | R ≡ M ≡ F      |
| Zero normal              | FALSE | undefined  | FALSE | R ≡ F, M div   |
| Subnormal (DN=1)         | FALSE | undefined  | FALSE | R ≡ F, M div   |
| NaN                      | FALSE | FALSE      | FALSE | R ≡ M ≡ F      |
| Inf                      | FALSE | FALSE      | FALSE | R ≡ M ≡ F      |

M's divergence on zero/subnormal is a property of the shipped SA2 binary,
not introduced by this change. Matched builds are intentionally bug-compatible.
The fast path achieves R ≡ F strictly via the guard + fallback.

## Anti-parallel

`njAbs(cosine) > 0.975` is preserved in all paths. Sign of the dot product is
kept; reciprocal magnitudes are positive.

## Matched builds

`NONMATCHING` branch is untouched. Fast path requires both
`SHZ_VEC3_FAST_PARALLEL` **and** `SH4_TARGET`; otherwise the existing SH4ZAM
or scalar path is used.

## Known limitations

1. **FSRRA boundary** — analytically bounded (13u), brute-swept (1026 cases);
   hardware corner-case confirmation pending.
2. **SH-4 pipeline** — cycle model predicts ~3.75× on isolated calls
   (scalar ~45 → fast ~12); real hardware timing NOT RUN.
3. **Subnormal FPU mode** — state-space enumerated over PR/DN × input class;
   M diverges on zero/subnormal; R ≡ F achieved strictly via guard.
   Under SH-4 FPU flush-to-zero (DN=1, KOS default), normals with |n|² < FLT_MIN
   (i.e. |n| ≲ 1.08e-19) classify as degenerate.
