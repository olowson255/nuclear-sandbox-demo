#pragma once

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <vector>

#include "molecule.h"

namespace godot {

class Simulation : public RefCounted {
	GDCLASS(Simulation, RefCounted)

	int width = 0;
	int height = 0;
	int tick = 0;
	int molecule_count = 0;
	PackedByteArray pixels; // RGBA

	std::vector<Molecule> grid;

	int idx(int x, int y) { 
		return y * width + x;
	}
	bool in_bounds(int x, int y) {
		return x >= 0 && y >= 0 && x < width && y < height;
	}
	bool is_empty(int x, int y) {
		return in_bounds(x, y) && grid[idx(x, y)].type == Molecule::AIR;
	}

	void step_powder(Molecule *m, int x, int y);
	void step_liquid(Molecule *m, int x, int y);
	void step_gas(Molecule *m, int x, int y);
	bool slide(Molecule *m, int x, int y);
	void flutter(Molecule *m, int x, int y);
	bool try_move(Molecule *m, int x, int y, int nx, int ny);
	bool can_displace(Molecule *m, Molecule *other, int dy);
	void swap_molecules(int ax, int ay, int bx, int by);
	void update_positions();
	void update_temperature();
	static constexpr float HEAT_TRANSFER = 0.01f;
	static constexpr float AIR_HEAT_TRANSFER = 0.0005f;
	std::vector<float> temp_buffer;
	float heat_flow(const Molecule &self, int nx, int ny);
	void update_combine();
	Molecule *find_neighbor(int x, int y, Molecule::Type type);
	bool spawn_steam_above(int x, int y, float temperature);

protected:
	static void _bind_methods();

public:
	static Ref<Simulation> create(int p_width, int p_height);

	void step();
	void spawn_circle(int cx, int cy, int radius, int type = 0);
	void clear();
	PackedByteArray get_pixels();

	int get_molecule_count() const { return molecule_count; }
};

}