extends Tree
@export var roomNode: RoomCreator
func update() -> void:
	clear()
	var root = create_item()
	hide_root = true
	for i in range(roomNode.roomList.size()):
		var added = create_item(root)
		added.set_text(0, roomNode.roomList[i].getEtichetta())
		updateRoom(added, roomNode.roomList[i])
func updateRoom(item:TreeItem, room: Room) -> void:
	for i in range(room.deviceList.size()):
		var added = create_item(item)
		added.set_text(0, room.deviceList[i])
func _ready() -> void:
	pass
func _process(delta: float) -> void:
	pass
