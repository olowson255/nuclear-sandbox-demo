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
	};
	static const int TYPE_COUNT = 5;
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
	int horizontal_direction = 1;
	int last_moved_tick = -1;
	

	Molecule(Type p_type = AIR);

	static const MaterialProps &get_props(Type p_type);
	const MaterialProps &props() const { return get_props(type); }
};