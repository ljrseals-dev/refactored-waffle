/* RF-SH4-04 C99/C++20 ABI and parity checks. */
#include <ninja_cpp20.hpp>
#include <cmath>
#include <cstdio>
#include <limits>
#include <type_traits>
static_assert(sizeof(NJS_PLANE) == 16);
static_assert(alignof(NJS_PLANE) == alignof(Float));
static_assert(offsetof(NJS_PLANE, vx) == 0 && offsetof(NJS_PLANE, vy) == 4);
static_assert(offsetof(NJS_PLANE, vz) == 8 && offsetof(NJS_PLANE, d) == 12);
static_assert(std::is_standard_layout_v<NJS_PLANE>);
static_assert(std::is_trivially_copyable_v<NJS_PLANE>);
static_assert(noexcept(ninja::geometry::is_parallel(
    std::declval<NJS_PLANE&>(), std::declval<NJS_PLANE&>())));
namespace {
int failures = 0;
NJS_PLANE plane(Float x, Float y, Float z, Float d = 0.0F) noexcept
{ return NJS_PLANE{x,y,z,d}; }
void check(const char* label, NJS_PLANE a, NJS_PLANE b, Bool expected) noexcept
{
    Bool c = ::njIsParallelPL2PL(&a, &b);
    Bool cpp = ninja::geometry::is_parallel(a, b);
    if (c != cpp || c != expected) {
        std::printf("FAIL %s expected=%d C=%d C++=%d\\n", label,
                    (int)expected, (int)c, (int)cpp);
        ++failures;
    }
}
}
int main()
{
    NJS_PLANE z = plane(0,0,1);
    check("identical",z,z,TRUE);
    check("antiparallel",z,plane(0,0,-1),TRUE);
    check("perpendicular",z,plane(1,0,0),FALSE);
    check("zero",z,plane(0,0,0),FALSE);
    check("nan",z,plane(std::numeric_limits<Float>::quiet_NaN(),0,1),FALSE);
    check("infinity",z,plane(0,0,std::numeric_limits<Float>::infinity()),FALSE);
    check("threshold-below",z,plane(std::sqrt(1.0F-0.974F*0.974F),0,0.974F),FALSE);
    check("threshold-above",z,plane(std::sqrt(1.0F-0.976F*0.976F),0,0.976F),TRUE);
    if (failures) { std::printf("RF-SH4-04 C++20 ABI/parity: %d failures\\n",failures); return 1; }
    std::puts("RF-SH4-04 C++20 ABI/parity: PASS (8 cases)");
    return 0;
}
