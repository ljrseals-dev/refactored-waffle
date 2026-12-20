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

- `make cxx-test` — compile the implementation as C99, compile the caller as
  C++20, link with the C++ driver, execute 16 deterministic plus 100,000
  fixed-seed cases through both the C entry point and C++ adapter (100,016
  call-through comparisons), and inspect the C object for the unmangled
  `njIsParallelPL2PL` symbol.
- `make test`, `make brute`, `make test-strict`, `make test-sanitize` —
  existing RF-SH4-02 regression suites.

The C-versus-adapter comparison verifies wrapper delegation and mixed-language
linkage; it is not an independent second implementation or an independent
mathematical oracle for the geometry algorithm.

## Evidence status

Implementation and workflow changes are written on the RF-SH4-03 branch.
Local execution from this editing session: NOT RUN.
Host CI run 50681994104 passed on the PR merge ref; the run's C++20 jobs
reported 100,016 call-through comparisons and the unmangled C symbol check
passed. The SH-4 job reported `sh-elf-gcc not found — NOT RUN` and
`sh-elf-objdump unavailable — NOT RUN`.
SH-4 cross-compilation, FIPR/FSRRA disassembly, emulator execution, and
Dreamcast hardware validation: NOT RUN. Host validation does not establish
target ABI acceptance or SH-4 performance.
