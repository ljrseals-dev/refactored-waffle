/*
 * Minimal SH4ZAM / SHZ vector stubs for host testing of RF-SH4-01.
 * Real implementations live in the SH4ZAM library for SH-4 targets.
 */

#ifndef SG_XPT_H
#define SG_XPT_H

#include "ninja.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 3-component vector (may be backed by 4-wide FIPR on SH-4) */
typedef struct {
    Float x, y, z;
} shz_vec3_t;

/* Zero-overhead reinterpret of contiguous Float[3] starting at *p */
static inline shz_vec3_t shz_vec3_deref(const Float *p)
{
    shz_vec3_t v;
    v.x = p[0];
    v.y = p[1];
    v.z = p[2];
    return v;
}

/* Dot product (FIPR on SH-4) */
static inline Float shz_vec3_dot(shz_vec3_t a, shz_vec3_t b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* Reciprocal magnitude via FSRRA approximation on SH-4.
 * Host stub uses accurate 1/sqrt for correctness testing. */
static inline Float shz_vec3_magnitude_inv_fsrra(shz_vec3_t v)
{
    Float sq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (sq <= 0.0F)
        return 0.0F; /* or +inf depending on FPU mode; guarded upstream */
    return 1.0F / njSqrt(sq);
}

#ifdef __cplusplus
}
#endif

#endif /* SG_XPT_H */
