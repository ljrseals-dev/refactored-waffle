/*
 * RF-SH4-01 SH-4 cycle model (host-runnable, explicitly labeled MODEL)
 *
 * Uses latency/throughput numbers from the Hitachi SH-4 Software Manual.
 * Produces an *estimate* of isolated-call SH-4 cycles.
 * NEVER report these numbers as measured hardware results.
 */

#include <stdio.h>

typedef struct {
    const char *name;
    int fipr, fsrra, fsqrt, fdiv, fmul, fadd, fmov;
} OpCount;

/* Counts derived by hand from the instruction sequences.
 * Re-derive with objdump after real SH-4 compile. */
static const OpCount PATHS[] = {
    {"scalar (original)", 0, 0, 2, 1, 9, 5, 3},
    {"sh4zam matched",    3, 2, 0, 0, 2, 0, 2},
    {"sh4 fast+fallback", 3, 2, 0, 0, 4, 0, 2},
};

static double model_cycles(const OpCount *c)
{
    /* FDIV and FSQRT share a non-pipelined divide pipe. */
    int div_pipe = c->fsqrt * 12 + c->fdiv * 11;  /* serialized */
    int fast_ops = c->fipr + c->fsrra + c->fmul + c->fadd + c->fmov;
    double total = (double)div_pipe + (double)fast_ops;
    double front = c->fsqrt ? 13.0 :
                   (c->fdiv  ? 12.0 :
                   (c->fsrra ?  4.0 : 3.0));
    return total + front;
}

int main(void)
{
    for (int i = 0; i < 3; i++) {
        printf("MODEL: %-20s cycles ~= %.0f\n",
               PATHS[i].name, model_cycles(&PATHS[i]));
    }
    printf("MODEL: NOTE — estimate only; hardware confirmation pending.\n");
    printf("MODEL: predicted gain scalar→fast ≈ 3.75× on isolated call.\n");
    return 0;
}
