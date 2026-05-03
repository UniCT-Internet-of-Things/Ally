class_name Client
extends Node3D

var websocket_url = "://localhost:8443/ws/updates"
var wssSocket = "wss" + websocket_url
var wsSocket = "ws" + websocket_url
var socket = WebSocketPeer.new()
var token: String
@export var roomManagerRef: RoomCreator
@export var ControlNode: Drawer
# Called when the node enters the scene tree for the first time.
func AdminEvaluation(packet: String) -> void:
	var json = JSON.new()
	var error = json.parse(packet)
	var data_received
	if error == OK:
		data_received = json.data
		if typeof(data_received) == TYPE_DICTIONARY:
			if(data_received["status"] == "admin_granted"):
				ControlNode.ShowControls()
			elif(data_received["status"] == "guest"):
				ControlNode.HideControls()
func _ready() -> void:
	ControlNode.HideControls()
	var url = wssSocket
	if OS.get_name() == "Web":
		token = JavaScriptBridge.eval("window.parent.adminToken")
		var is_https = JavaScriptBridge.eval("window.location.protocol === 'https:';")
		var hostname: String = JavaScriptBridge.eval("window.location.hostname")
		websocket_url = "://" + hostname + ":8443/ws/updates"
		wssSocket = "wss" + websocket_url
		wsSocket = "ws" + websocket_url
		url = wssSocket if is_https else wsSocket
	
	var err = socket.connect_to_url(url)
	if err == OK:
		print("Connecting to %s..." % url)
		await get_tree().create_timer(4).timeout
		if(token != null):
			var toSend = {}
			toSend["action"] = "authenticate";
			toSend["token"] = token;
			socket.poll()
			var state = socket.get_ready_state()
			if state == WebSocketPeer.STATE_OPEN:
				socket.send_text(JSON.stringify(toSend))
	else:
		push_error("Unable to connect.")
		set_process(false)


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	socket.poll()
	var state = socket.get_ready_state()
	if state == WebSocketPeer.STATE_OPEN:
		while socket.get_available_packet_count():
			var packet = socket.get_packet()
			if socket.was_string_packet():
				var packet_text = packet.get_string_from_utf8()
				if(packet_text.contains("MAC")):
					roomManagerRef.readJsonMessage(packet_text)
				elif(packet_text.contains("status")):
					AdminEvaluation(packet_text);
				elif(packet_text.contains("room_update")):
					var json = JSON.new()
					var error = json.parse(packet_text)
					if error == OK:
						var line = json.data
						print(line["data"])
						roomManagerRef.readFromServer(var_to_str(line["data"]))
			else:
				print("< Got binary data from server: %d bytes" % packet.size())

	elif state == WebSocketPeer.STATE_CLOSING:
		pass

	elif state == WebSocketPeer.STATE_CLOSED:
		var code = socket.get_close_code()
		print("WebSocket closed with code: %d. Clean: %s" % [code, code != -1])
		#set_process(false)
	pass
