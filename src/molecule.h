#ifndef MOLECULE_H
#define MOLECULE_H

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/binder_common.hpp>
#include <godot_cpp/variant/color.hpp>

namespace godot {

class Molecule : public RefCounted {
	GDCLASS(Molecule, RefCounted)

public:
	enum Type { SAND, WATER, STEAM, STONE };
	enum Behavior { STATIC, POWDER, LIQUID, GAS };
	static constexpr int TYPE_COUNT = 4;

	Type type = SAND;
	Behavior behavior = POWDER;
	int density = 0;
	int gravity = 0;
	int dispersion = 0;
	Color pixel_color;
	int horizontal_direction = 1;
	int last_moved_tick = -1;
	int timeout = 0;

	static Ref<Molecule> create(Type p_type = SAND);

	bool is_fluid() const { return behavior == LIQUID || behavior == GAS; }

#define GETSET(m_type, m_name) \
	m_type get_##m_name() const { return m_name; } \
	void set_##m_name(m_type p_value) { m_name = p_value; }

	GETSET(Type, type)
	GETSET(Behavior, behavior)
	GETSET(int, density)
	GETSET(int, gravity)
	GETSET(int, dispersion)
	GETSET(Color, pixel_color)
	GETSET(int, horizontal_direction)
	GETSET(int, last_moved_tick)
	GETSET(int, timeout)

protected:
	static void _bind_methods();
};

}

VARIANT_ENUM_CAST(Molecule::Type);
VARIANT_ENUM_CAST(Molecule::Behavior);

#endif