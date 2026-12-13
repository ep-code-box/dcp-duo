#!/bin/bash
# Mac/Linux: original-code cooking input + dungeon requests, with host recognition/cadence regressions.
# Usage: bash tools/test-interactions-native.sh /external/path/boot.bin [/tmp/report-directory]
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
[[ $# -ge 1 ]] || { echo "Usage: $0 boot.bin [report-directory]" >&2; exit 2; }
boot=$1
reports=${2:-/tmp/dcp-interaction-native-reports}
mkdir -p "$reports"
work=$(mktemp -d /tmp/dcp-interaction-native.XXXXXX)
trap 'rm -rf "$work"' EXIT
bash "$root/tools/test-cooking-native.sh" "$boot" "$reports/cooking.json"
python3 "$root/tools/dungeon_native_probe.py" "$boot" --report "$reports/dungeon.json"
clang -std=gnu11 -Wall -Wextra -Werror -fsanitize=address,undefined \
    "$root/tests/dungeon_objects_tests.c" -o "$work/objects"
"$work/objects" "$boot" > "$reports/recognition.log"
clang -std=gnu11 -Wall -Wextra -Werror -fsanitize=address,undefined \
    "$root/tests/dungeon_assist_rune_tests.c" -lm -o "$work/assist"
"$work/assist" > "$reports/selection-and-cadence.log"
echo "Original-code probes and host recognition/1-second cadence checks passed. Reports: $reports"
echo "Scope: headless component checks; no live camp, opening scene, rendering, Android input or Box64 verification."
