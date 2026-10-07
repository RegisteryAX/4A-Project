#include "game/simulation.h"
#include "telemetry/recorder.h"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <chrono>

void check(bool condition, const char* message) { if(!condition) throw std::runtime_error(message); }
int main() {
    try {
        lab::Simulation s;
        const auto hit=s.step({0,0,0,0,true});
        check(hit.shot && hit.hitTarget==1,"Initial ray must hit center target");
        check(!s.step({0,0,0,0,true}).shot,"Cooldown must reject early shot");
        for(int i=0;i<23;++i) s.step({});
        check(s.step({0,0,0,0,true}).shot,"Cooldown must expire");
        lab::Simulation behind;
        check(behind.step({0,0,3.14159265f,0,true}).hitTarget==-1,"Ray must not hit targets behind camera");
        lab::Simulation occlusion;
        occlusion.targets={{7,{0,lab::eyeHeight,-7},.65f,false,0}, {8,{0,lab::eyeHeight,-3},.65f,false,0}};
        check(occlusion.step({0,0,0,0,true}).hitTarget==8,"Nearest target must block farther target");
        lab::Simulation straight, diagonal;
        for(int i=0;i<120;++i) { straight.step({1,0}); diagonal.step({1,1}); }
        check(std::abs(std::hypot(diagonal.player.x,diagonal.player.z-8)-4)<.001,"Diagonal speed must be normalized");
        check(std::abs(straight.player.z-4)<.001,"One second movement must equal four metres");
        for(int i=0;i<1000;++i) straight.step({1,0,0,10});
        check(straight.player.z>=-11.7f && straight.pitch<=1.5f,"Bounds and pitch must clamp");
        lab::Simulation a,b;
        for(int i=0;i<1000;++i) { a.step({}); b.step({}); }
        check(a.targets[2].position.x==b.targets[2].position.x,"Scenario must repeat");
        const auto dir=std::filesystem::temp_directory_path()/("aim-lab-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        { lab::Recorder recorder(dir); recorder.record(a,{},9); recorder.flush(); }
        std::ifstream observations(dir/"observations.csv");
        std::string header,row; std::getline(observations,header); std::getline(observations,row);
        check(header.find("yaw_rad")!=std::string::npos && row.rfind("1,1000,",0)==0,"Telemetry must contain schema and tick");
        bool refused=false;
        try { lab::Recorder duplicate(dir); } catch(const std::runtime_error&) { refused=true; }
        check(refused,"Existing recordings must not be overwritten");
        observations.close();
        for(const auto* file : {"observations.csv","ground_truth.csv","session.json"}) std::filesystem::remove(dir/file);
        std::filesystem::remove(dir);
        std::cout << "All core checks passed\n";
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
