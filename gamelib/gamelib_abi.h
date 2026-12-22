// The interface between the program and the game library: Project Justice's translated code, built on the
// player's own machine from their own disc (src/builder.cpp). The program ships without any game code.
//
// The library has no other link to the program. Every runtime function it calls goes through GamelibImports,
// and its function tables come back in GamelibExports, which works the same for a Linux .so and a Windows
// .dll (which cannot link back to the exe). Both sides are C++ built for the Itanium ABI (clang or zig).
#pragma once

#include <cstddef>
#include <cstdint>

#include "dream/runtime/fenv.h"
#include "dream/runtime/memory.h"
#include "dream/runtime/sh4/abi.h"
#include "dream/runtime/sh4/ctx.h"

namespace pj {

// Raise when a table, or the meaning of an entry, changes.
inline constexpr std::uint32_t kGamelibAbi = 1;

struct GamelibImports {
    std::uint32_t abi, size;
    std::uint32_t ctx_size, memory_size, entry_size, entry_resume;  // layout check, see gamelib_layout()
    void (*resume_next)(dream::sh4::Ctx&, dream::Memory&, std::uint32_t pc, std::uint32_t entry);
    void (*deliver_irq)(dream::sh4::Ctx&, dream::Memory&);
    void (*nonlocal_return)(dream::sh4::Ctx&, dream::Memory&, std::uint32_t pc);
    void (*call_indirect)(dream::sh4::Ctx&, dream::Memory&, std::uint32_t target);
    void (*unimplemented)(dream::sh4::Ctx&, std::uint32_t raw, std::uint32_t pc);
    void (*trapa)(dream::sh4::Ctx&, dream::Memory&, std::uint32_t imm);
    bool (*rte)(dream::sh4::Ctx&, dream::Memory&);
    void (*tail_transfer)(dream::sh4::Ctx&, dream::Memory&, std::uint32_t pc);
    void (*fenv_apply)(dream::fenv::Mode);
    const void* fsca_table;
    // The port's hooks ([hooks] in projectjustice.toml).
    bool (*hook_perspective)(dream::sh4::Ctx&, dream::Memory&);
};

struct GamelibTable {
    const dream::sh4::FunctionEntry* entries;
    std::size_t count;
};

struct GamelibExports {
    std::uint32_t abi, size;
    const GamelibTable* tables;
    std::size_t table_count;
};

inline void gamelib_layout(GamelibImports& i) {
    i.abi = kGamelibAbi;
    i.size = sizeof(GamelibImports);
    i.ctx_size = sizeof(dream::sh4::Ctx);
    i.memory_size = sizeof(dream::Memory);
    i.entry_size = sizeof(dream::sh4::FunctionEntry);
    i.entry_resume = offsetof(dream::sh4::FunctionEntry, resume);
}

// Exported by the library as "pj_gamelib_init". 1 on success, 0 when the two sides do not match.
using GamelibInit = int (*)(const GamelibImports*, GamelibExports*);
inline constexpr const char* kGamelibInitName = "pj_gamelib_init";

}  // namespace pj
