// Builds the game library on the player's machine from their own disc: the program ships without game code.
#pragma once
#include <atomic>
#include <filesystem>
#include <mutex>
#include <string>

namespace pj {

struct BuildProgress {
    std::atomic<float> fraction{0.0f};
    std::atomic<bool> finished{false};
    void say(const std::string& t) { std::lock_guard<std::mutex> l(m_); text_ = t; }
    std::string text() { std::lock_guard<std::mutex> l(m_); return text_; }
    std::string error;  // read once `finished`; empty: it worked

private:
    std::mutex m_;
    std::string text_;
};

class Builder {
public:
    // `program_dir` holds builder/ and projectjustice.toml; `data_dir` gets gamecode/ and setup.log.
    Builder(std::filesystem::path program_dir, std::filesystem::path data_dir);
    std::filesystem::path library() const;
    bool up_to_date() const;
    // Runs to the end on the calling thread; the outcome is in `p`.
    void build(const std::filesystem::path& disc, BuildProgress& p) const;

private:
    std::string stamp() const;
    std::string build_steps(const std::filesystem::path& disc, BuildProgress& p) const;
    std::filesystem::path builder_, config_, work_, log_;
};

}  // namespace pj
