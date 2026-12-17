#include "molecule.h"

#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

static const Molecule::MaterialProps MATERIALS[Molecule::TYPE_COUNT] = {
	{ Molecule::STATIC, Color(0.0f, 0.0f, 0.0f, 0.0f), 0.0f, 2, 0 }, // AIR (Background)
	{ Molecule::POWDER, Color(0.86f, 0.75f, 0.45f), 0.06f, 1500, 0 }, // SAND
	{ Molecule::LIQUID, Color(0.20f, 0.40f, 0.90f), 0.08f, 1000, 4 }, // WATER
	{ Molecule::GAS, Color(0.85f, 0.88f, 0.92f), 0.08f, 1, 2 }, // STEAM
	{ Molecule::STATIC, Color(0.45f, 0.45f, 0.48f), 0.05f, 1000, 0 }, // STONE
	{ Molecule::STATIC, Color(0.78f, 0.96f, 0.96f), 0.05f, 1000, 0 }, // ICE
	{ Molecule::STATIC, Color(0.7f, 0.0f, 0.0f), 0.05f, 1000, 0 }, // HEATER
	{ Molecule::STATIC, Color(0.0f, 0.0f, 0.7f), 0.05f, 1000, 0 }, // COOLER
	{ Molecule::POWDER, Color(0.38f, 0.34f, 0.22f), 0.03f, 3000, 0 }, // WET_SAND
	{ Molecule::POWDER, Color(0.25f, 0.25f, 0.25f), 0.02f, 3500, 0 }, // MAGIC_POWDER
	{ Molecule::POWDER, Color(0.75f, 0.75f, 0.75f), 0.02f, 3200, 0 }, // DRY_CONCRETE
	{ Molecule::STATIC, Color(0.82f, 0.82f, 0.8f), 0.02f, 1000, 0 }, // CONCRETE
};

const Molecule::MaterialProps &Molecule::get_props(Type p_type) {
	return MATERIALS[p_type];
}

Molecule::Molecule(Type p_type) {
	
	type = p_type;
	if (p_type == AIR) {
		return;
	}
	
	const MaterialProps &p = get_props(p_type);
	color_shift = UtilityFunctions::randf_range(-1.0, 1.0);
	pixel_color = generate_color(p.color, p.color_variation * color_shift);
	horizontal_direction = UtilityFunctions::randf() < 0.5 ? 1 : -1;
}

void Molecule::update_state() {
	switch (type)
	{
	case ICE:
		if (temperature > 0) {
			change_state(WATER);
		}
		break;
	case WATER:
		if (temperature < 0) {
			change_state(ICE);
		} else if (temperature > 100) {
			change_state(STEAM);
		}
		break;
	case STEAM:
		if (temperature < 80) {
			change_state(WATER);
		}
		break;
	}
}

void Molecule::change_state(Type new_type) {
	type = new_type;
	const MaterialProps &p = get_props(new_type);
	pixel_color = generate_color(p.color, p.color_variation*color_shift);
}

Color Molecule::generate_color(Color p_color, float p_color_modifier) {
	return Color(
		CLAMP(p_color.r + p_color_modifier, 0.0f, 1.0f),
		CLAMP(p_color.g + p_color_modifier, 0.0f, 1.0f),
		CLAMP(p_color.b + p_color_modifier, 0.0f, 1.0f),
		p_color.a
	);
}