/*
 * tests/bench_model.c — RF-SH4-02 honest stub
 *
 * There is no SH-4 cycle model in this tree.
 *
 * The RF-SH4-01 `bench_model.c` was deleted because it invented absolute
 * cycle counts (~45, ~12) and a 3.75x speedup with no SH-4 disassembly,
 * no pipeline model grounded in real code, and no hardware/emulator
 * measurement. Prefixing output with "MODEL:" does not make that evidence.
 *
 * This file exists only so the tree has a `bench_model.c` entry point.
 * It produces no cycle numbers, no speedup ratios, and no estimates.
 *
 * For real timing:
 *   - Host wall-clock only:   make bench          (HOST-ONLY, not SH-4)
 *   - SH-4 instruction check: make sh4-disassembly (requires sh-elf-objdump)
 *   - Target cycle counts:    needs Dreamcast hardware or an SH-4
 *                             emulator with cycle tracing. NOT RUN here.
 *
 * Status: NOT RUN — no target toolchain, no emulator, no hardware in the
 * authoring environment.
 */

#include <stdio.h>

int main(void)
{
    printf("NOT RUN: no SH-4 cycle model exists in RF-SH4-02.\n");
    printf("  Host timing (not SH-4):      make bench\n");
    printf("  SH-4 instruction evidence:   make sh4-disassembly\n");
    printf("  Target cycle evidence:       requires Dreamcast hardware\n");
    printf("                               or an SH-4 emulator with\n");
    printf("                               cycle tracing (NOT RUN).\n");
    printf("No cycle counts, no speedup ratios, no estimates are produced\n");
    printf("by this program.\n");
    return 0;
}
