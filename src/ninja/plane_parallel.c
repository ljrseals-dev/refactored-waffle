/*
 * RF-SH4-02: SH-4 Vectorized Plane Parallelism Optimization
 *
 * Contract: |dot(n1,n2) / (|n1|*|n2|)| > 0.975F
 *   anti-parallel -> TRUE, perpendicular -> FALSE, d ignored,
 *   zero / subnormal-squared / NaN / Inf -> FALSE.
 *
 * Paths:
 *   SHZ_VEC3_FAST_PARALLEL && SH4_TARGET : FIPR + FSRRA fast path
 *   !NONMATCHING                         : original SH4ZAM matched path
 *                                           (kept instruction/behavior compatible)
 *   NONMATCHING                          : original scalar path (unchanged)
 *
 * Status: WRITTEN — host-compilable with SHZ_VEC3_TEST_HOOKS and
 *         SH4ZAM_HOST_SHIM. Target compile: NOT RUN.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <math.h>

#define PARALLEL_COS_MIN        0.975F
#define PARALLEL_DEGENERATE_SQ  1.17549435e-38F   /* FLT_MIN */
#define PARALLEL_FSRRA_BAND     2.0e-6F

/*
 * PARALLEL_FSRRA_BAND is a conservative engineering fallback threshold,
 * not a proven worst-case error bound. The first-order arithmetic estimate
 * does not establish a rigorous bound for every input, compiler schedule,
 * FSRRA corner case, or floating-point mode.
 *
 * Host boundary tests exercise the current implementation. SH-4 target
 * validation and hardware/emulator confirmation remain NOT RUN.
 */

/* ---- Reference implementation (correctness oracle) ------------------- */

/* Used only by SH-4 approximation fallback and explicit test hooks. */
#if defined(SHZ_VEC3_TEST_HOOKS) || \
    (defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET))
static Bool njIsParallelPL2PL_Reference(const NJS_PLANE *pl1,
                                        const NJS_PLANE *pl2)
{
    Float dot = pl1->vx * pl2->vx +
                pl1->vy * pl2->vy +
                pl1->vz * pl2->vz;

    Float sq1 = pl1->vx * pl1->vx +
                pl1->vy * pl1->vy +
                pl1->vz * pl1->vz;

    Float sq2 = pl2->vx * pl2->vx +
                pl2->vy * pl2->vy +
                pl2->vz * pl2->vz;

    if (!(sq1 > PARALLEL_DEGENERATE_SQ) ||
        !(sq2 > PARALLEL_DEGENERATE_SQ))
        return FALSE;

    Float len1 = njSqrt(sq1);
    Float len2 = njSqrt(sq2);
    if (len1 == 0.0F || len2 == 0.0F)
        return FALSE;

    return njAbs(dot / (len1 * len2)) > PARALLEL_COS_MIN;
}
#endif /* test hooks or SH-4 approximation fallback */

/* ---- SH-4 fast path -------------------------------------------------- */

#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)

static Bool njIsParallelPL2PL_SH4(const NJS_PLANE *pl1,
                                  const NJS_PLANE *pl2)
{
    shz_vec3_t n1 = shz_vec3_deref(&pl1->vx);
    shz_vec3_t n2 = shz_vec3_deref(&pl2->vx);

    Float dot = shz_vec3_dot(n1, n2);
    Float sq1 = shz_vec3_dot(n1, n1);
    Float sq2 = shz_vec3_dot(n2, n2);

    if (!(sq1 > PARALLEL_DEGENERATE_SQ) ||
        !(sq2 > PARALLEL_DEGENERATE_SQ))
        return FALSE;

    Float inv1 = shz_vec3_magnitude_inv_fsrra(n1);
    Float inv2 = shz_vec3_magnitude_inv_fsrra(n2);
    Float mag  = njAbs(dot * inv1 * inv2);

    if (mag > PARALLEL_COS_MIN + PARALLEL_FSRRA_BAND)
        return TRUE;
    if (mag < PARALLEL_COS_MIN - PARALLEL_FSRRA_BAND)
        return FALSE;

    return njIsParallelPL2PL_Reference(pl1, pl2);
}

#endif /* SHZ_VEC3_FAST_PARALLEL && SH4_TARGET */

/* ---- Public entry point --------------------------------------------- */

Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2)
{
#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)

    return njIsParallelPL2PL_SH4(pl1, pl2);

#elif !defined(NONMATCHING)

    shz_vec3_t n1 = shz_vec3_deref(&pl1->vx);
    shz_vec3_t n2 = shz_vec3_deref(&pl2->vx);

    /*
     * Keep this matched path instruction-compatible with the original
     * SH4ZAM implementation. Degenerate-input guarding belongs to the
     * separately gated fast path; do not change the matched instruction
     * sequence to make it resemble the correctness oracle.
     */
    Float cosine = shz_vec3_dot(n1, n2) *
                   (shz_vec3_magnitude_inv_fsrra(n1) *
                    shz_vec3_magnitude_inv_fsrra(n2));
    return njAbs(cosine) > PARALLEL_COS_MIN;

#else

    Float cosine =
        ((pl1->vx * pl2->vx) + (pl1->vy * pl2->vy) + (pl1->vz * pl2->vz)) /
        (njSqrt((pl1->vx * pl1->vx) + (pl1->vy * pl1->vy) +
                (pl1->vz * pl1->vz)) *
         njSqrt((pl2->vx * pl2->vx) + (pl2->vy * pl2->vy) +
                (pl2->vz * pl2->vz)));
    return njAbs(cosine) > PARALLEL_COS_MIN;

#endif
}

#ifdef SHZ_VEC3_TEST_HOOKS
Bool njIsParallelPL2PL_Ref(const NJS_PLANE *a, const NJS_PLANE *b)
{ return njIsParallelPL2PL_Reference(a, b); }

#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)
Bool njIsParallelPL2PL_Fast(const NJS_PLANE *a, const NJS_PLANE *b)
{ return njIsParallelPL2PL_SH4(a, b); }
#endif
#endif
