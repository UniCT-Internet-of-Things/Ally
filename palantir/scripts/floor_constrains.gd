class_name Constrains
extends Node3D
var floorPosY = -5.439
var ceilingPosY = 5.328
var cameraPlaneY = 22.0
func LinkValues() -> void:
	$floor.global_position[1] = floorPosY
	$ceiling.global_position[1] = ceilingPosY
	$"camera plane".global_position[1] = cameraPlaneY
func HandleZoom() -> void:
	if Input.is_action_just_pressed("scroll_up"):
		cameraPlaneY = clampf(cameraPlaneY-1, 22, 60)
	if Input.is_action_just_pressed("scroll_down"):
		cameraPlaneY = clampf(cameraPlaneY+1, 22, 60)
func _ready() -> void:
	pass
# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	HandleZoom()
	LinkValues()
