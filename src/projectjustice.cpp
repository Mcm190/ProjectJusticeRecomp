// Project Justice: what this port tells dreamcomp, and the steps before the game starts.
//
//   --data DIR             everything the game writes goes in DIR instead of the per-user folders
//   --prepare --rom=FILE   check the disc and build the game code without a window, then exit
//                          (RecompLauncher's Easy Setup; prints "progress <0-1> <text>")
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "dream/render/vk/window.h"
#include "dream/runtime/gdrom/disc.h"
#include "dream/runtime/sha1.h"
#include "dream/translator/config/game_config.h"
#include "dreamcomp/port.h"
#include "dreamcomp/settings.h"
#include "devtools.h"
#include "achievements.h"
#include "meter.h"
#include "unlock.h"
#include "widescreen.h"
#ifdef PJ_GAME_LIBRARY
#include "builder.h"
#include "gamelib_host.h"
#endif

namespace fs = std::filesystem;

namespace {

constexpr const char* kId = "projectjustice";

std::string take_value(std::vector<std::string>& args, const std::string& flag) {
    for (std::size_t i = 1; i < args.size(); ++i) {
        if (args[i].rfind(flag + "=", 0) == 0) {
            const std::string v = args[i].substr(flag.size() + 1);
            args.erase(args.begin() + static_cast<std::ptrdiff_t>(i));
            return v;
        }
        if (args[i] == flag && i + 1 < args.size()) {
            const std::string v = args[i + 1];
            args.erase(args.begin() + static_cast<std::ptrdiff_t>(i),
                       args.begin() + static_cast<std::ptrdiff_t>(i + 2));
            return v;
        }
    }
    return {};
}

bool take_flag(std::vector<std::string>& args, const std::string& flag) {
    for (std::size_t i = 1; i < args.size(); ++i)
        if (args[i] == flag) {
            args.erase(args.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    return false;
}

bool has(const std::vector<std::string>& args, const std::string& flag) {
    for (const auto& a : args)
        if (a == flag) return true;
    return false;
}

fs::path g_exe_dir;

#ifdef PJ_GAME_LIBRARY
std::unique_ptr<pj::BuildProgress> g_run;

pj::Builder builder() {
    const fs::path settings = dreamcomp::settings().file();
    return {g_exe_dir, settings.empty() ? dreamcomp::default_config_dir(kId) : settings.parent_path()};
}

bool prepare_needed(const std::string&) { return !builder().up_to_date(); }

void prepare_start(const std::string& disc) {
    g_run = std::make_unique<pj::BuildProgress>();
    std::thread([disc, b = builder(), p = g_run.get()] { b.build(fs::u8path(disc), *p); }).detach();
}

dreamcomp::PrepareStatus prepare_status() {
    dreamcomp::PrepareStatus s;
    if (!g_run) return s;
    s.fraction = g_run->fraction;
    s.text = g_run->text();
    s.finished = g_run->finished;
    if (s.finished) s.error = g_run->error;
    return s;
}

void load_game_code(std::vector<std::string>&) {
    std::string error;
    const auto lib = builder().library();
    if (pj::gamelib::load(lib, error)) return;
    std::fprintf(stderr, "The game code (%s) cannot be loaded: %s\n", lib.string().c_str(), error.c_str());
    std::exit(5);
}

[[noreturn]] void wrong_input(const std::string& why) {
    std::printf("wrong-input game %s\n", why.c_str());
    std::fflush(stdout);
    std::exit(2);
}

// RecompLauncher's setup step.
[[noreturn]] void prepare_and_exit(const std::string& disc) {
    const auto say = [](float f, const std::string& t) {
        std::printf("progress %.3f %s\n", static_cast<double>(f), t.c_str());
        std::fflush(stdout);
    };
    if (disc.empty()) wrong_input("No disc image was given.");
    say(0.0f, "Checking your disc");
    dream::translator::GameConfig cfg;
    std::string err, name;
    if (!dream::translator::load_game_config(g_exe_dir / (std::string(kId) + ".toml"), cfg, err)) {
        std::printf("%s\n", err.c_str());
        std::exit(1);
    }
    std::vector<std::uint8_t> boot;
    const auto image = dream::gdrom::open_disc(fs::u8path(disc), err);
    if (!image)
        wrong_input("That disc image can't be read. Use a .cue (with its .bin files), .gdi, .chd or .cdi.");
    if (!dream::gdrom::read_root_file(*image, "", boot, &name) ||
        !cfg.accepts_boot_sha1(dream::sha1_hex(boot.data(), boot.size())))
        wrong_input("That's a different game or release. This needs Project Justice (USA), T-1219N.");
    auto& settings = dreamcomp::settings();
    settings.set("disc", disc);
    settings.save();
    if (prepare_needed(disc)) {
        prepare_start(disc);
        for (float last = -1.0f;;) {
            const auto s = prepare_status();
            if (s.finished) {
                if (s.error.empty()) break;
                std::printf("%s\n", s.error.c_str());
                std::fflush(stdout);
                std::exit(1);
            }
            if (s.fraction - last >= 0.005f) say(last = s.fraction, s.text);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    say(1.0f, "Ready");
    std::exit(0);
}
#endif

void early_args(std::vector<std::string>& args, const fs::path& exe_dir) {
    g_exe_dir = exe_dir;
    const std::string data = take_value(args, "--data");
    if (!data.empty()) {
        const fs::path dir = fs::u8path(data);
        std::error_code ec;
        fs::create_directories(dir, ec);
        // Controls (and the graphics cache beside them). Versions before 1.2.0 kept them in the per-user
        // folder even with --data: take those along once.
        const fs::path controls = dir / "bindings.txt";
        const fs::path before = fs::u8path(dream::render::vk::default_bindings_path());
        if (!before.empty() && !fs::exists(controls, ec)) fs::copy_file(before, controls, ec);
        const auto utf8 = controls.u8string();
        dream::render::vk::set_bindings_path(std::string(utf8.begin(), utf8.end()));
        if (!has(args, "--settings")) {
            args.push_back("--settings");
            args.push_back((dir / "settings.ini").string());
        }
        if (!has(args, "--vmu")) {
            args.push_back("--vmu");
            args.push_back((dir / "vmu_a1.bin").string());
        }
    }
    const bool prepare = take_flag(args, "--prepare");
    const std::string rom = take_value(args, "--rom");
    if (!prepare) {
        if (!rom.empty()) {
            args.push_back("--disc");
            args.push_back(rom);
        }
        return;
    }
#ifdef PJ_GAME_LIBRARY
    dreamcomp::settings().load(data.empty() ? dreamcomp::default_config_dir(kId) / "settings.ini"
                                            : fs::u8path(data) / "settings.ini");
    prepare_and_exit(rom);
#else
    std::printf("This development build has the game code linked in: nothing to prepare.\n");
    std::exit(0);
#endif
}

const dreamcomp::PortInfo kInfo = [] {
    dreamcomp::PortInfo p;
    p.id = kId;
    p.title = "Project Justice";
    p.early_args = early_args;
    p.players = 4;
    p.widescreen = pj::set_aspect;
    p.on_start = [](dream::System& sys, dreamcomp::Settings& settings) {
        pj::achievements_start(sys, settings);
        pj::unlock_settings(settings);
        pj::meter_settings(settings);
    };
    p.on_settings_changed = [](dreamcomp::Settings& settings) {
        pj::unlock_settings(settings);
        pj::meter_settings(settings);
    };
    p.mod_switches = {{"unlock_characters", "All characters",
                       "Makes every hidden character selectable: Hyo, Kurow, Vatsu, Roy, Tiffany, Burning Batsu, "
                       "Demon Hyo, Wild Daigo, Powered Akira, and the second versions of Hinata, Shoma and Boman "
                       "(hold Start while choosing them).<br/><br/>Your memory card is not changed: switch this off "
                       "and only the characters you have earned are left. Story clears still count while it is on."
                       "<br/><br/>Works from the next character select screen."},
                      {"unlimited_meter", "Unlimited special meter",
                       "Your special meter stays at its maximum of 5 while you fight, so you never run out of power for "
                       "specials and team-ups.<br/><br/>Works for every human player, in all modes. The computer's "
                       "meter is left alone.<br/><br/>Works right away, also in the middle of a match."}};
    p.on_vblank = [](dream::System& sys, dreamcomp::Settings&) {
#ifndef PJ_GAME_LIBRARY
        pj::dev_vblank(sys);
#endif
        pj::unlock_vblank(sys);
        pj::meter_vblank(sys);
        pj::achievements_vblank(sys);
    };
    p.hud.enabled = true;
    // The game's 2D drawing is all hardware sprites and packed-colour polygons; its 3D library only
    // sends float or intensity colours (docs/GAME-INTERNALS.md "2D pieces").
    p.hud.is_2d = [](std::uint32_t pcw) { return pcw >> 29 == 5 || (pcw >> 29 == 4 && (pcw >> 4 & 3) == 0); };
    p.hud.default_layout = "center";
    p.pillarbox_2d = true;  // versus, menus and other all-2D screens keep their 4:3 proportions
#ifdef PJ_GAME_LIBRARY
    p.prepare_needed = prepare_needed;
    p.prepare_start = prepare_start;
    p.prepare_status = prepare_status;
    p.prepare_launch = load_game_code;
#endif
    return p;
}();
dreamcomp::RegisterPort g_register(kInfo);

}  // namespace
