#!/bin/bash
# Mac/Linux: exercise the production cooking pad writer against original x86 game readers.
# Usage: bash tools/test-cooking-native.sh /external/path/boot.bin [/tmp/report.json]
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
[[ $# -ge 1 ]] || { echo "Usage: $0 boot.bin [report.json]" >&2; exit 2; }
boot=$1
report=${2:-/tmp/dcp-cooking-native-report.json}
work=$(mktemp -d /tmp/dcp-cooking-native.XXXXXX)
trap 'rm -rf "$work"' EXIT
for source in ai_cooking ai_cooking_profiles ai_cooking_recipes ai_cooking_hooks guest_hook; do
    clang -c -std=gnu11 -O1 -I"$root/src" "$root/src/$source.c" -o "$work/$source.o"
done
clang++ -std=c++20 -O1 -I"$root/src" -DDCP_SOURCE_DIR=\"$root\" \
    "$root/tests/ai_cooking_tests.cpp" "$work"/*.o -o "$work/cooktests"
"$work/cooktests" --export-native-pads "$work/pads"
python3 "$root/tools/cooking_native_probe.py" "$boot" "$work/pads" --report "$report"
python3 "$root/tools/cooking_motion_native_probe.py" "$boot" "$work/pads" --report "${report%.json}-motion.json"
echo "Report: $report"
