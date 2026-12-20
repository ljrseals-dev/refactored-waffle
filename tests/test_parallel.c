/*
 * RF-SH4-01 Regression tests for njIsParallelPL2PL
 *
 * Covers: identical, parallel, anti-parallel, perpendicular, boundary
 * (nextafter around 0.975), unnormalized, degenerate (zero/NaN/Inf),
 * randomized differential vs reference.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>

#ifndef NAN
#define NAN (0.0F / 0.0F)
#endif
#ifndef INFINITY
#define INFINITY (1.0F / 0.0F)
#endif

extern Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2);

#ifdef SHZ_VEC3_TEST_HOOKS
extern Bool njIsParallelPL2PL_Ref(const NJS_PLANE *a, const NJS_PLANE *b);
#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)
extern Bool njIsParallelPL2PL_Fast(const NJS_PLANE *a, const NJS_PLANE *b);
#endif
#endif

static int fails = 0;

static NJS_PLANE mk(Float x, Float y, Float z)
{
    NJS_PLANE p;
    p.vx = x;
    p.vy = y;
    p.vz = z;
    p.d  = 0.0F;
    return p;
}

static void check(const char *name, NJS_PLANE a, NJS_PLANE b, Bool expect)
{
    Bool got = njIsParallelPL2PL(&a, &b);
    if (got != expect) {
        printf("FAIL %-32s expect=%d got=%d\n", name, (int)expect, (int)got);
        fails++;
    } else {
        printf("ok   %-32s got=%d\n", name, (int)got);
    }
}

static void check_ref_eq(const char *name, NJS_PLANE a, NJS_PLANE b)
{
#ifdef SHZ_VEC3_TEST_HOOKS
    Bool r = njIsParallelPL2PL_Ref(&a, &b);
    Bool g = njIsParallelPL2PL(&a, &b);
    if (r != g) {
        printf("FAIL %-32s ref=%d got=%d\n", name, (int)r, (int)g);
        fails++;
    } else {
        printf("ok   %-32s ref==got==%d\n", name, (int)r);
    }
#else
    (void)name;
    (void)a;
    (void)b;
#endif
}

/* Unit vector at angle acos(c) from +Z */
static NJS_PLANE vec_at_cos(Float c)
{
    Float s = sqrtf(fmaxf(0.0F, 1.0F - c * c));
    return mk(s, 0.0F, c);
}

int main(void)
{
    NJS_PLANE Z  = mk(0, 0, 1);
    NJS_PLANE X  = mk(1, 0, 0);
    NJS_PLANE Y  = mk(0, 1, 0);
    NJS_PLANE nZ = mk(0, 0, -1);

    /* --- Deterministic table ---------------------------------------- */
    check("identical",            Z, Z, TRUE);
    check("parallel",             Z, mk(0, 0, 3), TRUE);
    check("anti-parallel",        Z, nZ, TRUE);
    check("perpendicular X",      Z, X, FALSE);
    check("perpendicular Y",      Z, Y, FALSE);
    check("orthogonal diag",      mk(1,1,1), mk(1,-1,0), FALSE);

    /* --- Boundary --------------------------------------------------- */
    Float c_lo = nextafterf(0.975F, 0.0F);  /* < 0.975 */
    Float c_hi = nextafterf(0.975F, 2.0F);  /* > 0.975 */

    check("cos = 0.974",          Z, vec_at_cos(0.974F), FALSE);
    check("cos = 0.976",          Z, vec_at_cos(0.976F), TRUE);
    check("cos == 0.975 exactly", Z, vec_at_cos(0.975F), FALSE);
    check("cos just below",       Z, vec_at_cos(c_lo),   FALSE);
    check("cos just above",       Z, vec_at_cos(c_hi),   TRUE);

    /* Negative (anti) side of boundary — test |cos| */
    check("|cos| just below neg", Z, mk(-vec_at_cos(c_lo).vx, 0, -c_lo), FALSE);
    check("|cos| just above neg", Z, mk(-vec_at_cos(c_hi).vx, 0, -c_hi), TRUE);

    /* --- Scaling ---------------------------------------------------- */
    check("unnormalized parallel",   mk(0,0,7.5F), mk(0,0,0.25F), TRUE);
    check("unnormalized anti",       mk(0,0,7.5F), mk(0,0,-2.0F), TRUE);

    /* --- Degenerate / non-finite ----------------------------------- */
    check("zero first",   mk(0,0,0), Z, FALSE);
    check("zero second",  Z, mk(0,0,0), FALSE);
    check("both zero",    mk(0,0,0), mk(0,0,0), FALSE);
    check("NaN first",    mk(NAN, 0, 1), Z, FALSE);
    check("NaN second",   Z, mk(NAN, 0, 1), FALSE);
    check("Inf first",    mk(INFINITY, 0, 1), Z, FALSE);
    check("Inf second",   Z, mk(0, 0, INFINITY), FALSE);

    /* --- Small / large finite normals ------------------------------ */
    check_ref_eq("tiny valid",    mk(0,0,1e-18F), mk(0,0,1e-18F));
    check_ref_eq("huge valid",    mk(0,0,1e18F),  mk(0,0,1e18F));
    check_ref_eq("tiny near-thr", mk(0,0,1e-18F), vec_at_cos(0.976F));
    /* sq = 1e40 overflows FLT_MAX → Inf; both paths should treat as non-parallel */
    check_ref_eq("overflow sq",   mk(0,0,1e20F),  mk(0,0,1e20F));

    /* --- Randomized differential (deterministic LCG) --------------- */
#ifdef SHZ_VEC3_TEST_HOOKS
    uint32_t s = 0xC0FFEEu;
    int mismatches = 0, tested = 0;
    for (int i = 0; i < 100000; i++) {
        s = s * 1664525u + 1013904223u;
        float ax = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u;
        float ay = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u;
        float az = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u;
        float bx = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u;
        float by = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u;
        float bz = (float)(int32_t)s / 2147483648.0F;

        NJS_PLANE a = mk(ax, ay, az);
        NJS_PLANE b = mk(bx, by, bz);
        Bool r = njIsParallelPL2PL_Ref(&a, &b);
        Bool g = njIsParallelPL2PL(&a, &b);
        tested++;
        if (r != g)
            mismatches++;
    }
    printf("\nRANDOMIZED: tested=%d mismatches=%d seed=0xC0FFEE\n",
           tested, mismatches);
    if (mismatches)
        fails += mismatches;
#endif

    printf(fails ? "\n%d FAILURES\n" : "\nALL PASS\n", fails);
    return fails ? 1 : 0;
}
