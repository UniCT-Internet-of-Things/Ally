extends Node3D

var websocket_url = "://localhost:8443/ws/updates"
var wssSocket = "wss" + websocket_url
var wsSocket = "ws" + websocket_url
var socket = WebSocketPeer.new()
var roomManagerRef

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	roomManagerRef = $"room manager"
	
	var url = wssSocket
	if OS.get_name() == "Web":
		var is_https = JavaScriptBridge.eval("window.location.protocol === 'https:';")
		var hostname: String = JavaScriptBridge.eval("window.location.hostname")
		websocket_url = "://" + hostname + ":8443/ws/updates"
		wssSocket = "wss" + websocket_url
		wsSocket = "ws" + websocket_url
		url = wssSocket if is_https else wsSocket
	
	var err = socket.connect_to_url(url)
	if err == OK:
		print("Connecting to %s..." % url)
		await get_tree().create_timer(2).timeout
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
				roomManagerRef.readJsonMessage(packet_text)
			else:
				print("< Got binary data from server: %d bytes" % packet.size())

	elif state == WebSocketPeer.STATE_CLOSING:
		pass

	elif state == WebSocketPeer.STATE_CLOSED:
		var code = socket.get_close_code()
		print("WebSocket closed with code: %d. Clean: %s" % [code, code != -1])
		#set_process(false)
	pass
