/*
 * RF-SH4-01 exhaustive boundary sweep around |cos| = 0.975F
 *
 * Fixes n1 = +Z, varies n2 over every representable float in a
 * ±256 ULP window around 0.975F (both polarities). Asserts that the
 * public entry agrees with the mathematical threshold.
 *
 * Status: host-runnable; complements the analytic 13u error budget.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

extern Bool njIsParallelPL2PL(NJS_PLANE *a, NJS_PLANE *b);

int main(void)
{
    int fails = 0;
    float center = 0.975F;
    int32_t cbits;
    memcpy(&cbits, &center, 4);

    for (int k = -256; k <= 256; k++) {
        int32_t bits = cbits + k;
        float c;
        memcpy(&c, &bits, 4);
        float s = sqrtf(fmaxf(0.0F, 1.0F - c * c));
        NJS_PLANE a = {0, 0, 1, 0};
        NJS_PLANE b = {s, 0, c, 0};
        NJS_PLANE bneg = {-s, 0, -c, 0};

        Bool want = (fabsf(c) > 0.975F);

        Bool got = njIsParallelPL2PL(&a, &b);
        if (got != want) {
            printf("FAIL +ULP %d c=%.9g got=%d want=%d\n",
                   k, c, (int)got, (int)want);
            fails++;
        }

        Bool gotn = njIsParallelPL2PL(&a, &bneg);
        if (gotn != want) {
            printf("FAIL -ULP %d c=%.9g got=%d want=%d\n",
                   k, -c, (int)gotn, (int)want);
            fails++;
        }
    }

    printf("brute_boundary: 513*2 = 1026 cases, %d fails\n", fails);
    return fails ? 1 : 0;
}
