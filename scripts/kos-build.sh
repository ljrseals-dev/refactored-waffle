#!/usr/bin/env bash
# KallistiOS SH-4 build and evidence capture.
# Required: KOS_ENV, SH4ZAM_INCLUDE; optional: SH_CC, SH_OBJDUMP, SH4_CFLAGS.
set -euo pipefail
KOS_ENV="${KOS_ENV:-${KOS_BASE:-}/environ.sh}"
if [[ ! -f "$KOS_ENV" ]]; then echo "BLOCKED: KOS environment not found: $KOS_ENV" >&2; exit 2; fi
# shellcheck disable=SC1090
source "$KOS_ENV"
SH_CC="${SH_CC:-${KOS_CC:-sh-elf-gcc}}"
SH_OBJDUMP="${SH_OBJDUMP:-sh-elf-objdump}"
SH4_CFLAGS="${SH4_CFLAGS:--std=c99 -ml -m4-single-only -O2 -fno-fast-math -ffp-contract=off -DSH4_TARGET -DSHZ_VEC3_FAST_PARALLEL}"
command -v "$SH_CC" >/dev/null 2>&1 || { echo "BLOCKED: missing $SH_CC" >&2; exit 2; }
command -v "$SH_OBJDUMP" >/dev/null 2>&1 || { echo "BLOCKED: missing $SH_OBJDUMP" >&2; exit 2; }
[[ -n "${SH4ZAM_INCLUDE:-}" && -f "$SH4ZAM_INCLUDE/sg_xpt.h" ]] || {
  echo "BLOCKED: SH4ZAM_INCLUDE must contain the real target sg_xpt.h" >&2; exit 2;
}
mkdir -p build
{
  echo "KOS_ENV=$KOS_ENV"
  echo "KOS_BASE=${KOS_BASE:-NOT_SET}"
  if [[ -n "${KOS_BASE:-}" && -d "$KOS_BASE/.git" ]]; then
    printf 'KOS_REVISION='
    git -C "$KOS_BASE" rev-parse HEAD
  else
    echo "KOS_REVISION=NOT_CAPTURED (KOS_BASE is not a Git checkout)"
  fi
  echo "SH_CC=$SH_CC"
  "$SH_CC" --version
  printf 'TARGET_TRIPLE='
  "$SH_CC" -dumpmachine
  echo "SH_OBJDUMP=$SH_OBJDUMP"
  "$SH_OBJDUMP" --version | head -n 1
  echo "SH4ZAM_INCLUDE=$SH4ZAM_INCLUDE"
  echo "SH4_CFLAGS=$SH4_CFLAGS"
  echo "SH4_CPPFLAGS=-I$SH4ZAM_INCLUDE -Iinclude"
  "$SH_CC" -v -E - </dev/null
} > build/sh4-toolchain-info.txt 2>&1
make sh4-disassembly SH_CC="$SH_CC" SH_OBJDUMP="$SH_OBJDUMP" SH4ZAM_INCLUDE="$SH4ZAM_INCLUDE" SH4_CFLAGS="$SH4_CFLAGS" SH4_REQUIRED=1
sha256sum build/plane_parallel.o build/plane_parallel.dis build/sh4-toolchain-info.txt
