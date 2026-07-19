/*
  Custom MIDI Controller v1
  Board: Arduino Uno
  Hardware: 5 pots, 2 latching switches (using external pullups)
  Note: Needs Hairless MIDI-to-Serial bridge to talk to a DAW
*/

#include <MIDI.h>

// spin up the MIDI lib on the default serial port
MIDI_CREATE_DEFAULT_INSTANCE();

// ==========================================
// 1. HARDWARE CONFIG
// ==========================================

// Pot settings
const int NUM_POTS = 5;
const int POT_PINS[NUM_POTS] = {A0, A1, A2, A3, A4};
const int POT_CC[NUM_POTS]   = {7, 10, 11, 74, 71}; 
// keeping track of previous vals to stop the crazy jittering from cheap pots
int lastPotValues[NUM_POTS]  = {-1, -1, -1, -1, -1}; 

// Switch stuff
const int NUM_SWITCHES = 2;
const int SWITCH_PINS[NUM_SWITCHES] = {2, 3};
const int SWITCH_CC[NUM_SWITCHES]   = {80, 81};
// default to HIGH cause of the external pull-ups we wired up
int lastSwitchStates[NUM_SWITCHES]  = {HIGH, HIGH}; 

// debounce timers so the switches don't trigger 50 times when pressed once lol
unsigned long lastDebounceTime[NUM_SWITCHES] = {0, 0};
const unsigned long debounceDelay = 50; // 50ms is usually fine for these physical switches

// MIDI Chan
const int MIDI_CHAN = 1;

// ==========================================
// 2. SETUP
// ==========================================
void setup() {
  // boot the midi lib
  MIDI.begin(MIDI_CHANNEL_OMNI);
  
  // SUPER IMPORTANT FOR UNO: change the baud rate to 115200. 
  // Hairless MIDI really needs this to read the serial data fast enough without choking
  Serial.begin(115200);

  // setup switch pins as standard INPUT (we have external resisters doing the pullup work)
  for (int i = 0; i < NUM_SWITCHES; i++) {
    pinMode(SWITCH_PINS[i], INPUT);
  }
}

// ==========================================
// 3. MAIN LOOP
// ==========================================
void loop() {
  // just constantly checking the hardware in a loop
  processPots();
  processSwitches();
}

// ==========================================
// 4. FUNCTIONS
// ==========================================

void processPots() {
  for (int i = 0; i < NUM_POTS; i++) {
    // grab the raw 10-bit analog value (0 - 1023)
    int rawValue = analogRead(POT_PINS[i]);
    
    // map analog read (0-1023) to midi (0-127). 
    // Bitshifting right by 3 is way faster for the processor than dividing by 8
    // kinda hacky but it works flawlessly
    int midiValue = rawValue >> 3; 
    
    // only send a msg if the value actually changed so we dont flood the serial port
    if (midiValue != lastPotValues[i]) {
      MIDI.sendControlChange(POT_CC[i], midiValue, MIDI_CHAN);
      // save the new value so we can check against it next time
      lastPotValues[i] = midiValue; 
    }
  }
}

void processSwitches() {
  for (int i = 0; i < NUM_SWITCHES; i++) {
    // read the physical pin state right now
    int currentState = digitalRead(SWITCH_PINS[i]);
    
    // did the state change? (did someone flip the switch)
    if (currentState != lastSwitchStates[i]) {
      // reset the debounce timer cause we just noticed a change
      lastDebounceTime[i] = millis();
    }

    // only do something if enoug time passed since the last bounce
    if ((millis() - lastDebounceTime[i]) > debounceDelay) {
      
      // only care if the state is actully different now
      if (currentState != lastSwitchStates[i]) {
        
        // switch connects to gnd, so LOW means its ON
        if (currentState == LOW) {
          // 127 = full on in midi land
          MIDI.sendControlChange(SWITCH_CC[i], 127, MIDI_CHAN); 
        } 
        // back to pullup = OFF
        else {
          // 0 = off
          MIDI.sendControlChange(SWITCH_CC[i], 0, MIDI_CHAN);   
        }
        
        // save state for next loop so we dont re-trigger
        lastSwitchStates[i] = currentState;
      }
    }
  }
}
