#!/bin/bash
# Builds libmain.so for Android arm64 (android/README.md). Dependencies: ../dcp-android-deps (build-deps.sh, box64).
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(dirname "$here")
DEPS=${DEPS:-$(dirname "$root")/dcp-android-deps}
NDK=${NDK:-$HOME/Library/Android/sdk/ndk/28.2.13676358}
P=$DEPS/prefix
B=${BUILD:-$root/build-android}
BOX64B=$DEPS/build-box64e
ninja -C "$BOX64B" box64embed dynarec >/dev/null
export PKG_CONFIG_LIBDIR=$P/lib/pkgconfig PKG_CONFIG_SYSROOT_DIR=
cmake -S "$root" -B "$B" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33 \
  -DDCP_DUO=ON -DDCP_ADRENOTOOLS_DIR="$DEPS/src/adrenotools" -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=${BUILD_TYPE:-RelWithDebInfo} \
  -DCMAKE_FIND_ROOT_PATH="$P" -DCMAKE_PREFIX_PATH="$P" -DOPENSSL_ROOT_DIR="$P" -DOPENSSL_USE_STATIC_LIBS=ON \
  -DVulkan_INCLUDE_DIR="$P/include" \
  -DVulkan_LIBRARY="$NDK/toolchains/llvm/prebuilt/darwin-x86_64/sysroot/usr/lib/aarch64-linux-android/33/libvulkan.so" \
  "-DCMAKE_CXX_FLAGS=-fexperimental-library -include exception" \
  -DGLSLANG_COMPILER=$(command -v glslang) \
  -DDCP_BOX64_INCLUDE="$DEPS/box64/src/include" \
  "-DDCP_BOX64_LIBRARIES=-Wl,--whole-archive;$BOX64B/libbox64embed.a;-Wl,--no-whole-archive;$BOX64B/libdynarec.a" \
  >/dev/null
ninja -C "$B" dragons_crown_pro "$@"
