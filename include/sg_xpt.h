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

/* Host SH4ZAM shim: used only when building with -DSH4ZAM_HOST_SHIM
 * so that the SH-4 branch can be exercised on a host for differential
 * testing. Real SH4ZAM headers from the SDK take precedence. */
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

/* Always-available host path for matched / scalar builds without SH4_TARGET */
#ifndef SH4ZAM_HOST_SHIM
typedef struct { Float x, y, z; } shz_vec3_t;

static inline shz_vec3_t shz_vec3_deref(const Float *p)
{
    shz_vec3_t v;
    v.x = p[0]; v.y = p[1]; v.z = p[2];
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
#endif

#endif
