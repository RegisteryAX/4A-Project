#include "game/input.h"
#include "game/renderer.h"
#include "telemetry/recorder.h"
#include "raylib.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    try {
        const auto id=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        const auto directory=std::filesystem::path("recordings") / ("session-"+std::to_string(id));
        lab::Recorder recorder(directory);
        lab::Simulation simulation;
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
        InitWindow(1280,720,"4A Controlled Aim Lab");
        if (!IsWindowReady()) throw std::runtime_error("Unable to initialize graphics");
        SetTargetFPS(144);
        const bool smoke=argc>1 && std::string(argv[1])=="--smoke-test";
        bool captured=!smoke;
        if(captured) DisableCursor();
        double accumulator=0;
        const double start=GetTime();
        float hitFlash=0;
        lab::Input pending;
        while (!WindowShouldClose()) {
            if (IsKeyPressed(KEY_TAB)) { captured=!captured; if(captured) DisableCursor(); else EnableCursor(); }
            if (!IsWindowFocused()) { captured=false; EnableCursor(); }
            const auto input=lab::readInput(captured);
            pending.forward=input.forward; pending.right=input.right;
            pending.yawDelta+=input.yawDelta; pending.pitchDelta+=input.pitchDelta;
            pending.fire = captured && (pending.fire || input.fire);
            if (!captured) pending={};
            // Cap catch-up work after stalls. Both wall and simulation time are logged.
            const double frameTime=GetFrameTime();
            accumulator+=std::min(frameTime,.25);
            hitFlash=std::max(0.0f,hitFlash-static_cast<float>(frameTime));
            while(accumulator>=lab::tickSeconds) {
                const auto result=simulation.step(pending);
                recorder.record(simulation,result,GetTime()-start);
                if(result.hitTarget>=0) hitFlash=.15f;
                pending.yawDelta=0; pending.pitchDelta=0; pending.fire=input.fire;
                accumulator-=lab::tickSeconds;
            }
            lab::render(simulation,captured,hitFlash);
            if(smoke && GetTime()-start>=2) {
                const Image preview=LoadImageFromScreen();
                const bool saved=ExportImage(preview,(directory / "preview.png").string().c_str());
                UnloadImage(preview);
                if(!saved) throw std::runtime_error("Unable to save smoke-test screenshot");
                break;
            }
        }
        recorder.flush();
        EnableCursor();
        CloseWindow();
        std::cout << "Session saved to " << directory.string() << '\n';
        return 0;
    } catch(const std::exception& error) {
        if(IsWindowReady()) { EnableCursor(); CloseWindow(); }
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
