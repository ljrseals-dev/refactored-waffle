# RF-SH4-05 Numerical Validation

Status: PARTIALLY VERIFIED on host; SH-4 optimized differential validation NOT RUN.

## Contract

`abs(dot(n1,n2) / (|n1| * |n2|)) > 0.975F`

Anti-parallel vectors count as parallel. Zero, subnormal-squared, NaN, and infinite normals return FALSE under the documented implementation contract. The plane distance field is ignored.

## Host test inventory

The existing suite includes identical, parallel, antiparallel, perpendicular, near-threshold, zero, NaN, infinity, tiny/large magnitudes, overflow, and one-million fixed-seed differential cases against a double-precision oracle.

RF-SH4-05 adds an explicit subnormal vector case and retains the independent double-precision oracle with the exact promoted production threshold `(double)0.975F`. The nominal boundary vector is an intentional, separately asserted rounding case: its stored binary32 components have a double-precision cosine slightly above the threshold, while the legacy binary32 dot/norm calculation rounds the cosine to the threshold itself. Because the production comparison is strict `>`, the binary32 implementation returns FALSE while the double oracle returns TRUE for this one constructed boundary vector. The test now asserts and labels this expected precision distinction instead of incorrectly treating it as an ordinary oracle-parity case. Randomized and non-boundary differential cases continue to compare against the independent oracle. The matched SH4ZAM path is unchanged.

## SH-4 fast-path requirement

The host shim computes exact reciprocal square root and does not emulate FSRRA. Host tests therefore cannot prove the FSRRA approximation or its effect on the threshold decision. The production SH-4 path retains its uncertainty-band fallback to the reference implementation. The current band is an engineering guard, not a proven global error bound.

Required future evidence: run the same deterministic boundary corpus through the actual SH-4 optimized implementation and reference path, record all mismatches, and include subnormal/overflow/NaN/Inf behavior. Until then, SH-4 numerical equivalence is NOT RUN.
