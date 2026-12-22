// The game library's side of gamelib_abi.h: the runtime functions the translated code calls, forwarded to the
// program, and the function tables the generated units register, handed to it.
#include "gamelib_abi.h"

#include "dream/runtime/sh4/ops.h"

namespace {
pj::GamelibImports g_in{};
// Filled by the generated units' static initialisers, before pj_gamelib_init is called.
constinit pj::GamelibTable g_tables[64]{};
constinit std::size_t g_table_count = 0;
}  // namespace

namespace dream::sh4 {
void register_functions(const FunctionEntry* entries, std::size_t count) noexcept {
    if (g_table_count < sizeof g_tables / sizeof g_tables[0])
        g_tables[g_table_count] = {entries, count};
    ++g_table_count;  // past the end: pj_gamelib_init refuses
}
void resume_next(Ctx& c, Memory& m, std::uint32_t pc, std::uint32_t entry) { g_in.resume_next(c, m, pc, entry); }
void deliver_irq(Ctx& c, Memory& m) { g_in.deliver_irq(c, m); }
void nonlocal_return(Ctx& c, Memory& m, std::uint32_t pc) {
    g_in.nonlocal_return(c, m, pc);
    __builtin_unreachable();
}
void call_indirect(Ctx& c, Memory& m, std::uint32_t target) { g_in.call_indirect(c, m, target); }
void unimplemented(Ctx& c, std::uint32_t raw, std::uint32_t pc) {
    g_in.unimplemented(c, raw, pc);
    __builtin_unreachable();
}
void trapa(Ctx& c, Memory& m, std::uint32_t imm) { g_in.trapa(c, m, imm); }
bool rte(Ctx& c, Memory& m) { return g_in.rte(c, m); }
void tail_transfer(Ctx& c, Memory& m, std::uint32_t pc) { g_in.tail_transfer(c, m, pc); }
}  // namespace dream::sh4

namespace dream::fenv {
void apply(Mode mode) noexcept { g_in.fenv_apply(mode); }
}  // namespace dream::fenv

namespace dream::sh4::detail {
const SinCos* fsca_table() noexcept { return static_cast<const SinCos*>(g_in.fsca_table); }
}  // namespace dream::sh4::detail

namespace dream::gen {
bool dream_hook_entry_pj_perspective(sh4::Ctx& c, Memory& m) { return g_in.hook_perspective(c, m); }
}  // namespace dream::gen

extern "C"
#ifdef _WIN32
    __declspec(dllexport)
#else
    __attribute__((visibility("default")))
#endif
    int pj_gamelib_init(const pj::GamelibImports* in, pj::GamelibExports* out) {
    pj::GamelibImports mine{};
    pj::gamelib_layout(mine);
    if (!in || !out || in->abi != mine.abi || in->size != mine.size || in->ctx_size != mine.ctx_size ||
        in->memory_size != mine.memory_size || in->entry_size != mine.entry_size ||
        in->entry_resume != mine.entry_resume || out->abi != mine.abi || out->size != sizeof *out ||
        g_table_count == 0 || g_table_count > sizeof g_tables / sizeof g_tables[0])
        return 0;
    g_in = *in;
    out->tables = g_tables;
    out->table_count = g_table_count;
    return 1;
}
