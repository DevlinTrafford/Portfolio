// LED Box Controller (1m x 0.5m)
// 180 total WS2811 LEDs @ 60/m
// 
// Physical layout of LEDs as they correspond tosides of the lightbox:
// Bottom (Long) : 0-59    (left -> right)
// Right (Short) : 60-89   (bottom -> top)
// Top (Long)    : 90-149  (right -> left)
// Left (Short)  : 150-179 (top -> bottom)
//
// Hookup: Data on Pin 6 (use a 330 ohm resistor or something close!), Button on Pin 2 to GND

#include <FastLED.h>

// config
#define DATA_PIN     6
#define BUTTON_PIN   2
#define LED_TYPE     WS2811
#define COLOR_ORDER  GRB    // change to RGB if colors look weird
#define NUM_LEDS     180
#define BRIGHTNESS   150    // keep this low if powering arduino from USB to avoid crashing

CRGB leds[NUM_LEDS];

int currentPattern = 0;
const int totalPatterns = 6;

// debounce vars
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; 

// global hue for shifting colors over time
uint8_t gHue = 0; 

void setup() {
  Serial.begin(115200);

  // internal pullup means we don't need a physical resistor for the button
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);
  
  FastLED.clear();
  FastLED.show();
}

void loop() {
  handleButton();

  // run whatever pattern is selected
  switch (currentPattern) {
    case 0: cometChase(); break;
    case 1: perimeterCyclone(); break;
    case 2: cornerPingPong(); break;
    case 3: mirrorCenterOut(); break;
    case 4: breathingSides(); break;
    case 5: neonMarquee(); break;
  }

  FastLED.show();

  // slowly shift the base color every 20ms
  EVERY_N_MILLISECONDS(20) { gHue++; }
}

void handleButton() {
  int reading = digitalRead(BUTTON_PIN);

  // reset timer if button state just changed (noise)
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // if it's actually pressed down
    if (reading == LOW) {
      currentPattern++;
      if (currentPattern >= totalPatterns) currentPattern = 0;
      
      // wipe the strip so old pixels don't get stuck
      FastLED.clear();
      
      // ugly hack to stop rapid-fire skipping if you hold it down
      while(digitalRead(BUTTON_PIN) == LOW) { delay(10); } 
    }
  }
  lastButtonState = reading;
}


// PATTERN 1: COMET CHASE
// Left side flashes, wave goes across top/bottom, right side flashes
void cometChase() {
  // dim everything a bit each frame to make trails
  fadeToBlackBy(leds, NUM_LEDS, 40); 
  
  // pos runs 0-80 (0-59 is the board, 60-80 is a ghost pause before repeating)
  static uint8_t pos = 0; 
  
  EVERY_N_MILLISECONDS(15) { 
    pos++;
    if (pos > 80) pos = 0;
  }

  if (pos == 0) {
    // flash left side
    for(int i = 150; i < 180; i++) leds[i] = CHSV(gHue, 200, 255);
  } 
  else if (pos > 0 && pos < 60) {
    // draw heads on top and bottom simultaneously
    leds[pos] = CHSV(gHue, 255, 255); 
    leds[149 - pos] = CHSV(gHue, 255, 255); 
  } 
  else if (pos == 60) {
    // flash right side
    for(int i = 60; i < 90; i++) leds[i] = CHSV(gHue + 128, 200, 255);
  }
}

// PATTERN 2: PERIMETER CYCLONE
// Just dumps a moving rainbow on the whole strip
void perimeterCyclone() {
  fill_rainbow(leds, NUM_LEDS, gHue, 7);
}

// PATTERN 3: CORNER PING-PONG
// Single dot bouncing back and forth across the whole length
void cornerPingPong() {
  fadeToBlackBy(leds, NUM_LEDS, 60); 
  
  // beatsin16 is magic, just gives us a bouncing sine wave
  uint16_t pos = beatsin16(15, 0, NUM_LEDS - 1);
  
  // swap colors based on which edge we're currently on
  uint8_t color;
  if (pos < 60) color = HUE_RED;             
  else if (pos < 90) color = HUE_BLUE;       
  else if (pos < 150) color = HUE_GREEN;     
  else color = HUE_PURPLE;                   

  leds[pos] = CHSV(color, 255, 255);
}

// PATTERN 4: MIRROR CENTER-OUT
// Starts middle of the long sides, crashes on the short sides
void mirrorCenterOut() {
  fadeToBlackBy(leds, NUM_LEDS, 50);
  
  static uint8_t offset = 0;
  
  EVERY_N_MILLISECONDS(20) {
    offset++;
    if (offset > 30) offset = 0; // 30 is half of the 60-pixel long side
  }

  int bottomCenter = 30;
  int topCenter = 120; 

  if (offset < 30) {
    // shoot outward
    leds[bottomCenter + offset] = CHSV(gHue, 255, 255);
    leds[bottomCenter - offset] = CHSV(gHue, 255, 255);
    leds[topCenter + offset] = CHSV(gHue, 255, 255);
    leds[topCenter - offset] = CHSV(gHue, 255, 255);
  } else if (offset == 30) {
    // crash! flash the short sides white
    for(int i = 60; i < 90; i++) leds[i] = CRGB::White;   
    for(int i = 150; i < 180; i++) leds[i] = CRGB::White; 
  }
}

// PATTERN 5: BREATHING SIDES
// Slow sine wave fading. Short sides do the exact opposite of long sides.
void breathingSides() {
  uint8_t breathLong = beatsin8(20, 50, 255); 
  uint8_t breathShort = 305 - breathLong; // invert the math for the short sides

  for(int i = 0; i < 60; i++) leds[i] = CHSV(HUE_AQUA, 255, breathLong);
  for(int i = 90; i < 150; i++) leds[i] = CHSV(HUE_AQUA, 255, breathLong);

  for(int i = 60; i < 90; i++) leds[i] = CHSV(HUE_PINK, 255, breathShort);
  for(int i = 150; i < 180; i++) leds[i] = CHSV(HUE_PINK, 255, breathShort);
}

// PATTERN 6: NEON MARQUEE
// Blocky lights stepping forward like an old movie theater sign
void neonMarquee() {
  FastLED.clear(); // rigid pattern, so clear it every frame
  
  uint8_t stepOffset = (millis() / 100) % 10; 
  
  for(int i = 0; i < NUM_LEDS; i++) {
    // 5 on, 5 off
    if ((i + stepOffset) % 10 < 5) {
      leds[i] = CHSV(gHue, 255, 255);
    }
  }
}