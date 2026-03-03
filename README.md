Idea progetto, Obiettivi iniziali:
1. training AI
2. Server centrale
3. mappa 3D
4. godot per mappa 3D

Componenti schede
1. scheda utente
2. ancore per gli angoli


tipi di comunicazione
1. painlessMesh per rete interna
2. tinyML o altro
3. SpringBoot/nodejs per server
4. Godot web

STEP
1. configurazione schede
2. ancora per la triangolazione
3. tiny lm nelle ancore per pulire il dato
4. configurazione automatica della rete mesh interna

prova


per la parte di LoRa e NimBle i file ini sono i seguenti:
[env:arduino_nano_esp32]
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
board = arduino_nano_esp32
framework = arduino
lib_deps = 
	adafruit/Adafruit GFX Library@^1.11.9
	adafruit/Adafruit SSD1306@^2.5.7
    https://github.com/UniCT-Internet-of-Things/IoTBoard-Library
    jgromes/RadioLib @ ^6.4.2
    h2zero/NimBLE-Arduino @ ^1.4.1
monitor_speed = 115200
board_build.f_cpu = 240000000L
board_build.memory_type = opi_qspi
upload_speed = 921600
board_build.flash_size = 16MB
build_flags = 
	-DARDUINO_USB_CDC_ON_BOOT=1
 	-DCONFIG_SPIRAM_CACHE_WORKAROUND
        -DCORE_DEBUG_LEVEL=1
        -DBOARD_HAS_PSRAM
	-DCONFIG_SPIRAM_USE=1
	-mfix-esp32-psram-cache-issue
        -mfix-esp32-psram-cache-strategy=memw
	-DLORA_ENABLED
	-DZIGBEE_ENABLED
	-DDISPLAY_ENABLED
	-DLEDS_ENABLED
