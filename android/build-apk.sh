#!/bin/bash
# Packs build-android/libmain.so and SDL3 into an APK (android/README.md): javac + d8, aapt2, zipalign, apksigner.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(dirname "$here")
DEPS=${DEPS:-$(dirname "$root")/dcp-android-deps}
SDK=${ANDROID_HOME:-$HOME/Library/Android/sdk}
BT=$SDK/build-tools/35.0.0
JAR=$SDK/platforms/android-34/android.jar
NDK=${NDK:-$SDK/ndk/28.2.13676358}
O=$root/build-android/apk
OUT=${1:-$root/build-android/dcp-android.apk}
rm -rf "$O"; mkdir -p "$O/classes" "$O/dex" "$O/lib/arm64-v8a"
javac -nowarn -encoding UTF-8 --release 11 -cp "$JAR" -d "$O/classes" \
  $(find "$DEPS/src/SDL3-3.4.18/android-project/app/src/main/java" "$here/java" -name '*.java') 2>&1 | grep -v "^Note:" || true
"$BT/d8" --release --min-api 33 --lib "$JAR" --output "$O/dex" $(find "$O/classes" -name '*.class')
"$BT/aapt2" compile --dir "$here/res" -o "$O/res.zip"
# Launcher icon: the game's own icon0.png, taken from the device (app0/sce_sys) at build time and kept in
# build-android only; game files never go into the repository.
ICON=${DCP_ICON:-$root/build-android/icon0.png}
if [[ ! -f $ICON ]]; then
  adb pull /sdcard/Android/data/dev.dcpsrc.android/files/app0/sce_sys/icon0.png "$ICON" >/dev/null 2>&1 || true
fi
[[ -f $ICON ]] || { echo "no icon0.png: put the game's app0/sce_sys/icon0.png at $ICON (or set DCP_ICON)" >&2; exit 1; }
python3 - "$ICON" "$O/res-icon" <<'PY'
import os, sys
from PIL import Image
src, res = sys.argv[1:3]
img = Image.open(src).convert('RGBA')
for d in ('mipmap-xxxhdpi', 'mipmap-anydpi-v26', 'values'):
    os.makedirs(os.path.join(res, d), exist_ok=True)
img.resize((192, 192), Image.LANCZOS).save(os.path.join(res, 'mipmap-xxxhdpi', 'ic_launcher.png'))
# Adaptive icon: 108 dp layer, the launcher shows about the middle 72 dp; the art fills 80 dp of it.
fg = Image.new('RGBA', (432, 432), (0, 0, 0, 0))
fg.paste(img.resize((320, 320), Image.LANCZOS), (56, 56))
fg.save(os.path.join(res, 'mipmap-xxxhdpi', 'ic_launcher_fg.png'))
open(os.path.join(res, 'values', 'ic_colors.xml'), 'w').write(
    '<resources><color name="ic_launcher_bg">#000000</color></resources>\n')
open(os.path.join(res, 'mipmap-anydpi-v26', 'ic_launcher.xml'), 'w').write(
    '<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">'
    '<background android:drawable="@color/ic_launcher_bg"/>'
    '<foreground android:drawable="@mipmap/ic_launcher_fg"/></adaptive-icon>\n')
PY
"$BT/aapt2" compile --dir "$O/res-icon" -o "$O/res-icon.zip"
"$BT/aapt2" link -o "$O/base.apk" --manifest "$here/AndroidManifest.xml" -I "$JAR" "$O/res.zip" "$O/res-icon.zip"
# Debug info stays in build-android/libmain.so for symbolizing crash addresses.
"$NDK/toolchains/llvm/prebuilt/darwin-x86_64/bin/llvm-strip" --strip-debug -o "$O/lib/arm64-v8a/libmain.so" "$root/build-android/libmain.so"
cp "$DEPS/prefix/lib/libSDL3.so" "$O/lib/arm64-v8a/"
# Turnip (src/android_vulkan.c): libadrenotools' hook libraries and the drivers, taken from the device's
# files/drivers at build time into build-android/drivers (never into the repository).
cp "$root"/build-android/adrenotools/src/hook/lib*_hook.so "$root"/build-android/adrenotools/src/hook/libhook_impl.so \
  "$O/lib/arm64-v8a/"
D=$root/build-android/drivers
for pair in "Turnip_Duo_v5.1:libturnip_duo51.so" "Turnip_Mainline_v32:libturnip_v32.so"; do
  dir=${pair%%:*}; lib=${pair##*:}
  if [[ ! -f $D/$dir/libvulkan_freedreno.so ]]; then
    mkdir -p "$D/$dir"
    adb pull "/sdcard/Android/data/dev.dcpsrc.android/files/drivers/$dir/libvulkan_freedreno.so" "$D/$dir/" >/dev/null 2>&1 || true
  fi
  if [[ -f $D/$dir/libvulkan_freedreno.so ]]; then cp "$D/$dir/libvulkan_freedreno.so" "$O/lib/arm64-v8a/$lib"
  else echo "note: no $dir driver in $D; the APK runs on the system driver" >&2; fi
done
cp "$NDK/toolchains/llvm/prebuilt/darwin-x86_64/sysroot/usr/lib/aarch64-linux-android/libc++_shared.so" "$O/lib/arm64-v8a/" 2>/dev/null || true
# Generated original rune images/text live in the ignored build directory, never source control.
RUNE_UI=${DCP_RUNE_UI:-$root/build-android/rune-ui}
python3 - "$O/base.apk" "$O/unaligned.apk" "$O/dex/classes.dex" "$O/lib" "$RUNE_UI" <<'PY'
import os, sys, zipfile
base, out, dex, libdir, rune_ui = sys.argv[1:6]
with zipfile.ZipFile(base) as src, zipfile.ZipFile(out, 'w') as dst:
    for item in src.infolist():
        dst.writestr(item, src.read(item.filename))
    dst.write(dex, 'classes.dex', compress_type=zipfile.ZIP_DEFLATED)
    for name in ('ui/6_menu_skin.png', 'ui/7_runes.png', 'text/RuneWords.tsv'):
        path = os.path.join(rune_ui, name)
        if os.path.isfile(path):
            dst.write(path, 'assets/dashboard/' + name, compress_type=zipfile.ZIP_DEFLATED)
        else:
            print('note: rune dashboard asset missing:', path)
    # Files the dashboard reads from files/dash_cache (tools/android_dash_build.py); the app copies them out on start.
    cache = os.path.join(rune_ui, 'cache')
    for folder, _, files in sorted(os.walk(cache)):
        for name in sorted(files):
            path = os.path.join(folder, name)
            dst.write(path, 'assets/dashboard/cache/' + os.path.relpath(path, cache).replace(os.sep, '/'),
                      compress_type=zipfile.ZIP_STORED if name.endswith(('.png', '.jpg')) else zipfile.ZIP_DEFLATED)
    if not os.path.isdir(cache):
        print('note: no dashboard cache in', cache, '(tools/android_dash_build.py makes it)')
    for abi in sorted(os.listdir(libdir)):
        for name in sorted(os.listdir(os.path.join(libdir, abi))):
            dst.write(os.path.join(libdir, abi, name), f'lib/{abi}/{name}', compress_type=zipfile.ZIP_STORED)
PY
"$BT/zipalign" -f -P 16 4 "$O/unaligned.apk" "$O/aligned.apk"
KEY=$HOME/.android/debug.keystore
[[ -f $KEY ]] || keytool -genkeypair -keystore "$KEY" -storepass android -alias androiddebugkey -keypass android \
  -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US"
"$BT/apksigner" sign --ks "$KEY" --ks-pass pass:android --v4-signing-enabled false --out "$OUT" "$O/aligned.apk"
ls -la "$OUT"
