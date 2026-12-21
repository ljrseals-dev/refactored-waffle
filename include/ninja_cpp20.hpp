/* RF-SH4-04 optional host/tooling C++20 adapter. */
#ifndef NINJA_CPP20_HPP
#define NINJA_CPP20_HPP
#include <cstddef>
#include <type_traits>
#include <utility>
#include <ninja.h>
namespace ninja { namespace geometry {
static_assert(sizeof(Float) == 4, "Float must be 32-bit");
static_assert(sizeof(NJS_PLANE) == 16, "NJS_PLANE layout changed");
static_assert(alignof(NJS_PLANE) == alignof(Float), "NJS_PLANE alignment changed");
static_assert(offsetof(NJS_PLANE, vx) == 0);
static_assert(offsetof(NJS_PLANE, vy) == 4);
static_assert(offsetof(NJS_PLANE, vz) == 8);
static_assert(offsetof(NJS_PLANE, d) == 12);
static_assert(std::is_standard_layout_v<NJS_PLANE>);
static_assert(std::is_trivially_copyable_v<NJS_PLANE>);
using c_api_signature = Bool (*)(NJS_PLANE *, NJS_PLANE *);
static_assert(std::is_same_v<decltype(&::njIsParallelPL2PL), c_api_signature>,
              "legacy C function signature changed");
[[nodiscard]] inline Bool is_parallel(NJS_PLANE& first, NJS_PLANE& second) noexcept
{ return ::njIsParallelPL2PL(&first, &second); }
static_assert(noexcept(is_parallel(std::declval<NJS_PLANE&>(),
                                   std::declval<NJS_PLANE&>())),
              "adapter must remain noexcept");
} }
#endif
