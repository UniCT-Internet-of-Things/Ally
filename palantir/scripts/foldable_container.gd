class_name Drawer
extends FoldableContainer
@export var roomNode: RoomCreator
@export var treeNode: Tree
@export var horizontalSize: SpinBox
@export var verticalSize: SpinBox
@export var horizontalPos: SpinBox
@export var verticalPos: SpinBox
@export var roomLocation: OptionButton
@export var currentLocation: OptionButton
@export var groundFloorMesh: Node3D
@export var firstFloorMesh: Node3D

@export var hSizeT: Label
@export var vSizeT: Label
@export var hPosT: Label
@export var vPosT: Label
@export var rLocT: Label
@export var saveB: Button
var currentRoom = null
# Called when the node enters the scene tree for the first time.
func HideControls()->void:
	horizontalSize.hide()
	hSizeT.hide()
	verticalSize.hide()
	vSizeT.hide()
	horizontalPos.hide()
	hPosT.hide()
	verticalPos.hide()
	vPosT.hide()
	roomLocation.hide()
	rLocT.hide()
	saveB.hide()
func ShowControls()->void:
	horizontalSize.show()
	hSizeT.show()
	verticalSize.show()
	vSizeT.show()
	horizontalPos.show()
	hPosT.show()
	verticalPos.show()
	vPosT.show()
	roomLocation.show()
	rLocT.show()
	saveB.show()
func _ready() -> void:
	groundFloorMesh.show()
	firstFloorMesh.hide()
	pass # Replace with function body.


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	pass


func _on_tree_item_activated() -> void:
	var item = treeNode.get_selected()
	var label = item.get_text(0)
	currentRoom = roomNode.findItem(label)
	if(currentRoom == null):
		return
	horizontalSize.set_value_no_signal(currentRoom.getScaleX())
	verticalSize.set_value_no_signal(currentRoom.getScaleZ())
	horizontalPos.set_value_no_signal(currentRoom.getPosX())
	verticalPos.set_value_no_signal(currentRoom.getPosZ())
	if(currentRoom.getLevel() == "piano terra"):
		roomLocation.selected = 0
	elif(currentRoom.getLevel() == "primo piano"):
		roomLocation.selected = 1
func _on_h_size_value_changed(value: float) -> void:
	if(currentRoom == null):
		return
	currentRoom.setScaleX(value)


func _on_v_size_value_changed(value: float) -> void:
	if(currentRoom == null):
		return
	currentRoom.setScaleZ(value)


func _on_h_pos_value_changed(value: float) -> void:
	if(currentRoom == null):
		return
	currentRoom.setPosX(value)


func _on_v_pos_value_changed(value: float) -> void:
	if(currentRoom == null):
		return
	currentRoom.setPosZ(value)


func _on_room_button_item_selected(index: int) -> void:
	if(currentRoom == null):
		return
	if(index == 0):
		currentRoom.setLevel("piano terra")
		if(groundFloorMesh.is_visible_in_tree()):
			currentRoom.show()
		else:
			currentRoom.hide()
	if(index == 1):
		currentRoom.setLevel("primo piano")
		if(firstFloorMesh.is_visible_in_tree()):
				currentRoom.show()
		else:
			currentRoom.hide()


func _on_level_button_item_selected(index: int) -> void:
	if(index == 0):
		groundFloorMesh.show()
		firstFloorMesh.hide()
		for i in range(roomNode.roomList.size()):
			if(roomNode.roomList[i].getLevel() == "piano terra"):
				roomNode.roomList[i].show()
			else:
				roomNode.roomList[i].hide()
	if(index == 1):
		firstFloorMesh.show()
		groundFloorMesh.hide()
		for i in range(roomNode.roomList.size()):
			if(roomNode.roomList[i].getLevel() == "primo piano"):
				roomNode.roomList[i].show()
			else:
				roomNode.roomList[i].hide()
