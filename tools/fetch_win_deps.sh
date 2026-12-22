#!/bin/bash
# Fetch what cross-compiling for Windows from Linux needs, into build/:
#   build/zig/                zig 0.17.0: `zig cc/c++ -target x86_64-windows-gnu`
#   build/win-deps/SDL3/      SDL3 3.4.22 MinGW development package (zlib licence)
#   build/win-deps/include/   Vulkan headers 1.4.350.1 (Apache-2.0 OR MIT)
#   build/win-deps/lib/       import library of vulkan-1.dll (the graphics driver installs the DLL)
#   build/zig-win/            compiler wrappers for cmake/zig-windows.cmake
# Each download is checked against its sha256 before use. Safe to re-run.
set -euo pipefail
cd "$(dirname "$0")/.."
DL=build/dl
mkdir -p "$DL" build/win-deps/include build/win-deps/lib

fetch() {  # url sha256 file
    [ -f "$DL/$3" ] || { curl -fsSL --proto '=https' -o "$DL/$3.part" "$1" && mv "$DL/$3.part" "$DL/$3"; }
    echo "$2  $DL/$3" | sha256sum -c --quiet
}

tools/fetch_zig.sh linux

SDL=SDL3-devel-3.4.22-mingw
fetch "https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/$SDL.tar.gz" \
      ae41d22d9ce52214e9d691415caaa1205d9e3eedd0a903a87b0202dba73975c0 "$SDL.tar.gz"
if [ ! -d build/win-deps/SDL3 ]; then
    tar -xzf "$DL/$SDL.tar.gz" -C "$DL" && mv "$DL/SDL3-3.4.22/x86_64-w64-mingw32" build/win-deps/SDL3
fi
VK=vulkan-sdk-1.4.350.1
fetch "https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/$VK.tar.gz" 6d1bb65e49520344cc0a48af3dc02e993781efff14c7ebdcb8ae9fa23ddf7e83 "Vulkan-Headers-$VK.tar.gz"
if [ ! -d build/win-deps/include/vulkan ]; then
    tar -xzf "$DL/Vulkan-Headers-$VK.tar.gz" -C "$DL"
    cp -r "$DL/Vulkan-Headers-$VK/include/"* build/win-deps/include/
    cp "$DL/Vulkan-Headers-$VK/LICENSE.md" build/win-deps/include/vulkan/
fi
# vulkan-1.lib: every core entry point the headers declare, by name.
if [ ! -f build/win-deps/lib/libvulkan-1.a ]; then
    { echo 'LIBRARY "vulkan-1.dll"'; echo EXPORTS
      grep -ohE 'VKAPI_CALL vk[A-Za-z0-9]+\(' build/win-deps/include/vulkan/vulkan_core.h build/win-deps/include/vulkan/vulkan_win32.h |
          sed -E 's/VKAPI_CALL (vk[A-Za-z0-9]+)\(/\1/' | sort -u; } > build/win-deps/lib/vulkan-1.def
    build/zig/zig dlltool -d build/win-deps/lib/vulkan-1.def -l build/win-deps/lib/libvulkan-1.a -m i386:x86-64
fi

# Compiler wrappers: CMake wants one program per tool.
W=build/zig-win
mkdir -p "$W/include"
Z="$PWD/build/zig/zig"
for t in cc c++; do
    printf '#!/bin/sh\nexec "%s" %s -target x86_64-windows-gnu -isystem "%s/include" "$@"\n' "$Z" "$t" "$PWD/$W" > "$W/$t"
done
# Windows headers are case-insensitive and code spells them as MSVC does: forwarders to MinGW's names.
for h in Windows.h ShlObj.h Psapi.h DbgHelp.h; do
    echo "#include <$(echo "$h" | tr 'A-Z' 'a-z')>" > "$W/include/$h"
done
for t in ar ranlib rc; do printf '#!/bin/sh\nexec "%s" %s "$@"\n' "$Z" "$t" > "$W/$t"; done
chmod +x "$W"/cc "$W"/c++ "$W"/ar "$W"/ranlib "$W"/rc
echo "ok: build/zig, build/win-deps, build/zig-win"
