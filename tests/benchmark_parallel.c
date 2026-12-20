/*
 * RF-SH4-01 Host-side microbenchmark for njIsParallelPL2PL
 *
 * NOTE: This measures host (x86/ARM) performance only.
 * It must NOT be reported as SH-4 / Dreamcast cycle counts.
 * Target timing requires SH-4 toolchain + timer or emulator trace.
 */

#include <ninja.h>
#include <sg_xpt.h>
#include <stdio.h>
#include <time.h>

extern Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2);

#ifdef SHZ_VEC3_TEST_HOOKS
extern Bool njIsParallelPL2PL_Ref(const NJS_PLANE *a, const NJS_PLANE *b);
#endif

#define N 1000000

static NJS_PLANE mk(Float x, Float y, Float z)
{
    NJS_PLANE p = {x, y, z, 0};
    return p;
}

int main(void)
{
    NJS_PLANE a = mk(0, 0, 1);
    NJS_PLANE b = mk(0, 0, 1);
    volatile int acc = 0;

    struct timespec t0, t1;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int i = 0; i < N; i++)
        acc += njIsParallelPL2PL(&a, &b);
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double ns_opt = (t1.tv_sec - t0.tv_sec) * 1e9 +
                    (t1.tv_nsec - t0.tv_nsec);
    printf("public path:  %.2f ns/call (acc=%d)\n", ns_opt / N, acc);

#ifdef SHZ_VEC3_TEST_HOOKS
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int i = 0; i < N; i++)
        acc += njIsParallelPL2PL_Ref(&a, &b);
    clock_gettime(CLOCK_MONOTONIC, &t1);

    double ns_ref = (t1.tv_sec - t0.tv_sec) * 1e9 +
                    (t1.tv_nsec - t0.tv_nsec);
    printf("reference:    %.2f ns/call\n", ns_ref / N);
#endif

    printf("\nNOTE: Host timings only. SH-4 measurement requires target harness.\n");
    return 0;
}
