class_name Room
extends Node3D
var sizeX = 1.0
var sizeZ = 1.0
var etichetta: String
var level: String
var deviceList: Array[String] = []
@export var positionInBuilding: Vector3

const roomScene: PackedScene = preload("res://stanza.tscn")
# Called when the node enters the scene tree for the first time.
static func newRoom(etichetta_: String, sizeX_: float, sizeZ_: float, positionInBuilding_: Vector3, level_: String)->Room:
	var room = roomScene.instantiate();
	print("instantiate chiamata")
	room.etichetta = etichetta_
	room.sizeX = sizeX_
	room.sizeZ = sizeZ_
	room.level = level_
	room.positionInBuilding = positionInBuilding_
	return room;
func applyValues() -> void:
	$MeshInstance3D.scale.x = sizeX
	$MeshInstance3D.scale.z = sizeZ
	$Label3D.text = etichetta
	self.global_position.x = positionInBuilding.x
	self.global_position.z = positionInBuilding.z
	self.global_position.y = positionInBuilding.y
func changeColor() -> void:
	var material = $MeshInstance3D.get_active_material(0)
	if(deviceList.is_empty()):
		material.albedo_color.r = 1
		material.albedo_color.g = 0
	else:
		material.albedo_color.g = 1
		material.albedo_color.r = 0
func addDevice(mac:String)->void:
	if(deviceList.has(mac)):
		return
	else:
		deviceList.append(mac)
func removeDevice(mac:String)->void:
	deviceList.erase(mac)
func setScaleX(sizeX_: float)->void:
	sizeX = sizeX_
func getScaleX()->float:
	return sizeX
func setScaleZ(sizeZ_: float)->void:
	sizeZ = sizeZ_
func getScaleZ()->float:
	return sizeZ
func setEtichetta(etichetta_: String)->void:
	etichetta = etichetta_
func getEtichetta()->String:
	return etichetta
func setLevel(level_: String)->void:
	level = level_
func getLevel()->String:
	return level
func getPosX() -> float:
	return positionInBuilding.x
func getPosY() -> float:
	return positionInBuilding.y
func getPosZ() -> float:
	return positionInBuilding.z
func setPosX(value: float) -> void:
	positionInBuilding.x = value
func setPosZ(value:float) -> void:
	positionInBuilding.z = value
func setPosY(value:float) -> void:
	positionInBuilding.y = value
func setPos(positionInBuilding_: Vector3)->void:
	positionInBuilding = positionInBuilding_
func _ready() -> void:
	applyValues()
# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	changeColor()
	applyValues()
	pass
