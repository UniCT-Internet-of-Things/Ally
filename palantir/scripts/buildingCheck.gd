extends Node3D
@export var constrainsObj: Constrains
@export var groundFloor: Node3D
@export var firstFloor: Node3D
# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	constrainsObj.floorPosY = -5.439
	constrainsObj.ceilingPosY = 5.328
	constrainsObj.cameraPlaneY = 22.0

# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	pass

func _on_ground_floor_visibility_changed() -> void:
	if(groundFloor.is_visible_in_tree()):
		constrainsObj.floorPosY = -5.439
		constrainsObj.ceilingPosY = 5.328
		constrainsObj.cameraPlaneY = 22.0
	elif(firstFloor.is_visible_in_tree()):
		constrainsObj.floorPosY = 4.346
		constrainsObj.ceilingPosY = 13.69
		constrainsObj.cameraPlaneY = 40.763
