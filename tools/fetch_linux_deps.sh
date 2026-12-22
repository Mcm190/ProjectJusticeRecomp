#!/bin/bash
# For distributions without SDL 3 (the release build on Ubuntu 24.04), into build/linux-deps/:
#   SDL3 3.4.22, built from source, and the Vulkan headers 1.4.350.1
# Configure with -DCMAKE_PREFIX_PATH=$PWD/build/linux-deps -DVulkan_INCLUDE_DIR=$PWD/build/linux-deps/include
set -euo pipefail
cd "$(dirname "$0")/.."
DL=build/dl; P="$PWD/build/linux-deps"
mkdir -p "$DL" "$P/include"
fetch() {  # url sha256 file
    [ -f "$DL/$3" ] || { curl -fsSL --proto '=https' -o "$DL/$3.part" "$1" && mv "$DL/$3.part" "$DL/$3"; }
    echo "$2  $DL/$3" | sha256sum -c --quiet
}
SDL=SDL3-3.4.22
fetch "https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/$SDL.tar.gz" \
      60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427 "$SDL.tar.gz"
VK=vulkan-sdk-1.4.350.1
fetch "https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/$VK.tar.gz" 6d1bb65e49520344cc0a48af3dc02e993781efff14c7ebdcb8ae9fa23ddf7e83 "Vulkan-Headers-$VK.tar.gz"
if [ ! -d "$P/include/vulkan" ]; then
    tar -xzf "$DL/Vulkan-Headers-$VK.tar.gz" -C "$DL" && cp -r "$DL/Vulkan-Headers-$VK/include/"* "$P/include/"
fi
if [ ! -d "$P/include/SDL3" ]; then
    tar -xzf "$DL/$SDL.tar.gz" -C "$DL"
    cmake -S "$DL/$SDL" -B build/sdl3 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$P" \
          -DCMAKE_INSTALL_LIBDIR=lib -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_EXAMPLES=OFF -DSDL_TESTS=OFF
    cmake --build build/sdl3 && cmake --install build/sdl3 > /dev/null
fi
echo "ok: build/linux-deps"
