/*
 * Host-side stubs for njSqrt / njAbs so the test binary links without
 * the full Ninja runtime.
 */

#include "ninja.h"
#include <math.h>

Float njSqrt(Float x)
{
    return sqrtf(x);
}

Float njAbs(Float x)
{
    return fabsf(x);
}
