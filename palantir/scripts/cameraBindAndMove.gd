extends Camera3D
var cameraPlane
const lowerLimit = -50
const upperLimit = 50
func HandleMovement() -> void:
	if Input.is_action_pressed("ui_left"):
		self.global_position[0] = clampf(self.global_position[0]-1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_right"):
		self.global_position[0] = clampf(self.global_position[0]+1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_up"):
		self.global_position[2] = clampf(self.global_position[2]-1, lowerLimit, upperLimit)
	if Input.is_action_pressed("ui_down"):
		self.global_position[2] = clampf(self.global_position[2]+1, lowerLimit, upperLimit)
func _ready() -> void:
	cameraPlane = get_parent_node_3d().global_position
func _process(delta: float) -> void:
	HandleMovement()
	pass
	
