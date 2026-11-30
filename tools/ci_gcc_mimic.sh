#!/bin/bash
# Compile MagickCore files on the Mac the way the Linux gcc job of ImageMagick's CI does
# (.github/workflows/main.yml, "Build Linux": -Wall -Wextra -Werror, no -Wno-unused-parameter,
# --with-quantum-depth=16 --enable-hdri=no, no delegate libraries), syntax only.
#
#   tools/ci_gcc_mimic.sh [-D MACRO[=value]]... [-U MACRO]... <file.c>...
#
# tools/ci_linux_warnings.sh does not configure on the Mac; this stands in for its gcc "min"
# configuration: the oracle candidate's magick-baseconfig.h with every
# `MAGICKCORE_*_DELEGATE` define removed, HDRI off, depth 16. -D adds the macro of a branch the
# Mac build does not compile but a CI job does (AGENTS.md, ruling (c) of 2026-11-30), e.g.
# -D MAGICKCORE_BUILD_MODULES -D MAGICKCORE_LTDL_DELEGATE (studio.h derives MODULES_SUPPORT), or -D MAGICKCORE_ZLIB_DELEGATE.
# Prints "ci_gcc_mimic: OK (n file(s))" or the diagnostics, and exits non-zero on any.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
GCC=${GCC:-$(ls /opt/homebrew/bin/gcc-1[0-9] 2>/dev/null | sort -V | tail -1)}
[ -x "$GCC" ] || { echo "ci_gcc_mimic: no Homebrew gcc found (brew install gcc)" >&2; exit 2; }
CAND="$ROOT/build-oracle/cand"
[ -f "$CAND/MagickCore/magick-baseconfig.h" ] || { echo "ci_gcc_mimic: build the candidate first (tools/oracle/build.sh cand)" >&2; exit 2; }
INC="$ROOT/build-oracle/ci-gcc-mimic/MagickCore"
mkdir -p "$INC"
grep -v -E '^#define MAGICKCORE_[A-Z0-9_]+_DELEGATE( |$)' "$CAND/MagickCore/magick-baseconfig.h" \
  | sed -E 's/^(#define MAGICKCORE_HDRI_ENABLE) .*/\1 0/; s/^(#define MAGICKCORE_QUANTUM_DEPTH) .*/\1 16/' \
  > "$INC/magick-baseconfig.h"
defs=() files=()
while [ $# -gt 0 ]; do
  case "$1" in
    -D|-U) defs+=("$1$2"); shift 2 ;;
    -D*|-U*) defs+=("$1"); shift ;;
    *) files+=("$1"); shift ;;
  esac
done
[ ${#files[@]} -gt 0 ] || { sed -n '2,13p' "$0" >&2; exit 2; }
status=0
for f in "${files[@]}"; do
  "$GCC" -fsyntax-only -O0 -Wall -Wextra -Werror -Wno-builtin-declaration-mismatch \
    -DHAVE_CONFIG_H -D_REENTRANT -DMAGICKCORE_HDRI_ENABLE=0 -DMAGICKCORE_QUANTUM_DEPTH=16 \
    "${defs[@]+"${defs[@]}"}" \
    -I"$ROOT/build-oracle/ci-gcc-mimic" -I"$CAND" -I"$ROOT" -idirafter /opt/homebrew/opt/libtool/include \
    -idirafter /opt/homebrew/include -idirafter /opt/homebrew/include/freetype2 -idirafter /opt/homebrew/include/harfbuzz -idirafter /opt/homebrew/include/fribidi \
    "$ROOT/$f" || status=1
done
[ $status = 0 ] && echo "ci_gcc_mimic: OK (${#files[@]} file(s))"
exit $status
