/* RF-SH4-03: public C header must remain consumable as C99. */
#include <ninja.h>

int rf_sh4_03_c_header_smoke(void)
{
    NJS_PLANE plane = {0.0F, 0.0F, 1.0F, 0.0F};
    return (int)njIsParallelPL2PL(&plane, &plane);
}
