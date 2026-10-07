# Decision 001: a small C++ simulation with raylib presentation

Status: implemented first increment, 2026-10-07.

## Context and choice

The project studies visual assisted aiming and behavioral detection. The game
must be understandable and small, while allowing a later localhost server.
Use C++17/CMake, with [raylib](https://www.raylib.com/) 5.5 for presentation and
input. Keep the simulation and recording library independent of raylib. Fetch
the fixed release rather than tracking a moving development branch.

The simulation consumes input values and produces shot results. It owns movement
limits, target motion, and firing cooldowns. Rendering reads simulation state.
This is an in-process boundary, not a network protocol or security boundary yet.

Use a 120 Hz fixed simulation tick as an initial experimental setting, not a
claim about real game server rates. The small arena has three spherical targets,
one following an analytic sine path. Initial state is fixed, so no random seed
is needed for this scenario. Future randomized scenarios must record their seed.

## Measurement limitations

Client frame rate affects input sampling. Telemetry records post-tick state,
not raw hardware events. Wall timestamps represent local recording time, not
network arrival time. Releasing input does not pause the simulation. Controller
label is currently human because the only implemented adapter is keyboard/mouse;
future controllers must set an explicit session label.

Observations are candidates for later server-side measurement, not evidence of
an implemented server. A future server must produce its own validated pose and
hit events and record input arrival times. Client clocks must not be trusted.
Target ground truth is evaluation data; keep it out of a future visual model's
input. A detector may eventually use server-known world context, but feature
availability must be documented explicitly.

## Follow-on increments

1. Manually validate controls and review a human recording. Add scenario config
   and synchronized rendered-frame export for visual experiments.
2. Move simulation into a localhost server, define sequenced input messages and
   state snapshots, and test controlled latency/jitter/loss. No real-game testing.
3. Add a separate visual controller using frames and controlled input only.
4. Add behavioral feature extraction and detection baselines. Split datasets by
   session/player to avoid leaking neighboring samples between train and test.

Do not introduce empty AI frameworks before those interfaces are needed. Future
`vision/`, `detection/`, and `experiments/` modules can be added incrementally.
