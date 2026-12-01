extends Sprite2D

const TEX_WIDTH := 160
const TEX_HEIGHT := 90
const UPDATE_FPS := 60.0

# TMP nothing works :(
const MATERIAL_NAMES := ["Sand", "Water", "Steam", "Stone"]
const MATERIAL_TYPES := [
	Molecule.Type.SAND,
	Molecule.Type.WATER,
	Molecule.Type.STEAM,
	Molecule.Type.STONE,
]

@export var material_label: Label
@export var brush_label: Label
@export var fps_label: Label # DEBUG

var simulation: Simulation
var image: Image
var accumulator := 0.0
var current_type: Molecule.Type = Molecule.Type.SAND
var brush_radius := 3

# DEBUG
const FPS_REFRESH_INTERVAL := 0.25
var _fps_timer := 0.0


func _ready() -> void:
	texture_filter = CanvasItem.TEXTURE_FILTER_NEAREST
	centered = false
	position = Vector2.ZERO
	
	simulation = Simulation.create(TEX_WIDTH, TEX_HEIGHT)
	
	image = Image.create(TEX_WIDTH, TEX_HEIGHT, false, Image.FORMAT_RGBA8)
	texture = ImageTexture.create_from_image(image)
	render()
	
	scale = get_viewport_rect().size / Vector2(TEX_WIDTH, TEX_HEIGHT)
	
	_update_labels()


func _process(delta: float) -> void:
	_debug_update_fps(delta)
	
	if Input.is_mouse_button_pressed(MOUSE_BUTTON_LEFT):
		var p := get_local_mouse_position()
		simulation.spawn_circle(floori(p.x), floori(p.y), brush_radius, current_type)
	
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
		return
	
	if event.keycode == KEY_EQUAL:
		brush_radius = clamp(brush_radius+1, 0, 9)
		_update_labels()
		return
	
	if event.keycode == KEY_MINUS:
		brush_radius = clamp(brush_radius-1, 0, 9)
		_update_labels()
		return
	
	var index := -1
	if event.keycode >= KEY_1 and event.keycode <= KEY_9:
		index = event.keycode - KEY_1
	elif event.keycode >= KEY_KP_1 and event.keycode <= KEY_KP_9:
		index = event.keycode - KEY_KP_1
	
	if index >= 0 and index < MATERIAL_TYPES.size():
		current_type = MATERIAL_TYPES[index]
		_update_labels()


func _update_labels() -> void:
	if material_label != null:
		var index: int = MATERIAL_TYPES.find(current_type)
		material_label.text = "%d: %s" % [index + 1, MATERIAL_NAMES[index]]
	if brush_label != null:
		brush_label.text = "Brush size: %d" % [brush_radius+1]
	

# DEBUG
func _debug_update_fps(delta: float) -> void:
	if fps_label == null:
		return
	_fps_timer += delta
	if _fps_timer >= FPS_REFRESH_INTERVAL:
		_fps_timer = 0.0
		fps_label.text = "FPS: %d | Molecules: %d" % [Engine.get_frames_per_second(), simulation.molecule_count]


func render() -> void:
	image.set_data(TEX_WIDTH, TEX_HEIGHT, false, Image.FORMAT_RGBA8, simulation.get_pixels())
	(texture as ImageTexture).update(image)
