#include "telemetry/recorder.h"
#include <iomanip>
#include <stdexcept>
namespace lab {
Recorder::Recorder(const std::filesystem::path& directory) {
    // Refuse existing directories to prevent accidental session overwrite.
    if (!std::filesystem::create_directories(directory)) throw std::runtime_error("Session directory already exists: " + directory.string());
    observations_.exceptions(std::ios::failbit | std::ios::badbit);
    truth_.exceptions(std::ios::failbit | std::ios::badbit);
    observations_.open(directory / "observations.csv");
    truth_.open(directory / "ground_truth.csv");
    observations_ << "schema_version,tick,sim_seconds,elapsed_seconds,x,y,z,yaw_rad,pitch_rad,shot,hit_target\n" << std::setprecision(10);
    truth_ << "tick,target_id,x,y,z,radius\n" << std::setprecision(10);
    std::ofstream metadata(directory / "session.json");
    metadata.exceptions(std::ios::failbit | std::ios::badbit);
    metadata << "{\"schema_version\":1,\"scenario\":\"arena_v1\",\"tick_hz\":120,\"controller\":\"human\",\"units\":\"metres_radians_seconds\",\"networked\":false}\n";
}
void Recorder::record(const Simulation& s, const StepResult& r, double elapsed) {
    observations_ << "1," << s.tick << ',' << s.tick*tickSeconds << ',' << elapsed << ','
        << s.player.x << ',' << s.player.y << ',' << s.player.z << ',' << s.yaw << ',' << s.pitch << ',' << r.shot << ',' << r.hitTarget << '\n';
    for (const auto& t : s.targets) truth_ << s.tick << ',' << t.id << ',' << t.position.x << ',' << t.position.y << ',' << t.position.z << ',' << t.radius << '\n';
    if (s.tick % 120 == 0) flush();
}
void Recorder::flush() { observations_.flush(); truth_.flush(); }
}
