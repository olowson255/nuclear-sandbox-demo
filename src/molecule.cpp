#include "molecule.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

struct MaterialProps {
	Molecule::Behavior behavior;
	Color color;
	float color_variation;
	int density;
	int gravity;
	int dispersion;
};

static const MaterialProps MATERIALS[Molecule::TYPE_COUNT] = {
	{ Molecule::POWDER, Color(0.86f, 0.75f, 0.45f), 0.06f, 150, 1, 0 }, // SAND
	{ Molecule::LIQUID, Color(0.20f, 0.40f, 0.90f), 0.08f, 100, 1, 4 }, // WATER
	{ Molecule::GAS, Color(0.85f, 0.88f, 0.92f), 0.08f, 1, -1, 2 }, // STEAM
	{ Molecule::STATIC, Color(0.45f, 0.45f, 0.48f), 0.05f, 1000, 0, 0 }, // STONE
};

#define BIND_PROPERTY(m_variant, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &Molecule::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, "value"), &Molecule::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_variant, #m_name), "set_" #m_name, "get_" #m_name);

void Molecule::_bind_methods() {
	BIND_ENUM_CONSTANT(SAND);
	BIND_ENUM_CONSTANT(WATER);
	BIND_ENUM_CONSTANT(STEAM);
	BIND_ENUM_CONSTANT(STONE);
	BIND_ENUM_CONSTANT(STATIC);
	BIND_ENUM_CONSTANT(POWDER);
	BIND_ENUM_CONSTANT(LIQUID);
	BIND_ENUM_CONSTANT(GAS);

	ClassDB::bind_static_method("Molecule", D_METHOD("create", "type"), &Molecule::create, DEFVAL(SAND));
	ClassDB::bind_method(D_METHOD("is_fluid"), &Molecule::is_fluid);

	BIND_PROPERTY(Variant::INT, type)
	BIND_PROPERTY(Variant::INT, behavior)
	BIND_PROPERTY(Variant::INT, density)
	BIND_PROPERTY(Variant::INT, gravity)
	BIND_PROPERTY(Variant::INT, dispersion)
	BIND_PROPERTY(Variant::COLOR, pixel_color)
	BIND_PROPERTY(Variant::INT, horizontal_direction)
	BIND_PROPERTY(Variant::INT, last_moved_tick)
	BIND_PROPERTY(Variant::INT, timeout)
}

Ref<Molecule> Molecule::create(Type p_type) {
	ERR_FAIL_INDEX_V(p_type, TYPE_COUNT, Ref<Molecule>());
	const MaterialProps &p = MATERIALS[p_type];

	Ref<Molecule> m;
	m.instantiate();
	m->type = p_type;
	m->behavior = p.behavior;
	m->density = p.density;
	m->gravity = p.gravity;
	m->dispersion = p.dispersion;

	float shift = UtilityFunctions::randf_range(-1.0, 1.0) * p.color_variation;
	m->pixel_color = Color(
			CLAMP(p.color.r + shift, 0.0f, 1.0f),
			CLAMP(p.color.g + shift, 0.0f, 1.0f),
			CLAMP(p.color.b + shift, 0.0f, 1.0f),
			p.color.a);

	m->horizontal_direction = UtilityFunctions::randf() < 0.5 ? 1 : -1;
	return m;
}