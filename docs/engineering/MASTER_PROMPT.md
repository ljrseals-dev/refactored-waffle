# MASTER AUTONOMOUS ENGINEERING PROMPT

## REIMAGINED FIESTA — RF-SH4-01

### SH-4 VECTORIZED PLANE-PARALLELISM OPTIMIZATION, FSRRA ACCELERATION, NUMERICAL CORRECTNESS, REGRESSION TESTING & HARDWARE-VERIFIED PERFORMANCE

Primary Repository: `ljrseals-dev/reimagined-fiesta`  
Target Function: `njIsParallelPL2PL`  
Target Architecture: Sega Dreamcast SH-4  
Optimization: Vectorized 3D dot products and reciprocal-square-root approximation  
Implementation Language: C  
Parent: Existing Ninja plane-parallelism implementation  
Execution Conductor: Apple Cider, if available  
Branch: `feat/sh4-vectorized-plane-parallelism`

### 1. MISSION

Autonomously inspect, engineer, implement, test, benchmark, and integrate an optimized SH-4 implementation of:

```c
njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2)
```

Replace the scalar plane-parallelism calculation with an architecture-aware implementation using the repository's existing vector mathematics APIs and SH-4 FSRRA instruction support.

The implementation must preserve the original mathematical contract:

\[
\left|\frac{n_1\cdot n_2}{\|n_1\|\|n_2\|}\right| > 0.975F
\]

Where anti-parallel normals count as parallel, perpendicular do not, and plane distance `d` does not participate.

### 2. AUTONOMOUS EXECUTION RULES

- Inspect the actual repository before modifying anything.
- Do not fabricate build results, test results, cycle counts, emulator results, hardware validation, Apple Cider execution, CI status, or repository changes.
- Every unexecuted operation must be marked `NOT RUN`.
- Every implementation written but not compiled must be marked `WRITTEN — NOT COMPILED`.
- Never claim production readiness without target-platform evidence.

### 3–12. PHASES

Follow the full phase list (0–8) described in the original master prompt: reconnaissance, numerical correctness, implementation, test suite, performance, build integration, static analysis, documentation, git/PR.

### 13. FINAL ENGINEERING REPORT

Produce the RF-SH4-01 ENGINEERING REPORT with every field filled from real evidence or explicitly marked NOT RUN / NOT AVAILABLE.

### 14. FINAL DIRECTIVE

Execute the complete milestone. The deliverable is a working, independently selectable, SH-4-optimized plane-parallelism implementation with verified correctness, reproducible benchmarks, documented architecture behavior, and a reviewable pull request.
