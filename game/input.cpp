#include "game/input.h"
#include "raylib.h"
namespace lab {
Input readInput(bool captured) {
    if (!captured) return {};
    const auto delta = GetMouseDelta();
    return {static_cast<float>(IsKeyDown(KEY_W) - IsKeyDown(KEY_S)),
            static_cast<float>(IsKeyDown(KEY_D) - IsKeyDown(KEY_A)),
            delta.x*.002f, -delta.y*.002f, IsMouseButtonDown(MOUSE_BUTTON_LEFT)};
}
}
