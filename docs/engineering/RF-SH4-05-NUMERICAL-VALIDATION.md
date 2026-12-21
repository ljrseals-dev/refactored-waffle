# RF-SH4-05 Numerical Validation

Status: PARTIALLY VERIFIED on host; SH-4 optimized differential validation NOT RUN.

## Contract

`abs(dot(n1,n2) / (|n1| * |n2|)) > 0.975F`

Anti-parallel vectors count as parallel. Zero, subnormal-squared, NaN, and infinite normals return FALSE under the documented implementation contract. The plane distance field is ignored.

## Host test inventory

The existing suite includes identical, parallel, antiparallel, perpendicular, near-threshold, zero, NaN, infinity, tiny/large magnitudes, overflow, and one-million fixed-seed differential cases against a double-precision oracle.

RF-SH4-05 adds an explicit subnormal vector case and checks the nominal 0.975 boundary against the independent double-precision oracle. The oracle must use the exact promoted binary32 production threshold, `(double)0.975F`, rather than the distinct binary64 literal `0.975`. The input components are stored as binary32 values; the oracle promotes those actual stored values to double for dot-product and norm evaluation. This preserves the strict `>` contract without introducing a threshold-representation mismatch.

## SH-4 fast-path requirement

The host shim computes exact reciprocal square root and does not emulate FSRRA. Host tests therefore cannot prove the FSRRA approximation or its effect on the threshold decision. The production SH-4 path retains its uncertainty-band fallback to the reference implementation. The current band is an engineering guard, not a proven global error bound.

Required future evidence: run the same deterministic boundary corpus through the actual SH-4 optimized implementation and reference path, record all mismatches, and include subnormal/overflow/NaN/Inf behavior. Until then, SH-4 numerical equivalence is NOT RUN.
