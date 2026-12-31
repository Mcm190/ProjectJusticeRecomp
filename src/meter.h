#pragma once
namespace dream { class System; }
namespace dreamcomp { class Settings; }
namespace pj {
// The "Unlimited special meter" switch (setting unlimited_meter), docs/GAME-INTERNALS.md "Special meter".
void meter_settings(dreamcomp::Settings& settings);  // at start and after Apply, on the guest thread
void meter_vblank(dream::System& sys);
}
