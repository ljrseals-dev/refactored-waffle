/*
 * RF-SH4-01: SH-4 Vectorized Plane Parallelism Optimization
 *
 * Optimized implementation of njIsParallelPL2PL using SH-4 FIPR and FSRRA
 * instructions via SH4ZAM vector API, with numerical correctness guards.
 *
 * Original scalar path preserved under NONMATCHING / matched builds.
 * Fast path gated by SHZ_VEC3_FAST_PARALLEL && SH4_TARGET.
 *
 * Contract preserved:
 *   |dot(n1, n2) / (|n1| * |n2|)| > PARALLEL_COS_MIN (0.975F)
 * Anti-parallel normals count as parallel. Degenerate normals return FALSE.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <math.h>

/* The cosine magnitude, of pl1's vector to pl2's, above which the planes
 * count as parallel */
#define PARALLEL_COS_MIN 0.975F

/* Degenerate guard: reject zero, subnormal-squared, and non-finite
 * normals. Under SH-4 flush-to-zero (DN=1, KOS default), any normal
 * with |n|^2 < FLT_MIN (~1.08e-19 magnitude) is treated as degenerate.
 * This matches the scalar reference path's treatment under DN=1, but
 * DIFFERS from the matched SH4ZAM path, which has no guard and
 * produces NaN/Inf-derived results for these inputs.
 *
 * The guard is what makes the fast path satisfy R ≡ F for all inputs.
 * It is NOT applied to the matched path, which must remain bit-identical
 * to the shipped binary. */
#define PARALLEL_DEGENERATE_SQ 1.17549435e-38F  /* FLT_MIN */

/* Analytic error budget for the fast path (boundary region, no
 * dot-product cancellation since |cos| ~ 0.975 implies dot is
 * dominated by aligned components):
 *   3*2^-24 (dot magnitudes) + 2*2^-22 (FSRRA) + 2*2^-24 (final muls)
 *   ~= 13 * 2^-24 ~= 7.75e-7
 * Band of 2e-6 gives ~2.5x margin. */
#define PARALLEL_FSRRA_BAND 2.0e-6F

/* ---- Reference implementation (correctness oracle) ------------------ */

static Bool njIsParallelPL2PL_Reference(const NJS_PLANE *pl1,
                                        const NJS_PLANE *pl2)
{
    Float dot =
        pl1->vx * pl2->vx +
        pl1->vy * pl2->vy +
        pl1->vz * pl2->vz;

    Float sq1 =
        pl1->vx * pl1->vx +
        pl1->vy * pl1->vy +
        pl1->vz * pl1->vz;

    Float sq2 =
        pl2->vx * pl2->vx +
        pl2->vy * pl2->vy +
        pl2->vz * pl2->vz;

    /* Reject zero / subnormal / NaN. Comparison is false for NaN. */
    if (!(sq1 > PARALLEL_DEGENERATE_SQ) ||
        !(sq2 > PARALLEL_DEGENERATE_SQ))
        return FALSE;

    Float len1 = njSqrt(sq1);
    Float len2 = njSqrt(sq2);

    if (len1 == 0.0F || len2 == 0.0F)
        return FALSE;

    Float cosine = dot / (len1 * len2);
    return njAbs(cosine) > PARALLEL_COS_MIN;
}

/* ---- Optimized SH-4 path -------------------------------------------- */

#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)

static Bool njIsParallelPL2PL_SH4(const NJS_PLANE *pl1,
                                  const NJS_PLANE *pl2)
{
    shz_vec3_t n1 = shz_vec3_deref(&pl1->vx);
    shz_vec3_t n2 = shz_vec3_deref(&pl2->vx);

    /* FIPR-backed 3D dot products. */
    Float dot = shz_vec3_dot(n1, n2);
    Float sq1 = shz_vec3_dot(n1, n1);
    Float sq2 = shz_vec3_dot(n2, n2);

    /* Degenerate / non-finite guard before FSRRA.
     * FSRRA on zero returns +inf -> cosine = 0*inf = NaN, which would
     * silently break the > comparison. */
    if (!(sq1 > PARALLEL_DEGENERATE_SQ) ||
        !(sq2 > PARALLEL_DEGENERATE_SQ))
        return FALSE;

    Float inv1 = shz_vec3_magnitude_inv_fsrra(n1);
    Float inv2 = shz_vec3_magnitude_inv_fsrra(n2);

    Float cosine = dot * inv1 * inv2;

    /* Boundary fallback: FSRRA is ~2^-22 relative error. If the
     * approximate |cosine| lies within that band of the threshold,
     * recompute exactly to guarantee the strict > contract. */
    Float mag = njAbs(cosine);

    if (mag > PARALLEL_COS_MIN + PARALLEL_FSRRA_BAND)
        return TRUE;
    if (mag < PARALLEL_COS_MIN - PARALLEL_FSRRA_BAND)
        return FALSE;

    return njIsParallelPL2PL_Reference(pl1, pl2);
}

#endif /* SHZ_VEC3_FAST_PARALLEL && SH4_TARGET */

/* ---- Public entry point (preserves matched-build behavior) ---------- */

Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2)
{
#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)

    return njIsParallelPL2PL_SH4(pl1, pl2);

#elif !defined(NONMATCHING) /* SH4ZAM matching path */

    shz_vec3_t n1 = shz_vec3_deref(&pl1->vx);
    shz_vec3_t n2 = shz_vec3_deref(&pl2->vx);

    Float cosine = shz_vec3_dot(n1, n2) *
                   (shz_vec3_magnitude_inv_fsrra(n1) *
                    shz_vec3_magnitude_inv_fsrra(n2));

    return njAbs(cosine) > PARALLEL_COS_MIN;

#else /* SHITTY OG COEDZ — original scalar path */

    Float cosine =
        ((pl1->vx * pl2->vx) + (pl1->vy * pl2->vy) + (pl1->vz * pl2->vz)) /
        (njSqrt((pl1->vx * pl1->vx) + (pl1->vy * pl1->vy) +
                (pl1->vz * pl1->vz)) *
         njSqrt((pl2->vx * pl2->vx) + (pl2->vy * pl2->vy) +
                (pl2->vz * pl2->vz)));

    return njAbs(cosine) > PARALLEL_COS_MIN;

#endif
}

/* Exposed for tests / benchmark only. */
#ifdef SHZ_VEC3_TEST_HOOKS
Bool njIsParallelPL2PL_Ref(const NJS_PLANE *a, const NJS_PLANE *b)
{
    return njIsParallelPL2PL_Reference(a, b);
}

#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)
Bool njIsParallelPL2PL_Fast(const NJS_PLANE *a, const NJS_PLANE *b)
{
    return njIsParallelPL2PL_SH4(a, b);
}
#endif
#endif
