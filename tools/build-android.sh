#!/bin/bash
# macOS build of the Android package (arm64, FEXCore + video core), the steps of tools/build-android.ps1 -Fex -Gpu.
# Reuses what is already on this machine: the Android SDK, Homebrew cmake/ninja/glslang, a JDK 21, the FEX checkout and
# build in build/android/fex and build/android/fex-out, and the Android headers/libraries of ../dcp-android-deps/prefix.
# Usage: tools/build-android.sh [Debug|Release]   (output: build/android/apk/dcp-android-<config>.apk)
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
cfg=${1:-Debug}
A=$root/build/android
SDK=${ANDROID_HOME:-$HOME/Library/Android/sdk}
PREFIX=${DCP_ANDROID_PREFIX:-$HOME/Code/dcp-android-deps/prefix}
NDK=$A/android-ndk-r30
NDK_VERSION=$(sed -n 's/^dcp.ndkVersion=//p' "$root/android/gradle.properties")
FEX_COMMIT=f2b679f6028ce1c38875233aecfcf5d3f8ebecec
ADRENOTOOLS_COMMIT=8fae8ce254dfc1344527e05301e43f37dea2df80
DASH_UI=${DCP_RUNE_UI:-$root/build-android/rune-ui}
ICON=${DCP_ICON:-$root/build-android/icon0.png}
TURNIP=${DCP_TURNIP_ASSETS:-$HOME/Code/dcp-android-upstream/duo-turnip/assets}
export JAVA_HOME=${JAVA_HOME_21:-$(/usr/libexec/java_home -v 21)}
step() { printf '\n== %s\n' "$*"; }

step "NDK $NDK_VERSION"
[[ -f $NDK/source.properties ]] || { echo "no NDK r30 in $NDK" >&2; exit 1; }
[[ -e $SDK/ndk/$NDK_VERSION ]] || ln -s "$NDK" "$SDK/ndk/$NDK_VERSION"

step "FEX ${FEX_COMMIT:0:7}"
[[ $(git -C "$A/fex" rev-parse HEAD) == "$FEX_COMMIT" ]] || { echo "build/android/fex is not at $FEX_COMMIT" >&2; exit 1; }
# Regenerate build files from source, including after moving the checkout.
cmake --fresh -S "$A/fex" -B "$A/fex-out" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-30 -DANDROID_STL=c++_shared \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_FEXCORE_ONLY=ON -DFEXCORE_SMOKE_SOURCE= \
  -DBUILD_FEXCONFIG=OFF -DBUILD_TESTING=OFF -DBUILD_THUNKS=OFF \
  -DENABLE_JEMALLOC_GLIBC_ALLOC=OFF -DENABLE_LTO=OFF -DENABLE_OFFLINE_TELEMETRY=OFF \
  -DENABLE_CCACHE=OFF -DTUNE_CPU=none -DTUNE_ARCH=armv8-a \
  -DDATA_DIRECTORY=/nonexistent/fex-emu -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
  -DPython_EXECUTABLE="$(command -v python3)" >/dev/null
cmake --build "$A/fex-out" --parallel 8 --target FEXCore Common CommonTools JemallocLibs rpmalloc | tail -1
printf 'fingerprint=macos\n' > "$A/fex-out/dcp-fex-build.txt"
mkdir -p "$A/notices/fex"
for f in "$A"/fex/LICENSE*; do cp "$f" "$A/notices/fex/FEX-$(basename "$f")"; done

step "Video core headers ($PREFIX)"
H=$A/gpu-deps/include
mkdir -p "$H/vma" "$A/notices/gpu" "$A/notices/libpng" "$A/notices/freetype" "$A/notices/openssl"
for d in boost fmt tsl vulkan vk_video SDL3 xxhash.h xxh3.h; do ln -sfn "$PREFIX/include/$d" "$H/$d"; done
ln -sfn "$PREFIX/include/vk_mem_alloc.h" "$H/vma/vk_mem_alloc.h"

step "OpenSSL ($PREFIX)"
O=$A/openssl-prefix
mkdir -p "$O"
for f in libcrypto.a libssl.a; do ln -sfn "$PREFIX/lib/$f" "$O/$f"; done
ln -sfn "$PREFIX/include" "$O/include"

step "libadrenotools ${ADRENOTOOLS_COMMIT:0:7}"
AS=$A/adrenotools/src AB=$A/adrenotools/build-arm64
if [[ ! -d $AS/.git ]]; then
  git clone -q --filter=blob:none --no-checkout https://github.com/bylaws/libadrenotools.git "$AS"
  git -C "$AS" -c advice.detachedHead=false checkout -q --detach "$ADRENOTOOLS_COMMIT"
  git -C "$AS" submodule update -q --init -- lib/linkernsbypass
fi
cmake --fresh -S "$AS" -B "$AB" -G Ninja -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=30 -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_SHARED_LINKER_FLAGS=-Wl,-z,max-page-size=16384 >/dev/null
cmake --build "$AB" --target adrenotools hook_impl main_hook | tail -1
mkdir -p "$A/adrenotools/jni/arm64-v8a" "$A/notices/adrenotools"
cp "$AB"/src/hook/libhook_impl.so "$AB"/src/hook/libmain_hook.so "$A/adrenotools/jni/arm64-v8a/"
cp "$AS/LICENSE" "$A/notices/adrenotools/libadrenotools-LICENSE"
cp "$AS/lib/linkernsbypass/LICENSE" "$A/notices/adrenotools/linkernsbypass-LICENSE"

step "GPU driver: Duo Turnip in place of the bundled Turnip ($TURNIP)"
# Upstream bundles drivers from android/drivers/*.txt (assets/drivers/<id>/driver.txt + package). The Duo's Adreno 722
# draws vertical stripes with upstream's Turnip 26.3.1, so the Automatic choice (id "turnip") carries the Duo build.
PKG=$(ls "$TURNIP"/turnip/*.zip 2>/dev/null | head -1)
[[ -f $PKG ]] || { echo "no Duo Turnip zip in $TURNIP/turnip" >&2; exit 1; }
DRV=$A/driver-assets/drivers/turnip
rm -rf "$A/driver-assets"; mkdir -p "$DRV"
cp "$PKG" "$DRV/"
python3 - "$root/android/drivers/turnip.txt" "$PKG" "$DRV/driver.txt" <<'PY'
import hashlib, os, sys, zipfile
src, pkg, out = sys.argv[1:4]
lib = zipfile.ZipFile(pkg).read('vulkan.turnip.so')
values = {'name': 'Turnip Duo (Mesa)', 'version': '26.99.99-duo51', 'package': os.path.basename(pkg),
          'url': 'local', 'sha256': hashlib.sha256(open(pkg, 'rb').read()).hexdigest(),
          'library-sha256': hashlib.sha256(lib).hexdigest()}
lines = ['# Duo build: Mesa Turnip 26.99.99 for the Adreno 722 (tools/build-android.sh), in place of upstream turnip.txt.']
for line in open(src).read().splitlines():
    key = line.split(None, 1)[0] if line.strip() and not line.startswith('#') else None
    if key in values: line = f'{key:<15} {values[key]}'
    if not line.startswith('#'): lines.append(line)
open(out, 'w').write('\n'.join(lines) + '\n')
PY

step "Dashboard pictures ($DASH_UI)"
D=$A/dash-assets/dashboard
rm -rf "$D"; mkdir -p "$D"
if [[ -d $DASH_UI/ui ]]; then
  rsync -a --exclude '*.before-*' "$DASH_UI/" "$D/"
else
  echo "note: no dashboard pictures in $DASH_UI (tools/android_dash_build.py makes them)" >&2
fi

step "Launcher icon ($ICON)"
R=$A/icon-res
rm -rf "$R"; cp -R "$root/android/app/src/main/res" "$R"
if [[ -f $ICON ]]; then
  python3 - "$ICON" "$R" <<'PY'
import sys
from PIL import Image
src, res = sys.argv[1:3]
img = Image.open(src).convert('RGBA')
for d, px in (('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)):
    base = f'{res}/mipmap-{d}/'
    img.resize((px, px), Image.LANCZOS).save(base + 'ic_launcher.png')
    img.resize((px, px), Image.LANCZOS).save(base + 'ic_launcher_round.png')
    # Adaptive foreground: a 108 dp layer whose middle 72 dp shows; the art fills 80 dp of it.
    layer, art = px * 108 // 48, px * 80 // 48
    fg = Image.new('RGBA', (layer, layer), (0, 0, 0, 0))
    fg.paste(img.resize((art, art), Image.LANCZOS), ((layer - art) // 2, (layer - art) // 2))
    fg.save(base + 'ic_launcher_foreground.png')
PY
  sed -i '' -E 's/>#[0-9A-Fa-f]+</>#000000</' "$R/values/ic_launcher_background.xml"
  iconprop=(-Pdcp.iconRes="$R")
else
  echo "note: no $ICON; the APK keeps the upstream icon" >&2
  iconprop=()
fi

step "Gradle 8.9 ($JAVA_HOME)"
G=$A/gradle-8.9
if [[ ! -x $G/bin/gradle ]]; then
  curl -fsSL -o "$A/gradle-8.9-bin.zip" https://services.gradle.org/distributions/gradle-8.9-bin.zip
  (cd "$A" && unzip -q -o gradle-8.9-bin.zip && rm gradle-8.9-bin.zip)
fi
printf 'sdk.dir=%s\ncmake.dir=%s\n' "$SDK" "$(dirname "$(dirname "$(command -v cmake)")")" > "$root/android/local.properties"
fp="$(date -u +%Y%m%d.%H%M%S).$(git -C "$root" rev-parse --short HEAD)"
[[ -z $(git -C "$root" status --porcelain) ]] || fp="$fp+local"
# libdcp_android.so carries the same value (android/native/jni_bridge.cpp); GameActivity refuses a mismatch.
mkdir -p "$A/generated/arm64-v8a"
printf '// Written by tools/build-android.sh before each build.\n#define DCP_BUILD_FINGERPRINT "%s"\n' "$fp" \
  > "$A/generated/arm64-v8a/dcp_build_fingerprint.h"
# Release: signed with the SDK's debug keystore unless the dcpRelease* properties name another one, so it updates the
# package installed from build/android or from a re-signed upstream APK in place.
sign=()
if [[ $cfg == Release && -z ${ORG_GRADLE_PROJECT_dcpReleaseStoreFile:-} ]]; then
  sign=(-PdcpReleaseStoreFile="$HOME/.android/debug.keystore" -PdcpReleaseStorePassword=android
        -PdcpReleaseKeyAlias=androiddebugkey -PdcpReleaseKeyPassword=android)
fi
"$G/bin/gradle" -p "$root/android" --no-daemon --max-workers=8 "assemble$cfg" ${sign[@]+"${sign[@]}"} ${iconprop[@]+"${iconprop[@]}"} \
  -Pdcp.abis=arm64-v8a -Pdcp.cmakeVersion="$(cmake --version | sed -n '1s/.* //p')" \
  -Pdcp.fexSourceDir="$A/fex" -Pdcp.fexBuildDir="$A/fex-out" -Pdcp.fexCommit=$FEX_COMMIT -Pdcp.fexFingerprint=macos \
  -Pdcp.gpuHeaders="$H" -Pdcp.glslang="$(command -v glslang)" -Pdcp.opensslDir="$O" \
  -Pdcp.adrenotoolsSourceDir="$AS" -Pdcp.adrenotoolsBuildDir="$AB" -Pdcp.adrenotoolsHooks="$A/adrenotools/jni" \
  -Pdcp.driverAssets="$A/driver-assets" -Pdcp.dashAssets="$A/dash-assets" -Pdcp.buildFingerprint="$fp"
lc=$(tr '[:upper:]' '[:lower:]' <<<"$cfg")
mkdir -p "$A/apk"
cp "$A/gradle/app/outputs/apk/$lc/app-$lc.apk" "$A/apk/dcp-android-$lc.apk"
echo "APK: $A/apk/dcp-android-$lc.apk ($fp)"
