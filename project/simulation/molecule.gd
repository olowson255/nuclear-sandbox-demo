class_name Molecule
extends RefCounted

enum Type { SAND, WATER, STEAM, STONE }
enum Behavior { STATIC, POWDER, LIQUID, GAS }

const PROPERTIES = {
	Type.SAND: {
		"behavior": Behavior.POWDER,
		"color": Color(0.86, 0.75, 0.45),
		"color_variation": 0.06,
		"density": 150,
		"gravity": 1,
		"dispersion": 0,
	},
	Type.WATER: {
		"behavior": Behavior.LIQUID,
		"color": Color(0.2, 0.4, 0.9),
		"color_variation": 0.08,
		"density": 100,
		"gravity": 1,
		"dispersion": 4,
	},
	Type.STEAM: {
		"behavior": Behavior.GAS,
		"color": Color(0.85, 0.88, 0.92),
		"color_variation": 0.08,
		"density": 1,
		"gravity": -1,
		"dispersion": 2,
	},
	Type.STONE: {
		"behavior": Behavior.STATIC,
		"color": Color(0.45, 0.45, 0.48),
		"color_variation": 0.05,
		"density": 1000,
		"gravity": 0,
		"dispersion": 0,
	},
}

var type: Type
var behavior: Behavior
var density: int
var gravity: int
var dispersion: int
var pixel_color: Color
var horizontal_direction: int = 1
var last_moved_tick: int = -1


func _init(t: Type = Type.SAND) -> void:
	type = t
	var props: Dictionary = PROPERTIES[t]
	behavior = props["behavior"]
	density = props["density"]
	gravity = props["gravity"]
	dispersion = props["dispersion"]

	var base: Color = props["color"]
	var shift: float = randf_range(-1.0, 1.0) * props["color_variation"]
	pixel_color = Color(
		clampf(base.r + shift, 0.0, 1.0),
		clampf(base.g + shift, 0.0, 1.0),
		clampf(base.b + shift, 0.0, 1.0),
		base.a
	)
	horizontal_direction = 1 if randf() < 0.5 else -1


func is_fluid() -> bool:
	return behavior == Behavior.LIQUID or behavior == Behavior.GAS
