#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

class Simulation : public Node {
    GDCLASS(Simulation, Node)

private:
    double simulation_time = 0.0;

protected:
    static void _bind_methods();

public:
    Simulation();
    ~Simulation();

    void run(double delta);
    double get_simulation_time() const;
};

}

