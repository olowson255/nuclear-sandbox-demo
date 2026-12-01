class_name Simulation
extends RefCounted

var width: int
var height: int
var tick := 0
var molecule_count := 0

var _grid: Array = []
var _pixels := PackedByteArray()


func _init(w: int, h: int) -> void:
	width = w
	height = h
	_pixels.resize(width * height * 4)
	_build_grid()

func step() -> void:
	tick += 1
	for y in range(height - 1, -1, -1):
		for xPos in width:
			var x = xPos if tick % 2 == 0 else width - (xPos + 1)
			var m: Molecule = _grid[x][y]
			if m == null or m.last_moved_tick == tick:
				continue

			match m.behavior:
				Molecule.Behavior.POWDER:
					_step_powder(m, x, y)
				Molecule.Behavior.LIQUID, Molecule.Behavior.GAS:
					_step_fluid(m, x, y)
				# STATIC: do nothing


func spawn_circle(cx: int, cy: int, radius: int, type: Molecule.Type = Molecule.Type.SAND) -> void:
	for dy in range(-radius, radius + 1):
		for dx in range(-radius, radius + 1):
			if dx * dx + dy * dy > radius * radius:
				continue
			var x := cx + dx
			var y := cy + dy
			if _is_empty(x, y):
				_set_molecule(x, y, Molecule.create(type))


func clear() -> void:
	for x in width:
		for y in height:
			_grid[x][y] = null
	molecule_count = 0


func get_pixels() -> PackedByteArray:
	var i := 0
	for y in height:
		for x in width:
			var m: Molecule = _grid[x][y]
			if m == null:
				_pixels[i] = 0
				_pixels[i + 1] = 0
				_pixels[i + 2] = 0
				_pixels[i + 3] = 0
			else:
				var c := m.pixel_color
				_pixels[i] = c.r8
				_pixels[i + 1] = c.g8
				_pixels[i + 2] = c.b8
				_pixels[i + 3] = c.a8
			i += 4
	return _pixels


# MOVEMENT RULES

# Powder: fall slip flip
func _step_powder(m: Molecule, x: int, y: int) -> void:
	var g := m.gravity
	var d := m.horizontal_direction

	if _try_move(m, x, y, x, y + g):
		return
	if _try_move(m, x, y, x + d, y + g):
		return

	m.horizontal_direction = -d


# fluid: fall slip slide flip
func _step_fluid(m: Molecule, x: int, y: int) -> void:
	var g := m.gravity
	var d := m.horizontal_direction

	if _try_move(m, x, y, x, y + g):
		return
	if _try_move(m, x, y, x + d, y + g):
		return
	if _slide(m, x, y):
		return

	m.horizontal_direction = -d

func _slide(m: Molecule, x: int, y: int) -> bool:
	var d := m.horizontal_direction
	var target_x := x
	for i in range(1, m.dispersion + 1):
		if not _is_empty(x + d * i, y):
			break
		target_x = x + d * i
	if target_x == x:
		return false
	_move_molecule(m, x, y, target_x, y)
	return true


func _try_move(m: Molecule, x: int, y: int, nx: int, ny: int) -> bool:
	if not _in_bounds(nx, ny):
		return false

	var other: Molecule = _grid[nx][ny]
	if other == null:
		_move_molecule(m, x, y, nx, ny)
		return true

	if _can_displace(m, other, ny - y):
		_swap_molecules(m, x, y, other, nx, ny)
		return true

	return false


func _can_displace(m: Molecule, other: Molecule, dy: int) -> bool:
	if not other.is_fluid():
		return false
	if dy > 0:
		return m.density > other.density
	if dy < 0:
		return m.density < other.density
	return false


# INTERNALS

func _build_grid() -> void:
	_grid.clear()
	for x in width:
		var column: Array = []
		column.resize(height)
		_grid.append(column)


func _in_bounds(x: int, y: int) -> bool:
	return x >= 0 and y >= 0 and x < width and y < height


func _is_empty(x: int, y: int) -> bool:
	return _in_bounds(x, y) and _grid[x][y] == null


func _set_molecule(x: int, y: int, m: Molecule) -> void:
	if _in_bounds(x, y):
		if _grid[x][y] == null and m != null:
			molecule_count += 1
		elif _grid[x][y] != null and m == null:
			molecule_count -= 1
		_grid[x][y] = m


func _move_molecule(m: Molecule, x: int, y: int, nx: int, ny: int) -> void:
	_grid[nx][ny] = m
	_grid[x][y] = null
	m.last_moved_tick = tick


func _swap_molecules(a: Molecule, ax: int, ay: int, b: Molecule, bx: int, by: int) -> void:
	_grid[bx][by] = a
	_grid[ax][ay] = b
	a.last_moved_tick = tick
	b.last_moved_tick = tick
