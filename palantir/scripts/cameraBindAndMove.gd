extends Camera3D
var cameraPlane
const lowerLimit = -50
const upperLimit = 50
var _touch_points: Dictionary = {}
var _last_single_pos: Vector2 = Vector2.ZERO
func HandleMovement() -> void:
	if Input.is_action_pressed("ui_left"):
		self.global_position[0] = clampf(self.global_position[0]-1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_right"):
		self.global_position[0] = clampf(self.global_position[0]+1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_up"):
		self.global_position[2] = clampf(self.global_position[2]-1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_down"):
		self.global_position[2] = clampf(self.global_position[2]+1, lowerLimit, upperLimit)

func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch:
		if event.pressed:
			_touch_points[event.index] = event.position
			if event.index == 0:
				_last_single_pos = event.position
		else:
			_touch_points.erase(event.index)
			
	elif event is InputEventScreenDrag:
		_touch_points[event.index] = event.position
		# Drag con un solo dito → pan XZ
		if _touch_points.size() == 1 and event.index == 0:
			var delta: Vector2 = event.position - _last_single_pos
			# Fattore di sensibilità: regola a piacere
			var sensitivity := 0.03
			self.global_position[0] = clampf(
				self.global_position[0] - delta.x * sensitivity,
				lowerLimit, upperLimit
			)
			self.global_position[2] = clampf(
				self.global_position[2] - delta.y * sensitivity,
				lowerLimit, upperLimit
			)
			_last_single_pos = event.position

func _ready() -> void:
	cameraPlane = get_parent_node_3d().global_position
func _process(delta: float) -> void:
	HandleMovement()
	pass
	
