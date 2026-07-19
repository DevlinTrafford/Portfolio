// AC Dimmer with DMX and Manual Strobe Control

// --- Pin allocation ---
const int MODE_SWITCH_PIN = 2;   // DMX mode (HIGH) vs Manual mode (LOW)
const int ZERO_CROSS_PIN  = 3;   // Must use pin 3 on Uno/Nano for the interrupt to work
const int BRIGHTNESS_POT  = A1;  // Main brightness knob
const int STROBE_SPEED_POT = A2; // Strobe speed knob

// Hook these pins to the Opto-Triacs
const int AC_PINS[4] = {6, 7, 8, 12}; 

// --- Dimmer Stuff ---
// Delay times (in microseconds) for each channel. 
// 8500 is completely off, 500 is fully on.
volatile int fireDelay[4] = {8500, 8500, 8500, 8500}; 
volatile bool zeroCrossFired[4] = {false, false, false, false};
volatile unsigned long zeroCrossTime = 0;

// --- DMX Stuff ---
volatile uint8_t dmxData[4];       // Holds our incoming 0-255 DMX values
volatile uint16_t dmxAddress = 1;  // What DMX address is this fixture set to?
enum { IDLE, BREAK, STARTADR }; 
volatile uint8_t dmxState = IDLE;

// --- Strobe Stuff ---
unsigned long lastFlashTime = 0;
// How long the strobe stays on per flash. 50ms gives a nice punchy effect.
const int FLASH_DURATION_MS = 50; 


void setup() {
  // Give things a half-second to wake up
  delay(500); 

  // We have to set up UART manually here so we don't fight with the 
  // standard Serial library over interrupts
  UBRR0H = 0;
  UBRR0L = 3; 
  UCSR0B = (1<<RXEN0) | (1<<RXCIE0);
  UCSR0C = (1<<USBS0) | (3<<UCSZ00);
  
  // Using the internal pull-up, so just wire your switch between pin 2 and ground
  pinMode(MODE_SWITCH_PIN, INPUT_PULLUP);

  // Setup the output pins and make sure the lights start turned off
  for(int ch = 0; ch < 4; ch++) {
    pinMode(AC_PINS[ch], OUTPUT);
    digitalWrite(AC_PINS[ch], LOW); 
  }

  // Watch for that zero-cross signal on Pin 3
  attachInterrupt(digitalPinToInterrupt(ZERO_CROSS_PIN), zeroCrossISR, FALLING);
}


// This fires every time the AC sine wave hits zero volts
void zeroCrossISR() {
  zeroCrossTime = micros();
  // Whatever you do, don't reset the DMX state in here, or it ruins the incoming DMX data!
  
  // Reset the fired flags for the new AC cycle
  for(int ch = 0; ch < 4; ch++) {
    zeroCrossFired[ch] = true;
  }
}


void loop() {
  // Read the toggle switch
  bool isDmxMode = (digitalRead(MODE_SWITCH_PIN) == HIGH);
  
  unsigned long currentMicros = micros();
  
  // We need to briefly pause interrupts to read the 32-bit time safely, 
  // otherwise it might get corrupted on an 8-bit Arduino.
  unsigned long safeZeroCrossTime;
  noInterrupts();
  safeZeroCrossTime = zeroCrossTime;
  interrupts();
  
  unsigned long timeSinceZeroCross = currentMicros - safeZeroCrossTime;

  // -------------------------------------------------------------
  // Step 1: Figure out how bright we should be (DMX vs Knobs)
  // -------------------------------------------------------------
  if(isDmxMode) {
    // DMX mode is active, so ignore the manual knobs
    for(int ch = 0; ch < 4; ch++){
      if (dmxData[ch] > 10) {
        // Translate the 0-255 DMX value into a microsecond delay
        fireDelay[ch] = map(dmxData[ch], 0, 255, 8000, 500);
      } else {
        fireDelay[ch] = 8500; // Basically zero, so keep it off
      }
    }
  } 
  else {
    // Manual mode. Strobe runs automatically based on the knobs.
    int brightVal = analogRead(BRIGHTNESS_POT);
    int speedVal = analogRead(STROBE_SPEED_POT);

    // If either knob is turned all the way down, just kill the lights.
    if(brightVal < 10 || speedVal < 10) {
      for(int ch = 0; ch < 4; ch++) {
        fireDelay[ch] = 8500; 
      }
    } 
    else {
      unsigned long currentMillis = millis();
      
      // Turn the speed knob reading into milliseconds. 
      // Roughly 750ms (slower) to 400ms (faster).
      int strobeInterval = map(speedVal, 10, 1023, 750, 400);

      // Time for the next flash?
      if (currentMillis - lastFlashTime >= strobeInterval) {
        lastFlashTime = currentMillis;
      }

      // If we are in the middle of a flash, turn the lights on
      if (currentMillis - lastFlashTime < FLASH_DURATION_MS) {
        int mappedDelay = map(brightVal, 10, 1023, 8000, 500); 
        for(int ch = 0; ch < 4; ch++) {
          fireDelay[ch] = mappedDelay; 
        }
      } else {
        // Waiting for the next flash, keep it dark.
        for(int ch = 0; ch < 4; ch++){
          fireDelay[ch] = 8500; 
        }
      }
    }
  }

  // -------------------------------------------------------------
  // Step 2: Actually fire the Triacs (Phase Control)
  // -------------------------------------------------------------
  for(int ch = 0; ch < 4; ch++) {
    // Only fire if the brightness is actually turned up, 
    // and we haven't already fired this cycle.
    if (zeroCrossFired[ch] && fireDelay[ch] <= 8000) {
      
      // If we've waited long enough for this brightness level, pulse the pin!
      if (timeSinceZeroCross > fireDelay[ch] && timeSinceZeroCross < (fireDelay[ch] + 50)){
        digitalWrite(AC_PINS[ch], HIGH); // Fire!
        delayMicroseconds(10);           // Hold it high just long enough to latch
        digitalWrite(AC_PINS[ch], LOW);  // Let go (it naturally stays on until the next zero crossing)
        
        zeroCrossFired[ch] = false;      // Flag it so we don't double-fire
      }
    }
  }
}


// This interrupt catches the raw DMX bytes as they come in on the RX pin
ISR(USART_RX_vect) {
  static uint16_t dmxCount = 0;
  uint8_t usartState = UCSR0A;    
  uint8_t dmxByte    = UDR0;          
  
  if (usartState & (1<<FE0)) { 
    // We hit a framing error, which means we found the DMX Break
    dmxState = BREAK;
    dmxCount = 0;
  }
  else if (dmxState == BREAK) {
    if (dmxByte == 0) {
      // Looks like a valid start code
      dmxState = STARTADR;  
      dmxCount = 1; // The next byte in will be channel 1
    } else {
      dmxState = IDLE; // Bad start code, go back to sleep
    }
  }
  else if (dmxState == STARTADR) {
    // Check if the current channel byte belongs to us
    if (dmxCount >= dmxAddress && dmxCount < (dmxAddress + 4)) {
      dmxData[dmxCount - dmxAddress] = dmxByte;        
    }
    
    dmxCount++;
    
    // If we've grabbed all 4 of our channels, stop listening to save CPU cycles
    if (dmxCount >= (dmxAddress + 4)){ 
      dmxState = IDLE;        
    }
  }
}