/*
 * Minimal Ninja / NJS_PLANE stubs for host testing of RF-SH4-01.
 * In a real Dreamcast / KallistiOS tree these come from the SDK.
 */

#ifndef NINJA_H
#define NINJA_H

#ifdef __cplusplus
extern "C" {
#endif

typedef float Float;
typedef int   Bool;

#ifndef TRUE
#define TRUE  1
#define FALSE 0
#endif

/* Plane: normal (vx,vy,vz) + distance d */
typedef struct {
    Float vx, vy, vz;
    Float d;
} NJS_PLANE;

/* Public API under test */
Bool njIsParallelPL2PL(NJS_PLANE *pl1, NJS_PLANE *pl2);

/* Math helpers (host stubs) */
Float njSqrt(Float x);
Float njAbs(Float x);

#ifdef __cplusplus
}
#endif

#endif /* NINJA_H */
