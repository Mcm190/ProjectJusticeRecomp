cmake_minimum_required(VERSION 3.24)
project(projectjustice_recomp VERSION 1.0.0 LANGUAGES C CXX)

# Project Justice (Dreamcast) as a native PC port, built with dreamcomp (vendored in dreamcomp/).
#
# The default build is the one players get: a program without any game code, beside builder/, which turns
# the player's own disc into a game library on their machine (src/builder.cpp). It needs no disc.
#
# -DPJ_LINK_GAME=ON is the development build: the translated code (from game/extracted/, written by
# `dreamcomp/tools/dc.py setup . --disc IMAGE`) is linked straight into the program.
option(PJ_LINK_GAME "Development: link the translated game code into the program (needs a disc)" OFF)
set(PJ_ZIG_DIR "" CACHE PATH "zig for the target system, staged into builder/ (tools/fetch_zig.sh)")
if(NOT PJ_LINK_GAME)
  set(DREAM_GAME_LIBRARY ON CACHE BOOL "" FORCE)
endif()

set(DREAMCOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dreamcomp" CACHE PATH "dreamcomp checkout")
set(DREAM_TRANSLATE_SHARDS 96 CACHE STRING "Files the game code is split over (development build)")
add_subdirectory(${DREAMCOMP_DIR} dreamcomp)
set(RL_ACH_RETROACHIEVEMENTS OFF CACHE BOOL "" FORCE)
add_subdirectory(lib/recomp_achievements)
add_subdirectory(game)
