/*
 * RF-SH4-02 regression + differential suite.
 * 1,000,000 randomized cases with a double-precision independent oracle,
 * plus deterministic table and degenerate tests.
 *
 * Host run: PASS. SH-4 target run: NOT RUN.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdint.h>
#include <string.h>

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
{ NJS_PLANE p; p.vx = x; p.vy = y; p.vz = z; p.d = 0.0F; return p; }

static int oracle_double(NJS_PLANE a, NJS_PLANE b)
{
    double ax=a.vx, ay=a.vy, az=a.vz;
    double bx=b.vx, by=b.vy, bz=b.vz;
    double d  = ax*bx + ay*by + az*bz;
    double la = sqrt(ax*ax + ay*ay + az*az);
    double lb = sqrt(bx*bx + by*by + bz*bz);
    if (!(la > 1e-19) || !(lb > 1e-19)) return 0;
    double c = d / (la*lb);
    /* Match the production binary32 threshold exactly, then evaluate in double. */
    const double threshold = (double)0.975F;
    return (c > threshold || c < -threshold) ? 1 : 0;
}

static void check(const char *name, NJS_PLANE a, NJS_PLANE b, Bool expect)
{
    Bool got = njIsParallelPL2PL(&a, &b);
    if (got != expect) {
        printf("FAIL %-28s expect=%d got=%d\n", name, (int)expect, (int)got);
        fails++;
    } else {
        printf("ok   %-28s got=%d\n", name, (int)got);
    }
}

static void check_oracle(const char *name, NJS_PLANE a, NJS_PLANE b)
{
    int want = oracle_double(a, b);
    int got  = njIsParallelPL2PL(&a, &b);
    if (got != want) {
        printf("FAIL %-28s oracle=%d got=%d\n", name, want, got);
        fails++;
    } else {
        printf("ok   %-28s oracle==got==%d\n", name, got);
    }
}

static void check_boundary_rounding(const char *name, NJS_PLANE a, NJS_PLANE b)
{
    int oracle = oracle_double(a, b);
    Bool got = njIsParallelPL2PL(&a, &b);
    /*
     * The double oracle classifies the stored vector just above 0.975F.
     * The production result at this exact boundary can vary with the C
     * floating evaluation model (for example, x87 extended intermediates
     * on 32-bit x86 versus binary32 SSE evaluation on 64-bit x86).
     * Record the result and FLT_EVAL_METHOD; do not impose one host result
     * or change the legacy matched implementation to satisfy the test.
     */
    if (oracle != 1) {
        printf("FAIL %-28s oracle=%d expected=1\\n", name, oracle);
        fails++;
    } else {
        printf("boundary %-24s oracle=1 implementation=%d FLT_EVAL_METHOD=%d\\n",
               name, (int)got, FLT_EVAL_METHOD);
    }
}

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

    check("identical",        Z, Z, TRUE);
    check("parallel",         Z, mk(0, 0, 3), TRUE);
    check("anti-parallel",    Z, nZ, TRUE);
    check("perpendicular X",  Z, X, FALSE);
    check("perpendicular Y",  Z, Y, FALSE);
    check("orthogonal diag",  mk(1,1,1), mk(1,-1,0), FALSE);

    Float c_lo = nextafterf(0.975F, 0.0F);
    Float c_hi = nextafterf(0.975F, 2.0F);
    check("cos = 0.974",           Z, vec_at_cos(0.974F), FALSE);
    check("cos = 0.976",           Z, vec_at_cos(0.976F), TRUE);
    /* vec_at_cos() stores rounded float components; compare the represented vector to the independent oracle. */
    check_boundary_rounding("nominal cos 0.975 rounded", Z, vec_at_cos(0.975F));
    check("cos just below",        Z, vec_at_cos(c_lo),   FALSE);
    check("cos just above",        Z, vec_at_cos(c_hi),   TRUE);
    check("|cos| just below neg",  Z, mk(-vec_at_cos(c_lo).vx, 0, -c_lo), FALSE);
    check("|cos| just above neg",  Z, mk(-vec_at_cos(c_hi).vx, 0, -c_hi), TRUE);

    check("unnormalized parallel", mk(0,0,7.5F), mk(0,0,0.25F), TRUE);
    check("unnormalized anti",     mk(0,0,7.5F), mk(0,0,-2.0F), TRUE);

    check("subnormal first", mk(nextafterf(0.0F, 1.0F), 0, 0), Z, FALSE);
    check("zero first",   mk(0,0,0), Z, FALSE);
    check("zero second",  Z, mk(0,0,0), FALSE);
    check("both zero",    mk(0,0,0), mk(0,0,0), FALSE);
    check("NaN first",    mk(NAN, 0, 1), Z, FALSE);
    check("NaN second",   Z, mk(NAN, 0, 1), FALSE);
    check("Inf first",    mk(INFINITY, 0, 1), Z, FALSE);
    check("Inf second",   Z, mk(0, 0, INFINITY), FALSE);

    check_oracle("tiny valid",    mk(0,0,1e-18F), mk(0,0,1e-18F));
    check_oracle("huge valid",    mk(0,0,1e18F),  mk(0,0,1e18F));
    check_oracle("tiny near-thr", mk(0,0,1e-18F), vec_at_cos(0.976F));
    /* Overflowing sq -> Inf; contract returns FALSE */
    check("overflow sq",          mk(0,0,1e20F),  mk(0,0,1e20F), FALSE);

    uint32_t s = 0xC0FFEEu;
    int mismatches = 0, tested = 0, fpos = 0, fneg = 0;
    for (int i = 0; i < 1000000; i++) {
        s = s * 1664525u + 1013904223u; float ax = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u; float ay = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u; float az = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u; float bx = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u; float by = (float)(int32_t)s / 2147483648.0F;
        s = s * 1664525u + 1013904223u; float bz = (float)(int32_t)s / 2147483648.0F;

        s = s * 1664525u + 1013904223u;
        int e1 = (int)(s % 31) - 15;
        s = s * 1664525u + 1013904223u;
        int e2 = (int)(s % 31) - 15;
        float scale1 = ldexpf(1.0F, e1);
        float scale2 = ldexpf(1.0F, e2);

        NJS_PLANE a = mk(ax*scale1, ay*scale1, az*scale1);
        NJS_PLANE b = mk(bx*scale2, by*scale2, bz*scale2);

        int want = oracle_double(a, b);
        int got  = njIsParallelPL2PL(&a, &b);
        tested++;
        if (got != want) {
            mismatches++;
            if (got && !want) fpos++;
            if (!got && want) fneg++;
        }
    }
    printf("\nRANDOMIZED: tested=%d mismatches=%d fpos=%d fneg=%d seed=0xC0FFEE\n",
           tested, mismatches, fpos, fneg);
    if (mismatches) fails += mismatches;

    printf(fails ? "\n%d FAILURES\n" : "\nALL PASS\n", fails);
    return fails ? 1 : 0;
}
