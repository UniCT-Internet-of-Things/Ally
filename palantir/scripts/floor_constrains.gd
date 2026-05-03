class_name Constrains
extends Node3D
var floorPosY = -5.439
var ceilingPosY = 5.328
var cameraPlaneY = 22.0
var _touch_points: Dictionary = {}
var _last_pinch_distance: float = 0.0
const PINCH_SENSITIVITY := 0.05
func LinkValues() -> void:
	$floor.global_position[1] = floorPosY
	$ceiling.global_position[1] = ceilingPosY
	$"camera plane".global_position[1] = cameraPlaneY
func HandleZoom() -> void:
	if Input.is_action_just_pressed("scroll_up"):
		cameraPlaneY = clampf(cameraPlaneY-1, 22, 60)
	if Input.is_action_just_pressed("scroll_down"):
		cameraPlaneY = clampf(cameraPlaneY+1, 22, 60)
func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch:
		if event.pressed:
			_touch_points[event.index] = event.position
		else:
			_touch_points.erase(event.index)
			_last_pinch_distance = 0.0   # reset quando si alza un dito
 
	elif event is InputEventScreenDrag:
		_touch_points[event.index] = event.position
 
		# Pinch con due dita → zoom
		if _touch_points.size() == 2:
			var keys = _touch_points.keys()
			var pos_a: Vector2 = _touch_points[keys[0]]
			var pos_b: Vector2 = _touch_points[keys[1]]
			var dist: float = pos_a.distance_to(pos_b)
 
			if _last_pinch_distance > 0.0:
				var delta: float = _last_pinch_distance - dist
				# delta > 0  → dita che si avvicinano  → zoom out (cameraPlaneY sale)
				# delta < 0  → dita che si allontanano → zoom in  (cameraPlaneY scende)
				cameraPlaneY = clampf(
					cameraPlaneY + delta * PINCH_SENSITIVITY,
					22, 60
				)
			_last_pinch_distance = dist

func _ready() -> void:
	pass
# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	HandleZoom()
	LinkValues()
