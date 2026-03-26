class_name RoomCreator
extends Node3D
var data_received
@export var roomTree: Tree
var roomList: Array[Room] = []
const SAVE_FILE = "user://stanze salvate.json"
@export var groundFloorMesh: Node3D
@export var firstFloorMesh: Node3D
func readJsonMessage(toRead) -> void:
	var json = JSON.new()
	var error = json.parse(toRead)
	if error == OK:
		data_received = json.data
		if typeof(data_received) == TYPE_ARRAY:
			print(data_received)
		elif typeof(data_received) == TYPE_DICTIONARY:
			print(data_received.MAC)
			if(groundFloorMesh.is_visible_in_tree()):
				addRoom("", 1, 1, Vector3(0,$"floor constrains/ceiling".global_position.y,0), "piano terra")
			else:
				addRoom("", 1, 1, Vector3(0,$"floor constrains/ceiling".global_position.y,0), "primo piano")
func findItem(roomName:String)->Room:
	for i in range(roomList.size()):
		if(roomList[i].getEtichetta() == roomName):
			return roomList[i]
	return null
func addRoom(roomName: String, sizeX: float, sizeZ: float, roomPosition: Vector3, level_: String) -> void:
	var found = false
	var toAdd
	if(data_received.stanza >= 0):
		for i in range(roomList.size()):
			if(roomList[i].etichetta.contains(var_to_str(int(data_received.stanza)))):
				found = true
				roomList[i].addDevice(data_received.MAC)
				roomTree.update()
		if(found == false):
			if(roomName.is_empty()):
				var name_ = "Aula " + var_to_str(int(data_received.stanza))
				toAdd = Room.newRoom(name_, sizeX, sizeZ, roomPosition, level_)
			else:
				toAdd = Room.newRoom(roomName, sizeX, sizeZ, roomPosition, level_)
			add_child(toAdd)
			toAdd.addDevice(data_received.MAC)
			roomList.append(toAdd)
			roomTree.update()
	else:
		for i in range(roomList.size()):
			if(roomList[i].etichetta.contains(var_to_str(int(-data_received.stanza)))):
				roomList[i].removeDevice(data_received.MAC)
				roomTree.update()
func serializeAndSave()->void:
	var save_file = FileAccess.open(SAVE_FILE, FileAccess.WRITE)
	for i in range(roomList.size()):
		var toSave = {}
		toSave["etichetta"] = roomList[i].getEtichetta()
		toSave["scaleX"] = roomList[i].getScaleX()
		toSave["scaleZ"] = roomList[i].getScaleZ()
		toSave["positionX"] = roomList[i].getPosX()
		toSave["positionY"] = roomList[i].getPosY()
		toSave["positionZ"] = roomList[i].getPosZ()
		toSave["level"] = roomList[i].getLevel()
		save_file.store_line(JSON.stringify(toSave))
	save_file.close()
func readFromSave()->void:
	var save_file = FileAccess.open(SAVE_FILE, FileAccess.READ)
	if(save_file == null):
		return
	while save_file.get_position() < save_file.get_length():
		var line = save_file.get_line()
		var room = JSON.parse_string(line)
		var pos = Vector3(room["positionX"], room["positionY"], room["positionZ"])
		var toAdd = Room.newRoom(room["etichetta"], room["scaleX"], room["scaleZ"], pos, room["level"])
		if(groundFloorMesh.is_visible_in_tree()):
			if(toAdd.getLevel() == "piano terra"):
				toAdd.show()
			else:
				toAdd.hide()
		elif (firstFloorMesh.is_visible_in_tree()):
			if(toAdd.getLevel() == "primo piano"):
				toAdd.show()
			else:
				toAdd.hide()
		add_child(toAdd)
		roomList.append(toAdd)
		roomTree.update()
	save_file.close()
func _ready() -> void:
	readFromSave()
func _process(delta: float) -> void:
	for i in range(roomList.size()):
		roomList[i].setPosY($"floor constrains/ceiling".global_position.y)
	pass

func _on_save_button_down() -> void:
	serializeAndSave()


func _on_exit_button_down() -> void:
	get_tree().quit()
