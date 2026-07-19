#include "HX711.h"
#include <SoftwareSerial.h>

const int LOADCELL_DOUT_PIN = 2;
const int LOADCELL_SCK_PIN = 3;
const int ESP_WAKE_PIN = 4;

// Set up SoftwareSerial to talk to the ESP32 (RX=5, TX=6)
SoftwareSerial espSerial(5, 6); 

HX711 scale;
const float CALIBRATION_FACTOR = -7050.0;
const float TRIGGER_WEIGHT_GRAMS = 500.0; 

void setup() {
  Serial.begin(115200);
  espSerial.begin(115200); // Must match the ESP32's baud rate
  
  pinMode(ESP_WAKE_PIN, OUTPUT);
  // KEEP THIS LOW. It is vital for the ESP32's GPIO 12 boot sequence!
  digitalWrite(ESP_WAKE_PIN, LOW); 

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(CALIBRATION_FACTOR);
  scale.tare(); 
}

void loop() {
  if (scale.is_ready()) {
    float current_weight = scale.get_units(5);
    
    if (current_weight > TRIGGER_WEIGHT_GRAMS) {
      // 1. Wake the ESP
      digitalWrite(ESP_WAKE_PIN, HIGH);
      
      // 2. Wait for the "READY" signal (with a 5-second timeout safeguard)
      bool espReady = false;
      unsigned long waitStart = millis();
      while (millis() - waitStart < 5000) {
        if (espSerial.available()) {
          String incoming = espSerial.readStringUntil('\n');
          incoming.trim();
          if (incoming == "READY") {
            espReady = true;
            break;
          }
        }
      }
      
      // 3. Send the data if the ESP woke up successfully
      if (espReady) {
        espSerial.print("WEIGHT:");
        espSerial.println(current_weight);
      }
      
      // 4. Wait for the bird to leave
      while (scale.get_units(3) > (TRIGGER_WEIGHT_GRAMS * 0.8)) {
        delay(1000);
      }
      
      // 5. Reset
      digitalWrite(ESP_WAKE_PIN, LOW);
      scale.tare(); 
    }
  }
  delay(100); 
}
