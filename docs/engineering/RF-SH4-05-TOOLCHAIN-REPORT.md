# RF-SH4-05 SH-4 Toolchain Report

Status: BLOCKED — target dependencies not provisioned in the connected GitHub runner.

## Required target environment

- KallistiOS checkout and recorded immutable revision.
- `sh-elf-gcc` and `sh-elf-objdump` from the same toolchain installation.
- Actual target triple from `sh-elf-gcc -dumpmachine`.
- GCC version and compiler configuration output.
- Real SH4ZAM SDK headers containing `sg_xpt.h`.
- Header include trace proving the SH4ZAM header was selected ahead of the repository host shim.

KallistiOS supplies the SH-4 toolchain infrastructure; it does not establish the availability of the separate SH4ZAM headers.

## Build invocation

```sh
KOS_ENV=/path/to/kos/environ.sh \
SH4ZAM_INCLUDE=/path/to/real/sh4zam/include \
bash scripts/kos-build.sh
```

The script records KOS revision when `KOS_BASE` is a Git checkout, compiler version, target triple, Binutils version, compiler configuration, flags, include path, object/disassembly hashes.

## Prior CI evidence

RF-SH4-04 run `50698897547` reported:
- `sh-elf-gcc unavailable`
- no configured real `SH4ZAM_INCLUDE`
- no target object or disassembly artifact

## Current status

KOS revision: NOT CAPTURED  
SH-4 GCC version: NOT RUN  
Binutils version: NOT RUN  
Target triple: NOT RUN  
Real SH4ZAM header path: NOT PROVIDED  
Target compile: BLOCKED  
Target include trace: NOT RUN

No unverified container image or host compatibility shim is substituted for these dependencies.
