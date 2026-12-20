/*
 * ninja.h — host stub for Sega Ninja plane API.
 * Real Ninja headers take precedence on target builds.
 */
#ifndef NINJA_H
#define NINJA_H

#include <sg_xpt.h>

typedef struct NJS_PLANE {
    Float vx;
    Float vy;
    Float vz;
    Float d;
} NJS_PLANE;

#ifdef __cplusplus
extern "C" {
#endif

Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2);

#ifdef SHZ_VEC3_TEST_HOOKS
Bool njIsParallelPL2PL_Ref(const NJS_PLANE *a, const NJS_PLANE *b);
#if defined(SHZ_VEC3_FAST_PARALLEL) && defined(SH4_TARGET)
Bool njIsParallelPL2PL_Fast(const NJS_PLANE *a, const NJS_PLANE *b);
#endif
#endif

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* NINJA_H */
