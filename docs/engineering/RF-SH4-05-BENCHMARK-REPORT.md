# RF-SH4-05 Benchmark Report

Status: host benchmark pending exact-head CI; target benchmark NOT RUN.

## Host

Command: `make bench`  
Classification: HOST-ONLY wall-clock measurement.  
Compiler/version: capture from exact CI output.  
Input and repeat count: defined by `tests/benchmark_parallel.c`; one million calls.  
Output: pending RF-SH4-05 workflow.

Host timings are not Dreamcast timings and must not be compared as SH-4 cycle counts.

## Target

Required environment: real Sega Dreamcast hardware or a named SH-4 emulator with a documented version and timing method.

Status: `NOT RUN — SH-4 execution environment unavailable.`

No cycle estimates, instruction-count-derived cycle claims, speedup ratios, or fabricated model data are permitted. `tests/bench_model.c` remains the honest NOT RUN stub.
