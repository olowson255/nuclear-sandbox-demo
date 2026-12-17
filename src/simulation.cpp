#include "simulation.h"

#include <godot_cpp/core/class_db.hpp>

#include <utility>

using namespace godot;

void Simulation::_bind_methods() {	
	ClassDB::bind_static_method("Simulation", D_METHOD("create", "width", "height"), &Simulation::create);

	ClassDB::bind_method(D_METHOD("step"), &Simulation::step);
	ClassDB::bind_method(D_METHOD("spawn_circle", "cx", "cy", "radius", "type"), &Simulation::spawn_circle, DEFVAL(0));
	ClassDB::bind_method(D_METHOD("clear"), &Simulation::clear);
	ClassDB::bind_method(D_METHOD("get_pixels"), &Simulation::get_pixels);

	ClassDB::bind_method(D_METHOD("get_molecule_count"), &Simulation::get_molecule_count);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "molecule_count"), "", "get_molecule_count");
}

Ref<Simulation> Simulation::create(int p_width, int p_height) {
	Ref<Simulation> sim;
	sim.instantiate();

	sim->width = p_width;
	sim->height = p_height;

	sim->pixels.resize(p_width * p_height * 4);
	sim->grid.resize(p_width * p_height);
	sim->temp_buffer.resize(p_width * p_height);

	return sim;
}

void Simulation::step() {
	tick++;

	update_positions();
	update_temperature();
	update_combine();
}

void Simulation::spawn_circle(int cx, int cy, int radius, int n_type) {
	if (n_type < 0 || n_type >= Molecule::TYPE_COUNT)
		return;

	Molecule::Type type = static_cast<Molecule::Type>(n_type);
	
	for (int dy = -radius; dy <= radius; dy++) {
		for (int dx = -radius; dx <= radius; dx++) {
			if (dx * dx + dy * dy > radius * radius) {
				continue;
			}
			int x = cx + dx;
			int y = cy + dy;
			if (!in_bounds(x, y)) {
                continue;
            }
			Molecule &cell = grid[idx(x, y)];
			bool eraser = (type == Molecule::AIR);

			if (eraser && cell.type != Molecule::AIR) {
				cell = Molecule(Molecule::AIR);
				molecule_count--;
			} else if (!eraser && cell.type == Molecule::AIR) {
				cell = Molecule(type);
				molecule_count++;
			}
		}
	}
}

void Simulation::clear() {
	for (Molecule &m : grid) {
		m = Molecule(Molecule::AIR);
	}
	molecule_count = 0;
}

PackedByteArray Simulation::get_pixels() {
	uint8_t *out = pixels.ptrw();

	for (int i = 0; i < width * height; i++) {
		const Molecule &m = grid[i];

		if (m.type != Molecule::AIR) {
			out[i * 4 + 0] = static_cast<uint8_t>(m.pixel_color.r * 255.0f);
			out[i * 4 + 1] = static_cast<uint8_t>(m.pixel_color.g * 255.0f);
			out[i * 4 + 2] = static_cast<uint8_t>(m.pixel_color.b * 255.0f);
			out[i * 4 + 3] = static_cast<uint8_t>(m.pixel_color.a * 255.0f);
		} else {
			out[i * 4 + 0] = 0;
			out[i * 4 + 1] = 0;
			out[i * 4 + 2] = 0;
			out[i * 4 + 3] = 0;
		}
	}
	return pixels;
}

// MOVEMENT RULES

void Simulation::step_powder(Molecule *m, int x, int y) {
	int d = m->horizontal_direction;
	
	if (try_move(m, x, y, x, y + 1)) {
		return;
	}
	if (try_move(m, x, y, x + d, y + 1)) {
		return;
	}

	m->horizontal_direction = -d;
}

void Simulation::step_liquid(Molecule *m, int x, int y) {
	int d = m->horizontal_direction;

	if (try_move(m, x, y, x, y + 1)) {
		return;
	}
	if (try_move(m, x, y, x + d, y + 1)) {
		return;
	}
	if (slide(m, x, y)) {
		return;
	}

	m->horizontal_direction = -d;
}

void Simulation::step_gas(Molecule *m, int x, int y) {
	int d = m->horizontal_direction;

	if (try_move(m, x, y, x, y - 1)) {
		flutter(&grid[idx(x, y - 1)] , x, y - 1);
		return;
	}
	if (try_move(m, x, y, x + d, y - 1)) {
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

	for (int i = 1; i <= m->props().dispersion; i++) {
		if (!is_empty(x + d * i, y)) {
			break;
		}
		target_x = x + d * i;
	}

	if (target_x == x) {
		return false;
	}
	swap_molecules(x, y, target_x, y);
	return true;
}

void Simulation::flutter(Molecule *m, int x, int y) {
	int r = UtilityFunctions::randi() % 16;
	int d = (r == 0) ? -1 : (r == 1) ? 1 : 0;
	if (d != 0 && is_empty(x + d, y)) {
		swap_molecules(x, y, x + d, y);
	}
}

bool Simulation::try_move(Molecule *m, int x, int y, int nx, int ny) {
	if (!in_bounds(nx, ny)) {
		return false;
	}

	Molecule *other = &grid[idx(nx, ny)];
	
	if (other->type == Molecule::AIR) {
		swap_molecules(x, y, nx, ny);
		return true;
	}

	if (can_displace(m, other, ny - y)) {
		swap_molecules(x, y, nx, ny);
		return true;
	}

	return false;
}

bool Simulation::can_displace(Molecule *m, Molecule *other, int dy) {
	const Molecule::MaterialProps &mine = m->props();
	const Molecule::MaterialProps &theirs = other->props();

	bool fluid = (theirs.behavior == Molecule::LIQUID || theirs.behavior == Molecule::GAS);
	bool powder_sinking = (mine.behavior == Molecule::POWDER && theirs.behavior == Molecule::POWDER && dy > 0);

	if (!fluid && !powder_sinking) {
		return false;
	}
	if (dy > 0) {
		return mine.density > theirs.density;
	}
	if (dy < 0) {
		return mine.density < theirs.density;
	}
	return false;
}

void Simulation::swap_molecules(int ax, int ay, int bx, int by) {
	std::swap(grid[idx(ax, ay)], grid[idx(bx, by)]);
	grid[idx(ax, ay)].last_moved_tick = tick;
	grid[idx(bx, by)].last_moved_tick = tick;
}

float Simulation::heat_flow(const Molecule &self, int nx, int ny) {
		const Molecule &other = grid[idx(nx, ny)];
		float t = (self.type == Molecule::AIR || other.type == Molecule::AIR) ? AIR_HEAT_TRANSFER : HEAT_TRANSFER;
		return t * (other.temperature - self.temperature);
}

Molecule *Simulation::find_neighbor(int x, int y, Molecule::Type type) {
	const int dx[4] = { 0, 1, -1, 0 };
	const int dy[4] = { -1, 0, 0, 1 };
 
	for (int i = 0; i < 4; i++) {
		int nx = x + dx[i];
		int ny = y + dy[i];
		if (in_bounds(nx, ny) && grid[idx(nx, ny)].type == type) {
			return &grid[idx(nx, ny)];
		}
	}
	return nullptr;
}

bool Simulation::spawn_steam_above(int x, int y, float temperature) {
	for (int ny = y - 1; ny >= 0; ny--) {
		Molecule &cell = grid[idx(x, ny)];
		if (cell.type == Molecule::AIR) {
			cell = Molecule(Molecule::STEAM);
			cell.temperature = temperature;
			molecule_count++;
			return true;
		}
	}
	return false;
}

void Simulation::update_positions() {
	for (int y = height - 1; y >= 0; y--) {
		for (int x_pos = 0; x_pos < width; x_pos++) {
			int x = (tick % 2 == 0) ? x_pos : width - 1 - x_pos;

			Molecule *m = &grid[idx(x, y)];

			if (m->type == Molecule::AIR || m->last_moved_tick == tick) {
				continue;
			}

			switch (m->props().behavior) {
				case Molecule::POWDER:
					step_powder(m, x, y);
					break;
				case Molecule::LIQUID:
					step_liquid(m, x, y);
					break;
				case Molecule::GAS:
					step_gas(m, x, y);
					break;
				case Molecule::STATIC:
					break;
			}
		}
	}
}

void Simulation::update_temperature() {
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			const Molecule &self = grid[idx(x, y)];
			float t = self.temperature;
			float flow = 0.0f;
 
			if (x > 0) {
				flow += heat_flow(self, x - 1, y);
			}
			if (x < width - 1) {
				flow += heat_flow(self, x + 1, y);
			}
			if (y > 0) {
				flow += heat_flow(self, x, y - 1);
			}
			if (y < height - 1) {
				flow += heat_flow(self, x, y + 1);
			}
 
			temp_buffer[idx(x, y)] = t + flow;
		}
	}
 
	for (int i = 0; i < width * height; i++) {
		Molecule &m = grid[i];
		m.temperature = temp_buffer[i];
 
		switch (m.type) {
			case Molecule::COOLER:
				m.temperature = -50.0f;
				break;
			case Molecule::HEATER:
				m.temperature = 150.0f;
				break;
			case Molecule::AIR:
				m.temperature = 20.0f;
				break;
			default:
				break;
		}
		m.update_state();
	}
}

void Simulation::update_combine() {
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			Molecule &self = grid[idx(x, y)];
 
			switch (self.type) {
				case Molecule::SAND: {
					Molecule *water = find_neighbor(x, y, Molecule::WATER);
					if (water != nullptr && self.temperature < 100.0f) {
						self.change_state(Molecule::WET_SAND);
						
						*water = Molecule(Molecule::AIR);
						molecule_count--;
					}
					break;
				}
 
				case Molecule::WET_SAND:
					if (self.temperature > 100.0f && spawn_steam_above(x, y, self.temperature)) {
						self.change_state(Molecule::SAND);
					}
					break;
				
				case Molecule::DRY_CONCRETE:
					Molecule *water = find_neighbor(x, y, Molecule::WATER);
					if (water != nullptr && self.temperature < 100.0f) {
						self.change_state(Molecule::CONCRETE);
						
						*water = Molecule(Molecule::AIR);
						molecule_count--;
					}
					break;
			}
		}
	}
}