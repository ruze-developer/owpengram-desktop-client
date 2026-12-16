#!/usr/bin/env bash
# Run against an already patched exDesktop checkout. No account or network required.
set -euo pipefail
integration=$(cd "$(dirname "$0")" && pwd)
cd "${1:?pass the patched exDesktop root}"/Telegram
build=$(mktemp -d)
trap 'rm -rf -- "$build"' EXIT
python3 SourceFiles/codegen/scheme/codegen_scheme.py "-o$build/scheme" \
  SourceFiles/mtproto/scheme/api.tl SourceFiles/mtproto/scheme/mtproto.tl
python3 SourceFiles/codegen/scheme/read_233.py "$build"
if [[ -n ${EBLA_QT_PREFIX:-} ]]; then
  lib="$EBLA_QT_PREFIX/lib/x86_64-linux-gnu"
  inc="$EBLA_QT_PREFIX/include/x86_64-linux-gnu/qt6"
  export LD_LIBRARY_PATH="$lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  qt=(-I"$inc" -I"$inc/QtCore" -L"$lib" -lQt6Core)
else
  flags=$(pkg-config --cflags --libs Qt6Core)
  read -ra qt <<< "$flags"
fi
"${CXX:-g++}" -std=c++23 -fPIC -I"$build" -ISourceFiles -Ilib_tl -Ilib_base -Ilib_rpl \
  -IThirdParty/GSL/include -IThirdParty/range-v3/include -IThirdParty/expected/include \
  "$integration/compat_test.cpp" "$build/scheme.cpp" lib_tl/tl/tl_basic_types.cpp \
  "${qt[@]}" -o "$build/compat"
"$build/compat"

