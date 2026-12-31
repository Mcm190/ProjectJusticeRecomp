// Special meter always full for human players while the setting is on: docs/GAME-INTERNALS.md "Special meter".
#include "meter.h"

#include "dream/runtime/memory.h"
#include "dream/runtime/system.h"
#include "dreamcomp/settings.h"
#include "rl_achievements.h"

namespace {
constexpr std::uint32_t kPlayerGame = 0x0C2FC087;  // 0 in the attract demo
constexpr std::uint32_t kFighting = 0x0C2FC092;    // 1 while the fighters can move
constexpr std::uint32_t kComputer[2] = {0x0C303A80, 0x0C303B00};  // 1 while the computer plays that side
constexpr std::uint32_t kStock[2] = {0x0C301F9D, 0x0C30249D};
constexpr std::uint8_t kFull = 5;
bool g_on = false;
}  // namespace

void pj::meter_settings(dreamcomp::Settings& settings) {
    const bool on = settings.get_bool("unlimited_meter", false);
    if (on && !g_on) rl_ach_casual("unlimited_meter");
    g_on = on;
}

void pj::meter_vblank(dream::System& sys) {
    if (!g_on) return;
    dream::Memory& m = sys.memory;
    // The computer flags are only set by the time the fighters can move, not during the introductions.
    if (m.read8(kPlayerGame) != 1 || m.read8(kFighting) != 1) return;
    for (int side = 0; side < 2; ++side)
        if (m.read8(kComputer[side]) == 0 && m.read8(kStock[side]) < kFull) m.write8(kStock[side], kFull);
}
