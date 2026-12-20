/*
 * RF-SH4-03 — optional C++20 host adapter.
 * Not included by the C99 or SH-4 production build.
 */
#ifndef NINJA_CPP20_HPP
#define NINJA_CPP20_HPP

#include <ninja.h>

namespace ninja {
namespace geometry {

/* Match the legacy non-const C signature; no cast-away-const is required. */
[[nodiscard]] inline Bool is_parallel(NJS_PLANE& lhs,
                                      NJS_PLANE& rhs) noexcept
{
    return njIsParallelPL2PL(&lhs, &rhs);
}

} // namespace geometry
} // namespace ninja

#endif /* NINJA_CPP20_HPP */
