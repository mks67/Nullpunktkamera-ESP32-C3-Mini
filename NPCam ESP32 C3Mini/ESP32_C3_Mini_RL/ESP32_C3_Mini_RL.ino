/* cpp
22.11.2026 M.Schmidt basierend auf Anton CNC Youtube
*/
#include <FastLED.h>
#include <WiFi.h> // Für ESP32-C3 angepasst

// Pin-Zuweisung optimiert für ESP32-C3 Mini (vermeidet kritische Strapping-Pins)
#define LED_PIN     1         // Datenpin für WS2812-Ring (GPIO1)
#define NUM_LEDS    12        // Anzahl LEDs im Ring
#define MAX_BRIGHTNESS 128    // Maximale Helligkeit auf 128 begrenzt
#define LED_TYPE    WS2812
#define COLOR_ORDER GRB
CRGB leds[NUM_LEDS];

// Encoder Pins für ESP32-C3 (Sichere GPIOs) zum Entprellen am Encoder je 22nF von CLK und DT nach GND einbauen!
#define ENCODER_CLK 3         // GPIO3
#define ENCODER_DT  4         // GPIO4
#define ENCODER_SW  5         // GPIO5

int pos = 0;                  // Position für Leucht-LED(s)
int mode = 0;                 // Modus 0 = Startmodus: Alle LEDs weiß
int currentBrightness = 80;   // Start-Helligkeit 80

void updateLeds() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  switch(mode) {
    case 0: // Alle LEDs weiß (Helligkeit wird im loop geregelt)
      fill_solid(leds, NUM_LEDS, CRGB::White);
      break;
    case 1: // Eine LED weiß
      leds[pos] = CRGB::White;
      break;
    case 2: // Zwei benachbarte LEDs weiß
      leds[pos] = CRGB::White;
      leds[(pos + 1) % NUM_LEDS] = CRGB::White;
      break;
    case 3: // Drei benachbarte LEDs weiß
      leds[pos] = CRGB::White;
      leds[(pos + 1) % NUM_LEDS] = CRGB::White;
      leds[(pos + 2) % NUM_LEDS] = CRGB::White;
      break;
  }
  FastLED.show();
}

void setup() {
  // Serial-Schnittstelle beim ESP32-C3 nutzt oft natives USB-CDC
  // Serial.begin(115200); 

  // Funkmodule beim ESP32-C3 energiesparend abschalten
  WiFi.mode(WIFI_OFF);
  delay(10); 

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(currentBrightness);

  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  pinMode(ENCODER_SW, INPUT_PULLUP);

  // Initialisierung des Startmodus
  mode = 0;                
  fill_solid(leds, NUM_LEDS, CRGB::White);  
  FastLED.show();          
  delay(10);               
  updateLeds();            
}

void loop() {
  static int lastClk = HIGH;
  static int lastSwState = HIGH;
  int newClk = digitalRead(ENCODER_CLK);
  int swState = digitalRead(ENCODER_SW);

  // Moduswechsel bei Tastendruck
  if (lastSwState == HIGH && swState == LOW) {
    mode = (mode + 1) % 4;
    updateLeds();
    delay(200); // Entprellung
  }
  lastSwState = swState;

  // Encoder-Auswertung je nach Modus
  switch(mode) {
    case 0: // Helligkeitsmodus
      if (lastClk != newClk && newClk == LOW) {
        if (digitalRead(ENCODER_DT) != newClk) {
          currentBrightness = min(currentBrightness + 5, MAX_BRIGHTNESS);
        } else {
          currentBrightness = max(currentBrightness - 5, 0);
        }
        FastLED.setBrightness(currentBrightness);
        updateLeds();
      }
      break;

    case 1: // Einzel-LED
    case 2: // Zwei benachbarte LEDs
    case 3: // Drei benachbarte LEDs
      if (lastClk != newClk && newClk == LOW) {
        if (digitalRead(ENCODER_DT) != newClk) {
          pos = (pos + 1) % NUM_LEDS;
        } else {
          pos = (pos - 1 + NUM_LEDS) % NUM_LEDS;
        }
        updateLeds();
      }
      break;
  }
  lastClk = newClk;
}
