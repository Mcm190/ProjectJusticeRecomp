// Recomp Achievements (lib/recomp_achievements): RecompLauncher sends the list (tools/achievements.json) and the
// rules are checked against the game's memory once per frame. Outside the launcher this does nothing.
#include "achievements.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>

#include "dream/runtime/memory.h"
#include "dream/runtime/system.h"
#include "dreamcomp/settings.h"
#include "rl_achievements.h"
#include "unlock.h"

namespace {
constexpr std::uint32_t kRam = 0x0C000000u, kRamSize = 16u << 20;
unsigned long g_vblank = 0;

// The rules' addresses are offsets into the console's 16 MB of memory, as RetroAchievements counts them.
std::uint32_t read_ram(std::uint32_t address, std::uint8_t* out, std::uint32_t n, void* ud) {
    if (address >= kRamSize) return 0;
    if (n > kRamSize - address) n = kRamSize - address;
    dream::Memory& m = static_cast<dream::System*>(ud)->memory;
    for (std::uint32_t i = 0; i < n; ++i) out[i] = m.read8(pj::unlock_earned(kRam + address + i));
    return n;
}
}  // namespace

void pj::achievements_start(dream::System& sys, dreamcomp::Settings& settings) {
    rl_ach_set_info("projectjustice", PJ_VERSION);
    rl_ach_init("dc", read_ram, &sys);
    std::atexit(rl_ach_shutdown);
    if (!settings.get("mods").empty()) rl_ach_casual("mods");
#ifndef PJ_GAME_LIBRARY
    // Development: PJ_ACH_TEST=tools/achievements.json checks the list without the launcher.
    if (const char* e = std::getenv("PJ_ACH_TEST")) {
        std::ifstream f(e, std::ios::binary);
        const std::string json((std::istreambuf_iterator<char>(f)), {});
        std::printf("achievements: %d rules loaded\n", rl_ach_load_list(json.c_str()));
        rl_ach_on_unlock([](std::uint32_t id, void*) { std::printf("achievements: unlocked %u at vblank %lu\n", id, g_vblank); },
                         nullptr);
    }
#endif
}

void pj::achievements_vblank(dream::System&) {
    ++g_vblank;
    rl_ach_frame();
}
