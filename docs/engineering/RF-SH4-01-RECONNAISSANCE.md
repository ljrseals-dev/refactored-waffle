# RF-SH4-01 Reconnaissance

**Status:** WRITTEN FROM PUBLIC ARTIFACTS — full tree inspection requires live repository access.

## Source of truth

- Screenshot of original `njIsParallelPL2PL` from Sega Ninja / SH4ZAM path in Sonic Adventure 2 decomp context.
- Public commentary on FIPR / FSRRA opportunity.
- Assumed Ninja layout: `NJS_PLANE { Float vx, vy, vz, d; }` (contiguous normals).

## Observed original implementation

```c
Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2)
{
    Float cosine;
#ifdef NONMATCHING /* SH4ZAM */
    shz_vec3_t n1 = shz_vec3_deref(&pl1->vx);
    shz_vec3_t n2 = shz_vec3_deref(&pl2->vx);
    cosine = shz_vec3_dot(n1, n2) *
             (shz_vec3_magnitude_inv_fsrra(n1) *
              shz_vec3_magnitude_inv_fsrra(n2));
#else /* scalar */
    cosine = (dot) / (njSqrt(sq1) * njSqrt(sq2));
#endif
    return njAbs(cosine) > PARALLEL_COS_MIN;
}
```

- `PARALLEL_COS_MIN = 0.975F`
- Matching builds already had a vectorized path under `!NONMATCHING`.
- Scalar path used two `njSqrt` + divide — the expensive case this work targets when the fast path is selected.

## Identified risks

1. **API surface** — `shz_vec3_deref`, `shz_vec3_dot`, `shz_vec3_magnitude_inv_fsrra` must match real SH4ZAM headers.
2. **Layout** — assumes `vx,vy,vz` are contiguous; padding would break the deref.
3. **FSRRA precision** — approximation can flip results within ~1e-5 of the threshold; mitigated by banded fallback.
4. **Degenerate planes** — original could produce NaN/Inf; new path explicitly returns FALSE.
5. **Matched builds** — must not alter the `NONMATCHING` / SH4ZAM path semantics.

## Proposed implementation summary

- New compile-time gate: `SHZ_VEC3_FAST_PARALLEL && SH4_TARGET`
- Private reference oracle for differential testing and boundary fallback.
- Public entry preserves three-way `#if` structure.
- Test hooks under `SHZ_VEC3_TEST_HOOKS`.

## Baseline status

- No live repository or SH-4 toolchain in the authoring environment.
- All code marked WRITTEN — NOT COMPILED against real tree.
- Host stubs provided so tests can be compiled and run on desktop for logic validation.
