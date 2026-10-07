#include "game/renderer.h"
#include "raylib.h"
namespace lab {
void render(const Simulation& s, bool captured, float hitFlash) {
    const auto d = s.direction();
    Camera3D camera{{s.player.x,s.player.y,s.player.z}, {s.player.x+d.x,s.player.y+d.y,s.player.z+d.z}, {0,1,0}, 70, CAMERA_PERSPECTIVE};
    BeginDrawing();
    ClearBackground({15,22,33,255});
    BeginMode3D(camera);
    DrawPlane({0,0,0}, {24,24}, {38,49,62,255});
    DrawGrid(24,1);
    DrawCube({0,2,-12.25f},24.5f,4,.5f,{61,78,96,255});
    DrawCube({0,2,12.25f},24.5f,4,.5f,{61,78,96,255});
    DrawCube({-12.25f,2,0},.5f,4,24,{48,63,82,255});
    DrawCube({12.25f,2,0},.5f,4,24,{48,63,82,255});
    for (const auto& t : s.targets) {
        const Vector3 p{t.position.x,t.position.y,t.position.z};
        DrawSphere(p,t.radius,t.moving ? ORANGE : SKYBLUE);
        DrawSphereWires(p,t.radius,8,12,{235,245,255,180});
    }
    EndMode3D();
    DrawRectangle(18,18,470,114,{12,18,28,225});
    DrawText("4A / CONTROLLED AIM LAB",32,30,23,RAYWHITE);
    DrawText(TextFormat("SHOTS %u    HITS %u    TICK %llu",s.shots,s.hits,static_cast<unsigned long long>(s.tick)),32,66,19,SKYBLUE);
    DrawText("WASD move | Mouse aim | Left click shoot",32,96,17,LIGHTGRAY);
    DrawText("Tab: release/capture mouse   Esc: quit   Recording ON",22,GetScreenHeight()-32,18,LIGHTGRAY);
    const int x=GetScreenWidth()/2, y=GetScreenHeight()/2;
    const Color color=hitFlash>0 ? GREEN : RAYWHITE;
    DrawLine(x-9,y,x-3,y,color); DrawLine(x+3,y,x+9,y,color);
    DrawLine(x,y-9,x,y-3,color); DrawLine(x,y+3,x,y+9,color);
    if (!captured) DrawText("INPUT RELEASED - press Tab to resume",GetScreenWidth()/2-225,GetScreenHeight()/2+40,22,YELLOW);
    DrawFPS(GetScreenWidth()-95,20);
    EndDrawing();
}
}
