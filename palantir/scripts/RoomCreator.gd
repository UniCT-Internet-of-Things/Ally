class_name RoomCreator
extends Node3D
var data_received
@export var roomTree: Tree
@export var clientInstance: Client
var roomList: Array[Room] = []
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
	if(data_received.stanza > 0):
		for i in range(roomList.size()):
			if(roomList[i].etichetta.contains(var_to_str(int(data_received.stanza)))):
				found = true
				roomList[i].addDevice(data_received.MAC)
		if(found == false):
			if(roomName.is_empty()):
				var name_ = "Aula " + var_to_str(int(data_received.stanza))
				toAdd = Room.newRoom(name_, sizeX, sizeZ, roomPosition, level_)
			else:
				toAdd = Room.newRoom(roomName, sizeX, sizeZ, roomPosition, level_)
			add_child(toAdd)
			toAdd.addDevice(data_received.MAC)
			roomList.append(toAdd)
	elif(data_received.stanza < 0):
		for i in range(roomList.size()):
			if(roomList[i].etichetta.contains(var_to_str(int(-data_received.stanza)))):
				roomList[i].removeDevice(data_received.MAC)
	roomTree.update()
func serializeAndSave()->void:
	for i in range(roomList.size()):
		var toSave = {}
		toSave["etichetta"] = roomList[i].getEtichetta()
		toSave["scaleX"] = roomList[i].getScaleX()
		toSave["scaleZ"] = roomList[i].getScaleZ()
		toSave["positionX"] = roomList[i].getPosX()
		toSave["positionY"] = roomList[i].getPosY()
		toSave["positionZ"] = roomList[i].getPosZ()
		toSave["level"] = roomList[i].getLevel()
		var toSend = {}
		toSend["action"] = "move_room"
		toSend["data"] = toSave
		var state = clientInstance.socket.get_ready_state()
		if state == WebSocketPeer.STATE_OPEN:
			clientInstance.socket.send_text(JSON.stringify(toSend))
func readFromServer(line:String)->void:
	var room = JSON.parse_string(line)
	print("room: " + room["etichetta"])
	var pos = Vector3(room["positionX"], room["positionY"], room["positionZ"])
	var found:Room = findItem(room["etichetta"])
	if(found == null):
		found = Room.newRoom(room["etichetta"], room["scaleX"], room["scaleZ"], pos, room["level"])
	else:
		found.setLevel(room["level"])
		found.setPos(pos)
		found.setScaleX(room["scaleX"])
		found.setScaleZ(room["scaleZ"])
	if(groundFloorMesh.is_visible_in_tree()):
		if(found.getLevel() == "piano terra"):
			found.show()
		else:
			found.hide()
	elif (firstFloorMesh.is_visible_in_tree()):
		if(found.getLevel() == "primo piano"):
			found.show()
		else:
			found.hide()
	if(!roomList.has(found)):
		add_child(found)
		roomList.append(found)
	roomTree.update()
func _ready() -> void:
	pass
func _process(delta: float) -> void:
	for i in range(roomList.size()):
		roomList[i].setPosY($"floor constrains/ceiling".global_position.y)
	pass

func _on_save_button_down() -> void:
	serializeAndSave()
