/*
 * Host-only microbenchmark. NOT SH-4 data. Results labeled HOST-ONLY.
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
    clock_t t0 = clock();
    for (int i = 0; i < N; i++) acc += njIsParallelPL2PL(&a, &b);
    clock_t t1 = clock();
    double sec = (double)(t1 - t0) / (double)CLOCKS_PER_SEC;
    printf("HOST-ONLY: %.2f ns/call (%d)\n", (sec * 1e9) / N, acc);
    printf("HOST-ONLY: not SH-4 performance; excluded from acceptance.\n");
    return 0;
}
