# 4A Controlled Aim Lab

Polytech Dijon cybersecurity research prototype: a controlled FPS environment,
followed by a visual aiming model and behavioral anti-cheat research.
Experiments stay inside this environment. No integration with real games or
production anti-cheat systems is included.

## Build on Windows

Requires a C++17 compiler, CMake 3.20+, and Ninja (or another CMake generator).
The first graphical configure downloads raylib 5.5 from its upstream repository.
No game assets or editor are required.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
.\build\aim_lab.exe
```

Run these commands from the repository root. With Visual Studio, omit `-G Ninja`
and use `cmake --build build --config Debug`, `ctest --test-dir build -C Debug`,
and `.\build\Debug\aim_lab.exe`. Use a separate build directory per compiler.

For offline, window-free core testing (no raylib download):

```powershell
cmake -S . -B build-core -G Ninja -DBUILD_GAME=OFF
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Play

- WASD: movement; mouse: look; left mouse button: shoot (hold for five shots/second).
- Tab: release/capture mouse. Losing focus releases input. Esc: save and quit.
- Blue spheres are stationary, the orange sphere moves. A green crosshair confirms hits.
- Targets remain in place after hits for repeated aiming measurements.

Each launch creates `recordings/session-<epoch-microseconds>/` relative to the
working directory. Recording is automatic, including idle ticks while input is
released. Files flush each simulated second and on normal exit. An abrupt crash
can lose buffered data. Disk write errors stop the application with an error.

`aim_lab --smoke-test` opens the actual renderer for two seconds and then exits.
It checks startup and recording, not manual control feel.

## Recordings

- `session.json`: schema, scenario, tick rate, units, and controller label.
- `observations.csv`: one row per 120 Hz simulation tick, post-update player pose,
  accepted shots, and hit target ID (`-1` means no hit).
- `ground_truth.csv`: target positions for evaluation, stored separately.

Angles are radians. Y is up; yaw zero faces -Z; positive yaw turns right and
positive pitch looks up. `sim_seconds` is tick/120; `elapsed_seconds` is monotonic
wall time since startup. These can diverge after stalls: catch-up is capped at
250 ms per rendered frame. Multiple catch-up ticks may have nearly identical wall
timestamps. Input is sampled per render frame; mouse deltas are applied once on
the next simulation tick, so 120 Hz logging does **not** imply 120 independent
mouse samples per second. Consider this sampling artifact in future ML work.

With Python 3 installed, validate a recorded session:

```powershell
python tools/validate_session.py recordings/session-<id>
```

## Code map

- `game/simulation.*`: plain C++ state, fixed tick, bounded movement, target motion,
  ray/sphere shooting, and cooldown. No raylib dependency.
- `game/input.*`: keyboard/mouse adapter producing simulation inputs.
- `game/renderer.*`: raylib arena and HUD.
- `game/main.cpp`: application lifecycle, clock, and recording integration.
- `telemetry/`: versioned CSV recording.
- `tests/`: simulation and recorder checks.
- `docs/`: decisions and planned increments.

There is no networking, AI controller, detector, jumping, target collision, or
frame capture yet. Spheres are non-solid training targets. All targets are inside
the enclosing walls and there are no internal occluders.

See [the architecture decision](docs/001-prototype-architecture.md) for boundaries
and the next milestones.
