/*
 * RF-SH4-03 — optional C++20 host adapter.
 *
 * This header is deliberately not included by the C99 or SH-4 production
 * build. It forwards directly to the existing C ABI and owns no memory.
 */
#ifndef NINJA_CPP20_HPP
#define NINJA_CPP20_HPP

#include <ninja.h>

namespace ninja {
namespace geometry {

[[nodiscard]] inline Bool is_parallel(const NJS_PLANE& lhs,
                                      const NJS_PLANE& rhs) noexcept
{
    return njIsParallelPL2PL(
        const_cast<NJS_PLANE*>(&lhs),
        const_cast<NJS_PLANE*>(&rhs));
}

} // namespace geometry
} // namespace ninja

#endif /* NINJA_CPP20_HPP */
