/*
 * RF-SH4-03: optional C++20 adapter for the unchanged Sega Ninja C API.
 *
 * This header is host/tooling-only. It adds no target dependency, storage,
 * allocation, exceptions, RTTI, or alternate implementation.
 */
#ifndef NINJA_CPP20_HPP
#define NINJA_CPP20_HPP

#include <ninja.h>

namespace ninja {
namespace geometry {

/* Thin, allocation-free, noexcept call-through. The C API accepts mutable
 * pointers, so the adapter deliberately accepts mutable references rather
 * than casting away constness or changing the legacy declaration. */
[[nodiscard]] inline Bool is_parallel(NJS_PLANE& first,
                                      NJS_PLANE& second) noexcept
{
    return ::njIsParallelPL2PL(&first, &second);
}

} // namespace geometry
} // namespace ninja

#endif /* NINJA_CPP20_HPP */
