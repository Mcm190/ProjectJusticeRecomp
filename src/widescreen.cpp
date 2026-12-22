// Widescreen: docs/GAME-INTERNALS.md "Projection".
#include "widescreen.h"

#include <cstdio>
#include <cstdlib>

#include "dreamcomp/hook.h"
#include "dream/runtime/system.h"

namespace {
constexpr float kOriginal = 4.0f / 3.0f;
float g_aspect = kOriginal;
unsigned long long g_vblank = 0;
const bool g_trace = std::getenv("PJ_TRACE_ASPECT") != nullptr;
}  // namespace

void pj::set_aspect(dream::System&, float aspect) {
    ++g_vblank;
    g_aspect = aspect;
}

DC_HOOK_ENTRY(pj_perspective) {
    if (g_trace)
        std::printf("perspective: vblank %llu pr %08x fov %u aspect %g near %g far %g\n", g_vblank, c.pr, c.r[4],
                    static_cast<double>(c.fr[4]), static_cast<double>(c.fr[5]), static_cast<double>(c.fr[6]));
    if (g_aspect > kOriginal + 0.001f) c.fr[4] *= g_aspect / kOriginal;
    return false;
}
