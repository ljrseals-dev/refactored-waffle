/*
 * RF-SH4-02 exhaustive ±256 ULP boundary sweep around |cos| = 0.975F
 * 1026 cases. Host PASS. SH-4 target: NOT RUN.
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
        NJS_PLANE a    = {0, 0, 1, 0};
        NJS_PLANE b    = {s, 0, c, 0};
        NJS_PLANE bneg = {-s, 0, -c, 0};

        Bool want  = (fabsf(c) > 0.975F);
        Bool got   = njIsParallelPL2PL(&a, &b);
        Bool gotn  = njIsParallelPL2PL(&a, &bneg);
        if (got != want)  { printf("FAIL +%d c=%.9g\n", k,  c); fails++; }
        if (gotn != want) { printf("FAIL -%d c=%.9g\n", k, -c); fails++; }
    }
    printf("brute_boundary: 1026 cases, %d fails\n", fails);
    return fails ? 1 : 0;
}
