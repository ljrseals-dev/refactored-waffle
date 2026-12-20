/*
 * RF-SH4-02 host-only microbenchmark.
 * NOT SH-4 data. Output is prefixed HOST-ONLY.
 */
#include <ninja.h>
#include <sg_xpt.h>
#include <stdio.h>
#include <time.h>

extern Bool njIsParallelPL2PL(NJS_PLANE *a, NJS_PLANE *b);

#define N 1000000

int main(void)
{
    NJS_PLANE a = {0,0,1,0}, b = {0,0,1,0};
    volatile int acc = 0;
    struct timespec t0, t1;

    if (clock_gettime(CLOCK_MONOTONIC, &t0) != 0) {
        printf("HOST-ONLY: clock_gettime unavailable\n");
        return 1;
    }
    for (int i = 0; i < N; i++) acc += njIsParallelPL2PL(&a, &b);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ns = (t1.tv_sec - t0.tv_sec) * 1e9 +
                (t1.tv_nsec - t0.tv_nsec);
    printf("HOST-ONLY: %.2f ns/call (%d)\n", ns / N, acc);
    return 0;
}
