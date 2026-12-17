extends Sprite2D

const SIMULATION_SCALE := 2
const TEX_WIDTH := 160*SIMULATION_SCALE
const TEX_HEIGHT := 90*SIMULATION_SCALE
const UPDATE_FPS := 60.0

enum MATERIAL_TYPES {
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
}
@export var brush_label: Label
@export var fps_label: Label # DEBUG

var simulation: Simulation
var image: Image
var accumulator := 0.0
var current_brush_type: MATERIAL_TYPES = MATERIAL_TYPES.STONE
var brush_radius := 3*SIMULATION_SCALE

@export var bar: Control
var material_buttons := {}

# DEBUG
const FPS_REFRESH_INTERVAL := 0.25
var fps_timer := 0.0


func _ready() -> void:
	texture_filter = CanvasItem.TEXTURE_FILTER_NEAREST
	centered = false
	position = Vector2.ZERO
	
	simulation = Simulation.create(TEX_WIDTH, TEX_HEIGHT)
	
	image = Image.create(TEX_WIDTH, TEX_HEIGHT, false, Image.FORMAT_RGBA8)
	texture = ImageTexture.create_from_image(image)
	render()
	
	scale = get_viewport_rect().size / Vector2(TEX_WIDTH, TEX_HEIGHT)
	
	setup_material_bar()
	update_labels()


func _process(delta: float) -> void:
	debug_update_fps(delta)
	var over_bar := mouse_over_bar()
	update_labels()
	
	if Input.is_mouse_button_pressed(MOUSE_BUTTON_LEFT) and not over_bar:
		var p := get_local_mouse_position()
		simulation.spawn_circle(floori(p.x), floori(p.y), brush_radius, current_brush_type)
	
	if Input.is_mouse_button_pressed(MOUSE_BUTTON_RIGHT) and not over_bar:
		var p := get_local_mouse_position()
		simulation.spawn_circle(floori(p.x), floori(p.y), brush_radius, MATERIAL_TYPES.AIR)
	
	accumulator += delta
	var step := 1.0 / UPDATE_FPS
	if accumulator >= step:
		accumulator = fmod(accumulator, step)
		simulation.step()
		render()


func _unhandled_input(event: InputEvent) -> void:
	if not (event is InputEventKey and event.pressed and not event.echo):
		return
	
	if event.keycode == KEY_SPACE:
		simulation.clear()
	
	if event.keycode == KEY_EQUAL:
		brush_radius = clamp(brush_radius+1*SIMULATION_SCALE, 0, 9*SIMULATION_SCALE)
	
	if event.keycode == KEY_MINUS:
		brush_radius = clamp(brush_radius-1*SIMULATION_SCALE, 0, 9*SIMULATION_SCALE)
	
	if event.keycode == KEY_1:
		current_brush_type = MATERIAL_TYPES.STONE
	if event.keycode == KEY_2:
		current_brush_type = MATERIAL_TYPES.SAND
	if event.keycode == KEY_3:
		current_brush_type = MATERIAL_TYPES.WATER
	if event.keycode == KEY_4:
		current_brush_type = MATERIAL_TYPES.HEATER
	if event.keycode == KEY_5:
		current_brush_type = MATERIAL_TYPES.COOLER
	if event.keycode == KEY_6:
		current_brush_type = MATERIAL_TYPES.MAGIC_POWDER
	if event.keycode == KEY_7:
		current_brush_type = MATERIAL_TYPES.DRY_CONCRETE


func update_labels() -> void:
	for t in material_buttons:
		material_buttons[t].set_pressed_no_signal(t == current_brush_type)
	if brush_label != null:
		@warning_ignore("integer_division")
		brush_label.text = "Brush size: %d" % [brush_radius/SIMULATION_SCALE+1]
	

# DEBUG
func debug_update_fps(delta: float) -> void:
	if fps_label == null:
		return
	fps_timer += delta
	if fps_timer >= FPS_REFRESH_INTERVAL:
		fps_timer = 0.0
		fps_label.text = "FPS: %d | Molecules: %d" % [Engine.get_frames_per_second(), simulation.molecule_count]


func render() -> void:
	image.set_data(TEX_WIDTH, TEX_HEIGHT, false, Image.FORMAT_RGBA8, simulation.get_pixels())
	(texture as ImageTexture).update(image)


func setup_material_bar() -> void:
	if bar == null:
		return
	
	for node in bar.find_children("*", "Button", true, false):
		var button := node as Button
		
		var key := button.text.strip_edges().to_upper().replace(" ", "_")
		if not MATERIAL_TYPES.has(key):
			push_warning("Material bar: no material called '%s'" % button.text)
			continue
		var t: MATERIAL_TYPES = MATERIAL_TYPES[key]
		
		button.toggle_mode = true
		button.focus_mode = Control.FOCUS_NONE
		button.pressed.connect(func(): current_brush_type = t)
		material_buttons[t] = button


func mouse_over_bar() -> bool:
	return bar != null and bar.get_global_rect().has_point(get_viewport().get_mouse_position())
