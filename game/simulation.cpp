#include "game/simulation.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace lab {
Simulation::Simulation() : targets{
    {0, {-4, eyeHeight, -5}, .65f, false, -4},
    {1, {0, eyeHeight, -7}, .65f, false, 0},
    {2, {4, eyeHeight, -5}, .65f, true, 4}} {}
Vec3 Simulation::direction() const {
    return {std::sin(yaw)*std::cos(pitch), std::sin(pitch), -std::cos(yaw)*std::cos(pitch)};
}
StepResult Simulation::step(const Input& input) {
    constexpr float pi = 3.14159265358979323846f;
    yaw = std::remainder(yaw + input.yawDelta, 2*pi);
    pitch = std::clamp(pitch + input.pitchDelta, -1.5f, 1.5f);
    const float length = std::max(1.0f, std::hypot(input.forward, input.right));
    const float distance = 4.0f * static_cast<float>(tickSeconds) / length;
    player.x += (std::sin(yaw)*input.forward + std::cos(yaw)*input.right)*distance;
    player.z += (-std::cos(yaw)*input.forward + std::sin(yaw)*input.right)*distance;
    player.x = std::clamp(player.x, -arenaHalfSize+.3f, arenaHalfSize-.3f);
    player.z = std::clamp(player.z, -arenaHalfSize+.3f, arenaHalfSize-.3f);
    ++tick;
    for (auto& target : targets) {
        if (target.moving) target.position.x = target.baseX + 2.0f*static_cast<float>(std::sin(tick*tickSeconds));
    }
    StepResult result;
    if (!input.fire || tick < nextShotTick_) return result;
    nextShotTick_ = tick + 24; // Five shots/second, enforced by the simulation.
    result.shot = true;
    ++shots;
    const auto d = direction();
    float nearest = std::numeric_limits<float>::max();
    for (const auto& target : targets) {
        const Vec3 v{player.x-target.position.x, player.y-target.position.y, player.z-target.position.z};
        const float b = v.x*d.x + v.y*d.y + v.z*d.z;
        const float c = v.x*v.x + v.y*v.y + v.z*v.z - target.radius*target.radius;
        const float discriminant = b*b-c;
        if (discriminant < 0) continue;
        float distanceToHit = -b-std::sqrt(discriminant);
        if (distanceToHit < 0) distanceToHit = -b+std::sqrt(discriminant);
        if (distanceToHit >= 0 && distanceToHit < nearest) {
            nearest = distanceToHit;
            result.hitTarget = target.id;
        }
    }
    if (result.hitTarget >= 0) ++hits;
    return result;
}
}
