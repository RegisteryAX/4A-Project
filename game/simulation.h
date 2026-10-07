#pragma once
#include <cstdint>
#include <vector>

namespace lab {
constexpr double tickSeconds = 1.0 / 120.0;
constexpr float arenaHalfSize = 12.0f;
constexpr float eyeHeight = 1.7f;
struct Vec3 { float x{}, y{}, z{}; };
struct Input {
    float forward{}, right{};
    float yawDelta{}, pitchDelta{}; // Radians; consumed once per simulation tick.
    bool fire{};
};
struct Target { int id; Vec3 position; float radius; bool moving; float baseX; };
struct StepResult { bool shot{}; int hitTarget{-1}; };
class Simulation {
public:
    Simulation();
    StepResult step(const Input& input);
    Vec3 direction() const;
    Vec3 player{0, eyeHeight, 8};
    float yaw{}, pitch{}; // yaw=0 looks toward -Z, positive yaw turns right.
    std::uint64_t tick{};
    unsigned shots{}, hits{};
    std::vector<Target> targets;
private:
    std::uint64_t nextShotTick_{};
};
}
