/*
 * sg_xpt.h — host stub for Sega SG / XPT types + host SH4ZAM shim.
 *
 * When SH4ZAM_HOST_SHIM is defined, provides host implementations of the
 * shz_vec3_* API sufficient for differential testing on a non-SH-4 host.
 * Real SH4ZAM headers from the SDK take precedence on target builds.
 *
 * NOTE: the host shim computes exact 1/sqrt; it does NOT emulate FSRRA's
 * ~2^-22 relative approximation error. Host differential tests therefore
 * exercise control flow and degenerate paths but do not validate FSRRA
 * accuracy. That requires target compile + disassembly + hardware run.
 */
#ifndef SG_XPT_H
#define SG_XPT_H

#include <math.h>

typedef float Float;
typedef int   Bool;
typedef unsigned int Uint32;

#ifndef TRUE
#define TRUE  1
#endif
#ifndef FALSE
#define FALSE 0
#endif

static inline Float njSqrt(Float x) { return sqrtf(x); }
static inline Float njAbs(Float x)  { return fabsf(x); }

#ifdef SH4ZAM_HOST_SHIM

typedef struct { Float x, y, z, w; } shz_vec3_t;

static inline shz_vec3_t shz_vec3_deref(const Float *p)
{
    shz_vec3_t v = { p[0], p[1], p[2], 0.0F };
    return v;
}

static inline Float shz_vec3_dot(shz_vec3_t a, shz_vec3_t b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Float shz_vec3_magnitude_inv_fsrra(shz_vec3_t v)
{
    Float m2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (m2 <= 0.0F) return 0.0F;
    return 1.0F / sqrtf(m2);
}

#endif /* SH4ZAM_HOST_SHIM */

#endif /* SG_XPT_H */
