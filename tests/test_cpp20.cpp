/*
 * RF-SH4-03 C++20-to-C ABI and behavioral parity test.
 * The C object is compiled separately in C99 mode and linked into this test.
 */
#include <ninja_cpp20.hpp>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <type_traits>
#include <utility>

static_assert(noexcept(ninja::geometry::is_parallel(
    std::declval<NJS_PLANE&>(), std::declval<NJS_PLANE&>())),
    "adapter must be noexcept");
static_assert(std::is_same_v<decltype(ninja::geometry::is_parallel(
    std::declval<NJS_PLANE&>(), std::declval<NJS_PLANE&>())), Bool>,
    "adapter preserves Bool");

namespace {
int failures = 0;

NJS_PLANE plane(Float x, Float y, Float z, Float d = 0.0F)
{
    NJS_PLANE value = {x, y, z, d};
    return value;
}

void check(const char* label, NJS_PLANE a, NJS_PLANE b)
{
    const Bool c_result = njIsParallelPL2PL(&a, &b);
    const Bool cpp_result = ninja::geometry::is_parallel(a, b);
    if (c_result != cpp_result) {
        std::printf("FAIL %-28s C=%d C++=%d\\n", label,
                    static_cast<int>(c_result), static_cast<int>(cpp_result));
        ++failures;
    }
}

void check_corpus()
{
    const NJS_PLANE z0 = plane(0.0F, 0.0F, 1.0F);
    const NJS_PLANE x0 = plane(1.0F, 0.0F, 0.0F);
    check("parallel", z0, plane(0.0F, 0.0F, 3.0F));
    check("anti-parallel", z0, plane(0.0F, 0.0F, -1.0F));
    check("perpendicular", z0, x0);
    check("distance ignored", plane(0, 0, 1, -1000), plane(0, 0, 2, 900));
    check("threshold below", z0, plane(std::sqrt(1.0F - 0.974F * 0.974F), 0, 0.974F));
    check("threshold above", z0, plane(std::sqrt(1.0F - 0.976F * 0.976F), 0, 0.976F));
    check("zero lhs", plane(0, 0, 0), z0);
    check("zero rhs", z0, plane(0, 0, 0));
    check("subnormal squared", plane(std::numeric_limits<Float>::denorm_min(), 0, 0), z0);
    check("NaN lhs", plane(std::numeric_limits<Float>::quiet_NaN(), 0, 1), z0);
    check("positive infinity", plane(std::numeric_limits<Float>::infinity(), 0, 1), z0);
    check("negative infinity", z0, plane(0, 0, -std::numeric_limits<Float>::infinity()));
}

void check_randomized()
{
    std::uint32_t state = 0xC0FFEEu;
    auto next = [&state]() -> std::uint32_t {
        state = state * 1664525u + 1013904223u;
        return state;
    };
    for (int i = 0; i < 100000; ++i) {
        const Float ax = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const Float ay = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const Float az = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const Float bx = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const Float by = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const Float bz = static_cast<Float>(static_cast<std::int32_t>(next())) / 2147483648.0F;
        const int e1 = static_cast<int>(next() % 31u) - 15;
        const int e2 = static_cast<int>(next() % 31u) - 15;
        check("randomized parity",
              plane(std::ldexp(ax, e1), std::ldexp(ay, e1), std::ldexp(az, e1)),
              plane(std::ldexp(bx, e2), std::ldexp(by, e2), std::ldexp(bz, e2)));
    }
}
} // namespace

int main()
{
    check_corpus();
    check_randomized();
    if (failures != 0) {
        std::printf("RF-SH4-03: %d C/C++ parity failures\\n", failures);
        return 1;
    }
    std::puts("RF-SH4-03: C++20 wrapper parity PASS (100000 randomized pairs + edge corpus)");
    return 0;
}
