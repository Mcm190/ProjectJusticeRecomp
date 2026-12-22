// Loads the game library (gamelib/gamelib_abi.h) and registers its translated functions with the runtime.
#pragma once
#include <filesystem>
#include <string>

namespace pj::gamelib {
// Name of the library file on this system.
extern const char* const kFileName;
bool load(const std::filesystem::path& file, std::string& error);
// Loads and unloads it without registering anything: a check after building.
bool probe(const std::filesystem::path& file, std::string& error);
bool loaded();
}  // namespace pj::gamelib
