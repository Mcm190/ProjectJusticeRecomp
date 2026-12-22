#pragma once
namespace dream { class System; }
namespace dreamcomp { class Settings; }
namespace pj {
void achievements_start(dream::System& sys, dreamcomp::Settings& settings);
void achievements_vblank(dream::System& sys);
}  // namespace pj
