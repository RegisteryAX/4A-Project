#pragma once
#include "game/simulation.h"
#include <filesystem>
#include <fstream>
namespace lab {
class Recorder {
public:
    explicit Recorder(const std::filesystem::path& directory);
    void record(const Simulation& state, const StepResult& result, double elapsedSeconds);
    void flush();
private:
    std::ofstream observations_;
    std::ofstream truth_;
};
}
