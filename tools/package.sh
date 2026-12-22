#!/bin/sh
# Package a release from a finished build (used locally and by .github/workflows/release.yml).
#   tools/package.sh windows VERSION BUILD_DIR OUT_DIR   -> ProjectJusticeRecomp-VERSION-windows-x64.zip
#   tools/package.sh linux   VERSION BUILD_DIR OUT_DIR   -> ProjectJusticeRecomp-VERSION-x86_64.AppImage
#                                                           (needs appimagetool on PATH or $APPIMAGETOOL)
# Nothing from the game is in either package: the player's disc is translated on their PC (src/builder.cpp).
set -eu
platform="$1"; version="$2"; build="$(cd "$3" && pwd)"; out="$4"
root="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$out"; out="$(cd "$out" && pwd)"
stage="$out/stage-$platform"
rm -rf "$stage"; mkdir -p "$stage"

copy_common() { # $1 = the program's folder
    cp -rL "$build/game/builder" "$1/builder"
    rm -rf "$1/builder/zig/doc"
    cp -r "$build/game/frontend" "$1/frontend"
    cp "$build/game/projectjustice.toml" "$root/LICENSE" "$root/README.md" "$1/"
    cp "$root/dreamcomp/THIRD_PARTY_NOTICES.md" "$1/"
    cp -r "$root/licenses" "$1/licenses"
}

case "$platform" in
windows)
    app="$stage/ProjectJusticeRecomp"
    mkdir -p "$app"
    cp "$build/game/ProjectJusticeRecomp.exe" "$build/game/SDL3.dll" "$root/recomplauncher.json" "$app/"
    copy_common "$app"
    zip="$out/ProjectJusticeRecomp-$version-windows-x64.zip"
    rm -f "$zip"
    (cd "$stage" && zip -qr -9 "$zip" ProjectJusticeRecomp)
    echo "$zip"
    ;;
linux)
    appdir="$stage/AppDir"
    mkdir -p "$appdir/usr/bin" "$appdir/usr/lib" "$appdir/usr/share/icons/hicolor/256x256/apps"
    cp "$build/game/ProjectJusticeRecomp" "$appdir/usr/bin/"
    strip "$appdir/usr/bin/ProjectJusticeRecomp"
    cp "$root/recomplauncher.json" "$appdir/"
    copy_common "$appdir/usr/bin"
    # SDL3 goes with it; the Vulkan loader and the C/C++ runtimes come from the system.
    cp -L "$(ldd "$build/game/ProjectJusticeRecomp" | awk '/libSDL3.so.0/ {print $3}')" "$appdir/usr/lib/libSDL3.so.0"
    cp "$root/res/icon_256.png" "$appdir/projectjusticerecomp.png"
    cp "$root/res/icon_256.png" "$appdir/usr/share/icons/hicolor/256x256/apps/projectjusticerecomp.png"
    cat > "$appdir/projectjusticerecomp.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Project Justice Recompiled
Comment=Project Justice, recompiled for PC from your own disc
Exec=ProjectJusticeRecomp
Icon=projectjusticerecomp
Categories=Game;
Terminal=false
EOF
    cat > "$appdir/AppRun" <<'EOF'
#!/bin/sh
here="$(dirname "$(readlink -f "$0")")"
export LD_LIBRARY_PATH="$here/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$here/usr/bin/ProjectJusticeRecomp" "$@"
EOF
    chmod +x "$appdir/AppRun"
    if [ -n "${APPDIR_ONLY:-}" ]; then echo "$appdir"; exit 0; fi  # (local tests: the AppDir, not packed)
    image="$out/ProjectJusticeRecomp-$version-x86_64.AppImage"
    rm -f "$image"
    ARCH=x86_64 "${APPIMAGETOOL:-appimagetool}" ${APPIMAGE_RUNTIME:+--runtime-file "$APPIMAGE_RUNTIME"} --no-appstream "$appdir" "$image" >/dev/null
    echo "$image"
    ;;
*)  echo "usage: $0 windows|linux VERSION BUILD_DIR OUT_DIR" >&2; exit 1 ;;
esac
