#pragma once

#include <godot_cpp/variant/color.hpp>

class Molecule {
public:
	enum Type {
		AIR,
		SAND,
		WATER,
		STEAM,
		STONE,
		ICE,
		HEATER,
		COOLER,
		WET_SAND,
		MAGIC_POWDER,
		DRY_CONCRETE,
		CONCRETE
	};
	static const int TYPE_COUNT = 12;
	enum Behavior { 
		STATIC, 
		POWDER, 
		LIQUID, 
		GAS 
	};

	struct MaterialProps {
		Molecule::Behavior behavior;
		godot::Color color;
		float color_variation;
		int density;
		int dispersion;
	};

	Type type = AIR;
	godot::Color pixel_color;
	float color_shift = 0.0f;
	int horizontal_direction = 1;
	int last_moved_tick = -1;
	float temperature = 20.0f;
	

	Molecule(Type p_type = AIR);

	static const MaterialProps &get_props(Type p_type);
	void update_state();
	void change_state(Type new_type);
	static godot::Color generate_color(godot::Color p_color, float p_color_modifier);
	const MaterialProps &props() const { return get_props(type); }
};