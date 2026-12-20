/*
 * tests/bench_model.c — RF-SH4-02 honest stub
 *
 * There is no SH-4 cycle model in this tree.
 *
 * The RF-SH4-01 bench_model.c was deleted because it invented absolute
 * cycle counts and a speedup ratio without SH-4 disassembly, a validated
 * pipeline model, or hardware/emulator measurement. This replacement is
 * only an honest entry point; it emits no cycle counts or estimates.
 *
 * For real timing:
 *   - Host wall-clock only:   make bench          (HOST-ONLY, not SH-4)
 *   - SH-4 instruction check: make sh4-disassembly (requires sh-elf-objdump)
 *   - Target cycle counts:    require Dreamcast hardware or an SH-4
 *                             emulator with cycle tracing. NOT RUN here.
 *
 * Status: NOT RUN — no target toolchain, emulator, or hardware evidence
 * is supplied by this source file.
 */

#include <stdio.h>

int main(void)
{
    puts("NOT RUN: no SH-4 cycle model exists in RF-SH4-02.");
    puts("  Host timing (not SH-4):      make bench");
    puts("  SH-4 instruction evidence:   make sh4-disassembly");
    puts("  Target cycle evidence:       requires Dreamcast hardware");
    puts("                               or an SH-4 emulator with");
    puts("                               cycle tracing (NOT RUN).");
    puts("No cycle counts, speedup ratios, or estimates are produced.");
    return 0;
}
