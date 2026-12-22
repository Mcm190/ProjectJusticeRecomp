# Cross-compile for 64-bit Windows from Linux with zig (tools/fetch_win_deps.sh sets it up).
#   cmake -S . -B build-win -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/zig-windows.cmake
# Not MSVC: the game code built on the player's PC (zig's clang, x86_64-windows-gnu) calls virtual functions of the
# program's Memory class, so both sides need the same C++ ABI.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
get_filename_component(_root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(_w "${_root}/build/zig-win")
set(CMAKE_C_COMPILER "${_w}/cc")
set(CMAKE_CXX_COMPILER "${_w}/c++")
set(CMAKE_AR "${_w}/ar" CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB "${_w}/ranlib" CACHE FILEPATH "" FORCE)
set(CMAKE_RC_COMPILER "${_w}/rc")
set(SDL3_DIR "${_root}/build/win-deps/SDL3/lib/cmake/SDL3" CACHE PATH "" FORCE)
set(Vulkan_INCLUDE_DIR "${_root}/build/win-deps/include" CACHE PATH "" FORCE)
set(Vulkan_LIBRARY "${_root}/build/win-deps/lib/libvulkan-1.a" CACHE FILEPATH "" FORCE)
set(CMAKE_FIND_ROOT_PATH "${_root}/build/win-deps")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)
