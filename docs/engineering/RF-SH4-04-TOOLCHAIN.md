# RF-SH4-04 Toolchain Integration

Status: WRITTEN — NOT RUN.

## Target compiler

Use the KallistiOS SuperH cross-compiler `sh-elf-gcc` and matching
`sh-elf-objdump`. KallistiOS documents its in-tree builder in
`utils/kos-chain`; it builds Binutils, GCC and Newlib for the Dreamcast
`sh-elf` target. Follow the checked-out KOS revision's README/configuration.
Do not depend on an unverified third-party `:latest` container image.

Upstream: https://github.com/KallistiOS/KallistiOS

## Important separate dependency

The repository's `include/sg_xpt.h` is a host-only shim. It is not the
real SH4ZAM target SDK header. KallistiOS provides the compiler and system
environment; it does not establish that SH4ZAM headers are installed.
The target build therefore requires `SH4ZAM_INCLUDE` to point to the real
SDK directory and places that include path before `include/`.

## Build

1. Build/install the SH-4 toolchain using KallistiOS `utils/kos-chain`.
2. Configure and source the KOS environment script (usually
   `$KOS_BASE/environ.sh`).
3. Obtain the real SH4ZAM SDK headers and set their include directory.
4. Run:

```sh
KOS_ENV=/path/to/kos/environ.sh \
SH4ZAM_INCLUDE=/path/to/sh4zam/include \
bash scripts/kos-build.sh
```

## Evidence

Archive KOS commit/configuration, compiler and objdump versions, exact
compile command, function-scoped disassembly, and SHA-256 hashes of the
object and disassembly. Record actual instruction occurrences; do not assume
FIPR/FSRRA counts or claim absence without inspecting the function body.
