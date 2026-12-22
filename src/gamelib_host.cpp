#include "gamelib_host.h"

#include <cstring>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include "dream/runtime/sh4/ops.h"
#include "gamelib_abi.h"

namespace dream::gen {
bool dream_hook_entry_pj_perspective(sh4::Ctx& c, Memory& m);  // widescreen.cpp
}

namespace pj::gamelib {

#ifdef _WIN32
const char* const kFileName = "projectjustice_game.dll";
#else
const char* const kFileName = "projectjustice_game.so";
#endif

namespace {

bool g_loaded = false;

#ifdef _WIN32
using Handle = HMODULE;
Handle open(const std::filesystem::path& f, std::string& error) {
    Handle h = LoadLibraryW(f.wstring().c_str());
    if (!h) error = "error " + std::to_string(GetLastError());
    return h;
}
GamelibInit entry(Handle h) {
    return reinterpret_cast<GamelibInit>(reinterpret_cast<void*>(GetProcAddress(h, kGamelibInitName)));
}
void close(Handle h) { FreeLibrary(h); }
#else
using Handle = void*;
Handle open(const std::filesystem::path& f, std::string& error) {
    Handle h = dlopen(f.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!h) {
        const char* why = dlerror();
        error = why ? why : "unknown error";
    }
    return h;
}
GamelibInit entry(Handle h) { return reinterpret_cast<GamelibInit>(dlsym(h, kGamelibInitName)); }
void close(Handle h) { dlclose(h); }
#endif

Handle init(const std::filesystem::path& file, GamelibExports& out, std::string& error) {
    Handle h = open(file, error);
    if (!h) return h;
    namespace sh4 = dream::sh4;
    static GamelibImports in{};
    gamelib_layout(in);
    in.resume_next = &sh4::resume_next;
    in.deliver_irq = &sh4::deliver_irq;
    in.nonlocal_return = &sh4::nonlocal_return;
    in.call_indirect = &sh4::call_indirect;
    in.unimplemented = &sh4::unimplemented;
    in.trapa = &sh4::trapa;
    in.rte = &sh4::rte;
    in.tail_transfer = &sh4::tail_transfer;
    in.fenv_apply = &dream::fenv::apply;
    in.fsca_table = sh4::detail::fsca_table();
    in.hook_perspective = &dream::gen::dream_hook_entry_pj_perspective;
    out = GamelibExports{};
    out.abi = kGamelibAbi;
    out.size = sizeof out;
    const GamelibInit fn = entry(h);
    if (!fn || !fn(&in, &out)) {
        error = "it was built for a different version of the program";
        close(h);
        return {};
    }
    return h;
}

}  // namespace

bool probe(const std::filesystem::path& file, std::string& error) {
    GamelibExports out;
    const Handle h = init(file, out, error);
    if (!h) return false;
    close(h);
    return true;
}

bool load(const std::filesystem::path& file, std::string& error) {
    if (g_loaded) return true;
    GamelibExports out;
    if (!init(file, out, error)) return false;
    // Never unloaded: the runtime keeps pointers into its tables.
    for (std::size_t i = 0; i < out.table_count; ++i)
        dream::sh4::register_functions(out.tables[i].entries, out.tables[i].count);
    g_loaded = true;
    return true;
}

bool loaded() { return g_loaded; }

}  // namespace pj::gamelib
