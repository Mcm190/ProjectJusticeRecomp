// All characters selectable while the setting is on: docs/GAME-INTERNALS.md "Unlocks".
//
// The game keeps two copies of its unlock bits: the ones it saves, and a working copy made from them that the
// select screens ask. Only the working copy is touched. The game never copies it back, and story clears add to
// the saved bits, so the memory card only ever holds what the player earned.
#include "unlock.h"

#include "dream/runtime/memory.h"
#include "dream/runtime/system.h"
#include "dreamcomp/settings.h"
#include "rl_achievements.h"

namespace {
constexpr std::uint32_t kWorking = 0x0C2FBF02, kSaved = 0x0C301014;  // u16
constexpr std::uint16_t kCharacters = 0x1FFE;  // bits 1-12; bit 0 is the seventh story, not a character
bool g_on = false, g_forced = false;
}  // namespace

void pj::unlock_settings(dreamcomp::Settings& settings) {
    const bool on = settings.get_bool("unlock_characters", false);
    if (on && !g_on) rl_ach_casual("unlock_characters");
    g_on = on;
}

void pj::unlock_vblank(dream::System& sys) {
    dream::Memory& m = sys.memory;
    if (g_on) {
        // Every vblank: the game copies the saved bits again after loading, saving a setting or a story clear.
        const std::uint16_t bits = m.read16(kWorking);
        if ((bits & kCharacters) != kCharacters) m.write16(kWorking, static_cast<std::uint16_t>(bits | kCharacters));
    } else if (g_forced) {
        m.write16(kWorking, m.read16(kSaved));  // the game's own copy (0x0C02083E)
    }
    g_forced = g_on;
}

std::uint32_t pj::unlock_earned(std::uint32_t address) {
    return g_forced && (address & ~1u) == kWorking ? address - kWorking + kSaved : address;
}
