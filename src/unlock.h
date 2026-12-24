#pragma once
#include <cstdint>
namespace dream { class System; }
namespace dreamcomp { class Settings; }
namespace pj {
// The "All characters" switch (setting unlock_characters), docs/GAME-INTERNALS.md "Unlocks".
void unlock_settings(dreamcomp::Settings& settings);  // at start and after Apply, on the guest thread
void unlock_vblank(dream::System& sys);
// Where achievements read `address` (0x0C......): the saved unlocks in place of the forced ones.
std::uint32_t unlock_earned(std::uint32_t address);
}
