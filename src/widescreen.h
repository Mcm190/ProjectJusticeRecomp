#pragma once
namespace dream { class System; }
namespace pj {
// dreamcomp's widescreen callback, every vblank: the picture's shape (4/3: original).
void set_aspect(dream::System& sys, float aspect);
}
