# RF-SH4-02 Numerical Analysis

## Error model
u = 2^-24. FSRRA <= 2^-22 = 4u. Boundary-region total ~= 13u ~= 7.75e-7.
Fallback band 2e-6 = ~2.5x bound.

## Independent oracle
Double-precision oracle in test_parallel.c avoids masking Float-ref bugs.

## Residual
FSRRA accuracy beyond datasheet nominal: NOT RUN on hardware.
