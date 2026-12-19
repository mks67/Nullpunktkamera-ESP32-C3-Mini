Hier ist der für den ESP32-C3 Mini (bzw. ESP32-C3 Super Mini / Lolin C3 Mini) optimierte Code.

Wichtige Besonderheiten beim ESP32-C3:

1. Bibliothek: ESP8266WiFi.h wurde durch die ESP32-Standardbibliothek WiFi.h ersetzt.
2. WLAN-Deaktivierung: Um auf der C3-Architektur das Funkmodul (Wi-Fi/Bluetooth) stromsparend abzuschalten, wird WiFi.mode(WIFI_OFF) genutzt. Der Befehl forceSleepBegin() existiert hier nicht.
3. GPIO-Pinmapping (Vorsicht bei Strapping-Pins): Der ESP32-C3 besitzt deutlich weniger Pins, und einige verhalten sich beim Booten kritisch (z.B. GPIO 8 und GPIO 9). Die gewählten Pins wurden so gelegt, dass sie absolut sicher sind und keine Boot-Schleifen auslösen:
	• LED_PIN: GPIO 1
	• ENCODER_CLK: GPIO 3
	• ENCODER_DT: GPIO 4
	• ENCODER_SW: GPIO 5

Hardwareseitig am Encoder jeweils einen Entprellkondensator mit je 22nF von CLK und DT des Encoder gegen GND einbauen !

Weitere Informationen
• 
Random Nerd Tutorials
Getting Started with the ESP32
LED | 1 × onboard LED (on GPIO8, active low) It supports the following peripheral interfaces: * Digital I/O. GPIO 1 | General-purp...
• 
Last Minute Engineers
ESP32-C3 Super Mini Pinout Reference
Must be held high during boot … priority pins. They are perfectly safe to use.
