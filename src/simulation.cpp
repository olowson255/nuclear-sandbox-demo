#include "simulation.h"

#include <godot_cpp/core/class_db.hpp>

#include <utility>

using namespace godot;

void Simulation::_bind_methods() {
	ClassDB::bind_static_method("Simulation", D_METHOD("create", "width", "height"), &Simulation::create);
	ClassDB::bind_method(D_METHOD("step"), &Simulation::step);
	ClassDB::bind_method(D_METHOD("spawn_circle", "cx", "cy", "radius", "type"), &Simulation::spawn_circle, DEFVAL(Molecule::SAND));
	ClassDB::bind_method(D_METHOD("clear"), &Simulation::clear);
	ClassDB::bind_method(D_METHOD("get_pixels"), &Simulation::get_pixels);

	ClassDB::bind_method(D_METHOD("get_molecule_count"), &Simulation::get_molecule_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "molecule_count"), "", "get_molecule_count");
}

Ref<Simulation> Simulation::create(int p_width, int p_height) {
	ERR_FAIL_COND_V(p_width <= 0 || p_height <= 0, Ref<Simulation>());

	Ref<Simulation> sim;
	sim.instantiate();
	sim->width = p_width;
	sim->height = p_height;
	sim->grid.resize(p_width * p_height);
	sim->pixels.resize(p_width * p_height * 4);
	return sim;
}

// PUBLIC API

void Simulation::step() {
	tick++;
	for (int y = height - 1; y >= 0; y--) {
		for (int x_pos = 0; x_pos < width; x_pos++) {
			int x = (tick % 2 == 0) ? x_pos : width - (x_pos + 1);

			Molecule *m = grid[idx(x, y)].ptr();
			if (m == nullptr || m->last_moved_tick == tick) {
				continue;
			}

			switch (m->behavior) {
				case Molecule::POWDER:
					step_powder(m, x, y);
					break;
				case Molecule::LIQUID:
				case Molecule::GAS:
					step_fluid(m, x, y);
					break;
				case Molecule::STATIC:
					break;
			}
		}
	}
}

void Simulation::spawn_circle(int cx, int cy, int radius, Molecule::Type type) {
	for (int dy = -radius; dy <= radius; dy++) {
		for (int dx = -radius; dx <= radius; dx++) {
			if (dx * dx + dy * dy > radius * radius) {
				continue;
			}
			int x = cx + dx;
			int y = cy + dy;
			if (is_empty(x, y)) {
				grid[idx(x, y)] = Molecule::create(type);
				molecule_count++;
			}
		}
	}
}

void Simulation::clear() {
	for (Ref<Molecule> &cell : grid) {
		cell.unref();
	}
	molecule_count = 0;
}

PackedByteArray Simulation::get_pixels() {
	uint8_t *out = pixels.ptrw();
	for (size_t i = 0; i < grid.size(); i++) {
		const Molecule *m = grid[i].ptr();
		uint8_t *px = out + i * 4;
		if (m == nullptr) {
			px[0] = px[1] = px[2] = px[3] = 0;
		} else {
			const Color &c = m->pixel_color;
			px[0] = static_cast<uint8_t>(CLAMP(c.r * 255.0f + 0.5f, 0.0f, 255.0f));
			px[1] = static_cast<uint8_t>(CLAMP(c.g * 255.0f + 0.5f, 0.0f, 255.0f));
			px[2] = static_cast<uint8_t>(CLAMP(c.b * 255.0f + 0.5f, 0.0f, 255.0f));
			px[3] = static_cast<uint8_t>(CLAMP(c.a * 255.0f + 0.5f, 0.0f, 255.0f));
		}
	}
	return pixels;
}

// MOVEMENT RULES

// Powder: fall, slip, flip
void Simulation::step_powder(Molecule *m, int x, int y) {
	int g = m->gravity;
	int d = m->horizontal_direction;

	if (try_move(m, x, y, x, y + g)) {
		return;
	}
	if (try_move(m, x, y, x + d, y + g)) {
		return;
	}

	m->horizontal_direction = -d;
}

// Fluid: fall, slip, slide, flip
void Simulation::step_fluid(Molecule *m, int x, int y) {
	int g = m->gravity;
	int d = m->horizontal_direction;

	if (try_move(m, x, y, x, y + g)) {
		return;
	}
	if (try_move(m, x, y, x + d, y + g)) {
		return;
	}
	if (slide(m, x, y)) {
		return;
	}

	m->horizontal_direction = -d;
}

bool Simulation::slide(Molecule *m, int x, int y) {
	int d = m->horizontal_direction;
	int target_x = x;
	for (int i = 1; i <= m->dispersion; i++) {
		if (!is_empty(x + d * i, y)) {
			break;
		}
		target_x = x + d * i;
	}
	if (target_x == x) {
		return false;
	}
	move_molecule(m, x, y, target_x, y);
	return true;
}

bool Simulation::try_move(Molecule *m, int x, int y, int nx, int ny) {
	if (!in_bounds(nx, ny)) {
		return false;
	}

	Molecule *other = grid[idx(nx, ny)].ptr();
	if (other == nullptr) {
		move_molecule(m, x, y, nx, ny);
		return true;
	}

	if (can_displace(m, other, ny - y)) {
		swap_molecules(m, x, y, other, nx, ny);
		return true;
	}

	return false;
}

bool Simulation::can_displace(const Molecule *m, const Molecule *other, int dy) const {
	if (!other->is_fluid()) {
		return false;
	}
	if (dy > 0) {
		return m->density > other->density;
	}
	if (dy < 0) {
		return m->density < other->density;
	}
	return false;
}

// INTERNALS

void Simulation::move_molecule(Molecule *m, int x, int y, int nx, int ny) {
	grid[idx(nx, ny)] = grid[idx(x, y)];
	grid[idx(x, y)].unref();
	m->last_moved_tick = tick;
}

void Simulation::swap_molecules(Molecule *a, int ax, int ay, Molecule *b, int bx, int by) {
	std::swap(grid[idx(ax, ay)], grid[idx(bx, by)]);
	a->last_moved_tick = tick;
	b->last_moved_tick = tick;
}