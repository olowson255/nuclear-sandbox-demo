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
};

const Molecule::MaterialProps &Molecule::get_props(Type p_type) {
	return MATERIALS[p_type];
}

Molecule::Molecule(Type p_type) {
	const MaterialProps &p = get_props(p_type);

	type = p_type;

	float shift = UtilityFunctions::randf_range(-1.0, 1.0) * p.color_variation;
	pixel_color = Color(
			CLAMP(p.color.r + shift, 0.0f, 1.0f),
			CLAMP(p.color.g + shift, 0.0f, 1.0f),
			CLAMP(p.color.b + shift, 0.0f, 1.0f),
			p.color.a
		);

	horizontal_direction = UtilityFunctions::randf() < 0.5 ? 1 : -1;
}