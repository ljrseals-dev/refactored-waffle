#!/usr/bin/env bash
# Run with: KOS_ENV=/path/to/kos/environ.sh SH4ZAM_INCLUDE=/path/to/sdk/include bash scripts/kos-build.sh
set -euo pipefail
KOS_ENV="${KOS_ENV:-${KOS_BASE:-}/environ.sh}"
if [[ ! -f "$KOS_ENV" ]]; then echo "BLOCKED: KOS environment not found: $KOS_ENV" >&2; exit 2; fi
# shellcheck disable=SC1090
source "$KOS_ENV"
SH_CC="${SH_CC:-${KOS_CC:-sh-elf-gcc}}"
SH_OBJDUMP="${SH_OBJDUMP:-sh-elf-objdump}"
command -v "$SH_CC" >/dev/null 2>&1 || { echo "BLOCKED: missing $SH_CC" >&2; exit 2; }
command -v "$SH_OBJDUMP" >/dev/null 2>&1 || { echo "BLOCKED: missing $SH_OBJDUMP" >&2; exit 2; }
[[ -n "${SH4ZAM_INCLUDE:-}" && -f "$SH4ZAM_INCLUDE/sg_xpt.h" ]] || {
  echo "BLOCKED: SH4ZAM_INCLUDE must contain the real target sg_xpt.h" >&2; exit 2;
}
"$SH_CC" --version
"$SH_OBJDUMP" --version | head -n 1
exec make sh4-disassembly SH_CC="$SH_CC" SH_OBJDUMP="$SH_OBJDUMP" SH4ZAM_INCLUDE="$SH4ZAM_INCLUDE"
