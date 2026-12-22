// Development build only (PJ_LINK_GAME): environment variables for finding things in the game's memory.
//   PJ_RAM=DIR,FIRST,STEP[,LO,HI]   write RAM [LO,HI) as DIR/<vblank>.ram every STEP vblanks from FIRST
//   PJ_POKE=V:ADDR:SIZE:VALUE,...   at vblank V (V+ : from V on) store VALUE (hex) of SIZE bytes at ADDR (hex)
#include "devtools.h"

#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

#include "dream/runtime/memory.h"
#include "dream/runtime/system.h"

namespace {
struct Poke { unsigned long at; bool stay; unsigned addr, size, value; };
struct State {
    std::string dir;
    unsigned long first = 0, step = 0;
    unsigned lo = 0x0C170000, hi = 0x0C3C0000;
    std::vector<Poke> pokes;
    State() {
        if (const char* e = std::getenv("PJ_RAM")) {
            std::stringstream ss(e);
            std::string p;
            for (int i = 0; std::getline(ss, p, ','); ++i) {
                if (i == 0) dir = p;
                if (i == 1) first = std::strtoul(p.c_str(), nullptr, 10);
                if (i == 2) step = std::strtoul(p.c_str(), nullptr, 10);
                if (i == 3) lo = static_cast<unsigned>(std::strtoul(p.c_str(), nullptr, 16));
                if (i == 4) hi = static_cast<unsigned>(std::strtoul(p.c_str(), nullptr, 16));
            }
        }
        if (const char* e = std::getenv("PJ_POKE")) {
            std::stringstream ss(e);
            for (std::string p; std::getline(ss, p, ',');) {
                Poke k{};
                char* end = nullptr;
                k.at = std::strtoul(p.c_str(), &end, 10);
                if (*end == '+') k.stay = true, ++end;
                if (std::sscanf(end, ":%x:%u:%x", &k.addr, &k.size, &k.value) == 3) pokes.push_back(k);
            }
        }
    }
};
}  // namespace

void pj::dev_vblank(dream::System& sys) {
    static State st;
    static unsigned long v = 0;
    ++v;
    dream::Memory& m = sys.memory;
    for (const Poke& k : st.pokes)
        if (v == k.at || (k.stay && v > k.at)) {
            if (k.size == 1) m.write8(k.addr, static_cast<std::uint8_t>(k.value));
            if (k.size == 2) m.write16(k.addr, static_cast<std::uint16_t>(k.value));
            if (k.size == 4) m.write32(k.addr, k.value);
        }
    if (!st.step || v < st.first || (v - st.first) % st.step) return;
    std::vector<unsigned> buf;
    for (unsigned a = st.lo; a < st.hi; a += 4) buf.push_back(m.read32(a));
    char name[32];
    std::snprintf(name, sizeof name, "/%06lu.ram", v);
    if (FILE* f = std::fopen((st.dir + name).c_str(), "wb")) {
        std::fwrite(buf.data(), 4, buf.size(), f);
        std::fclose(f);
    }
}
