/*
 * RF-SH4-04 mixed-language ABI and behavior test.
 * The implementation object is compiled as C99; this file is compiled C++20.
 */
#include <ninja_cpp20.hpp>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <type_traits>
#include <utility>

static_assert(sizeof(Float) == 4);
static_assert(sizeof(NJS_PLANE) == 16);
static_assert(alignof(NJS_PLANE) == alignof(Float));
static_assert(offsetof(NJS_PLANE, vx) == 0);
static_assert(offsetof(NJS_PLANE, vy) == 4);
static_assert(offsetof(NJS_PLANE, vz) == 8);
static_assert(offsetof(NJS_PLANE, d) == 12);
static_assert(std::is_standard_layout_v<NJS_PLANE>);
static_assert(std::is_trivially_copyable_v<NJS_PLANE>);
using expected_c_signature = Bool (*)(NJS_PLANE *, NJS_PLANE *);
static_assert(std::is_same_v<decltype(&::njIsParallelPL2PL), expected_c_signature>);
static_assert(noexcept(ninja::geometry::is_parallel(
    std::declval<NJS_PLANE&>(), std::declval<NJS_PLANE&>())));

namespace {
int failures = 0;
NJS_PLANE plane(Float x, Float y, Float z, Float d = 0.0F) noexcept
{ return NJS_PLANE{x, y, z, d}; }
void check(const char* label, NJS_PLANE first, NJS_PLANE second) noexcept
{
    const Bool c_result = ::njIsParallelPL2PL(&first, &second);
    const Bool cpp_result = ninja::geometry::is_parallel(first, second);
    if (c_result != cpp_result) {
        std::printf("FAIL %s: C=%d C++20=%d\n", label,
                    static_cast<int>(c_result), static_cast<int>(cpp_result));
        ++failures;
    }
}
void deterministic_cases() noexcept
{
    NJS_PLANE z = plane(0.0F, 0.0F, 1.0F);
    check("identical", z, plane(0.0F, 0.0F, 1.0F));
    check("parallel", z, plane(0.0F, 0.0F, 3.0F));
    check("anti-parallel", z, plane(0.0F, 0.0F, -1.0F));
    check("perpendicular-x", z, plane(1.0F, 0.0F, 0.0F));
    check("perpendicular-y", z, plane(0.0F, 1.0F, 0.0F));
    check("distance-ignored", plane(0.0F, 0.0F, 1.0F, -100.0F),
          plane(0.0F, 0.0F, 1.0F, 900.0F));
    check("zero-first", plane(0.0F, 0.0F, 0.0F), z);
    check("zero-second", z, plane(0.0F, 0.0F, 0.0F));
    check("nan-first", plane(std::numeric_limits<Float>::quiet_NaN(), 0, 1), z);
    check("nan-second", z, plane(std::numeric_limits<Float>::quiet_NaN(), 0, 1));
    check("inf-first", plane(std::numeric_limits<Float>::infinity(), 0, 1), z);
    check("inf-second", z, plane(0, 0, std::numeric_limits<Float>::infinity()));
    check("subnormal", plane(std::numeric_limits<Float>::denorm_min(), 0, 0),
          plane(std::numeric_limits<Float>::denorm_min(), 0, 0));
    check("overflow-square", plane(0, 0, 1.0e20F), plane(0, 0, 1.0e20F));
    check("threshold-below", z, plane(std::sqrt(1.0F - 0.974F * 0.974F), 0, 0.974F));
    check("threshold-above", z, plane(std::sqrt(1.0F - 0.976F * 0.976F), 0, 0.976F));
}
void randomized_cases() noexcept
{
    std::uint32_t state = 0xC0FFEEu;
    auto next = [&state]() noexcept {
        state = state * 1664525u + 1013904223u;
        return static_cast<Float>(static_cast<std::int32_t>(state)) / 2147483648.0F;
    };
    for (int i = 0; i < 100000; ++i) {
        const Float scale_a = std::ldexp(1.0F, (i % 31) - 15);
        const Float scale_b = std::ldexp(1.0F, ((i * 7) % 31) - 15);
        NJS_PLANE a = plane(next() * scale_a, next() * scale_a, next() * scale_a);
        NJS_PLANE b = plane(next() * scale_b, next() * scale_b, next() * scale_b);
        check("fixed-seed-random", a, b);
    }
}
}
int main()
{
    deterministic_cases();
    randomized_cases();
    if (failures != 0) {
        std::printf("RF-SH4-04 C++20 compatibility: %d failures\n", failures);
        return 1;
    }
    std::puts("RF-SH4-04 C++20 compatibility: PASS (100016 parity cases)");
    return 0;
}
