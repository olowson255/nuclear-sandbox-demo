#include "simulation.h"

namespace godot {

Simulation::Simulation() {
    simulation_time = 0.0;
}

Simulation::~Simulation() {
}

void Simulation::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("run", "delta"),
        &Simulation::run
    );

    ClassDB::bind_method(
        D_METHOD("get_simulation_time"),
        &Simulation::get_simulation_time
    );
}

void Simulation::run(double delta) {
    simulation_time += delta;
}

double Simulation::get_simulation_time() const {
    return simulation_time;
}

}

