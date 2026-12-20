# RF-SH4-03 C++20 Compatibility — Engineering Record

## Scope

This change adds an optional host/tooling C++20 adapter. The production
implementation remains `src/ninja/plane_parallel.c`, compiled as C99.
The legacy `njIsParallelPL2PL(NJS_PLANE *, NJS_PLANE *)` symbol and parameter
types are unchanged. The adapter is a thin, allocation-free, `noexcept`
call-through and is not required by the Dreamcast target build.

## Public interface

Include `<ninja_cpp20.hpp>` from C++20 and call
`ninja::geometry::is_parallel(first, second)`. The arguments are mutable
`NJS_PLANE` references because the legacy C declaration takes mutable
pointers. No const-cast, structure conversion, reinterpret-cast, or duplicate
implementation is used.

The public declaration in `ninja.h` is guarded by `extern "C"` when included
from C++, preserving the unmangled C symbol. Existing C declarations and
structure definitions are otherwise unchanged.

## Validation

Run:

- `make cxx-test` — C99 object + C++20 executable, mixed-language link,
  100,015 C-versus-wrapper parity cases, and host symbol inspection.
- `make test`, `make brute`, `make test-strict`, `make test-sanitize` —
  existing RF-SH4-02 regression suites.

CI has a separate C++20 job. Compiler/tool versions and run identifiers are
recorded from actual CI results, not inferred from workflow configuration.

## Evidence status

Implementation and workflow changes are written on the RF-SH4-03 branch.
Local execution from this editing session: NOT RUN.
SH-4 cross-compilation, FIPR/FSRRA disassembly, emulator execution, and
Dreamcast hardware validation: NOT RUN. Host parity does not establish target
ABI acceptance or SH-4 performance.
