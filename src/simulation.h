#ifndef SIMULATION_H
#define SIMULATION_H

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

#include <vector>

#include "molecule.h"

namespace godot {

class Simulation : public RefCounted {
	GDCLASS(Simulation, RefCounted)

	int width = 0;
	int height = 0;
	int tick = 0;
	int molecule_count = 0;

	std::vector<Ref<Molecule>> grid;
	PackedByteArray pixels;

	int idx(int x, int y) const { return y * width + x; }
	bool in_bounds(int x, int y) const { return x >= 0 && y >= 0 && x < width && y < height; }
	bool is_empty(int x, int y) const { return in_bounds(x, y) && grid[idx(x, y)].is_null(); }

	void step_powder(Molecule *m, int x, int y);
	void step_fluid(Molecule *m, int x, int y);
	bool slide(Molecule *m, int x, int y);
	bool try_move(Molecule *m, int x, int y, int nx, int ny);
	bool can_displace(const Molecule *m, const Molecule *other, int dy) const;
	void move_molecule(Molecule *m, int x, int y, int nx, int ny);
	void swap_molecules(Molecule *a, int ax, int ay, Molecule *b, int bx, int by);

protected:
	static void _bind_methods();

public:
	static Ref<Simulation> create(int p_width, int p_height);

	void step();
	void spawn_circle(int cx, int cy, int radius, Molecule::Type type = Molecule::SAND);
	void clear();
	PackedByteArray get_pixels();

	int get_molecule_count() const { return molecule_count; }
};

} // namespace godot

#endif