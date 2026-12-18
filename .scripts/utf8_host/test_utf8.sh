#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${MULTILINGUAL_SRC:?Set MULTILINGUAL_SRC to the LCDI2C_Multilingual src directory (tested commit f2eed95c2c6a7b76e1029e23fbf828a1afc2d8c7)}"
bin="$(mktemp)"
trap 'rm -f "$bin"' EXIT
"${CXX:-g++}" -std=c++11 -DARDUINO=100 -fsanitize=address,undefined -fno-sanitize-recover=all -g \
  -I.scripts/utf8_host/utf8_stubs -Isrc -I"$MULTILINGUAL_SRC" \
  .scripts/utf8_host/utf8_adapter.cpp src/renderer/CharacterDisplayRenderer.cpp \
  src/renderer/MenuRenderer.cpp src/MenuItem.cpp src/LcdMenu.cpp src/MenuScreen.cpp \
  "$MULTILINGUAL_SRC/base/LCDI2C_Table.cpp" "$MULTILINGUAL_SRC/ROM/Western.cpp" -o "$bin"
ASAN_OPTIONS="${ASAN_OPTIONS:-detect_leaks=0}" "$bin"
echo 'UTF-8 host tests passed'
