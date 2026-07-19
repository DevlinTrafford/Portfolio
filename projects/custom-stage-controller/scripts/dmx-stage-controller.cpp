/*
 * Custom DMX512 Stage Controller Firmware
 * Target: Arduino Mega
 * Description: Reads 6 potentiometers and maps them to assignable DMX channels.
 * Custom implementation of DMX Break and MAB timing.
 */

// --- DMX Channel Assignments ---
// Reassign these variables to map the pots to different DMX channels (1-512)
int fixture1 = 1;
int fixture2 = 2;
int fixture3 = 3;
int fixture4 = 4;
int fixture5 = 5;
int fixture6 = 6;

// Array to hold the DMX universe (Index 0 is Start Code, 1-512 are channels)
uint8_t dmxData[513];

// Input pin mappings
const int potPins[6] = {A0, A1, A2, A3, A4, A5};

// Pointers to easily iterate through the assigned fixture channels
int* fixtureAssignments[6] = {&fixture1, &fixture2, &fixture3, &fixture4, &fixture5, &fixture6};

// We use TX1 (Pin 18) to avoid interfering with the Mega's USB Serial on TX0 (Pin 1)
const int dmxTxPin = 18; 

void setup() {
  // Initialize DMX universe to 0
  for (int i = 0; i < 513; i++) {
    dmxData[i] = 0; 
  }
  
  // Start Serial1 for DMX transmission (250 kbps, 8 data bits, no parity, 2 stop bits)
  Serial1.begin(250000, SERIAL_8N2);
}

void loop() {
  // 1. Read potentiometers and map to DMX channels
  for (int i = 0; i < 6; i++) {
    // Read 10-bit ADC (0-1023) and scale to 8-bit DMX value (0-255)
    int potValue = analogRead(potPins[i]);
    uint8_t dmxValue = map(potValue, 0, 1023, 0, 255);
    
    // Retrieve the target channel for this potentiometer
    int targetChannel = *(fixtureAssignments[i]);
    
    // Write to the DMX array if the channel is within standard DMX bounds
    if (targetChannel >= 1 && targetChannel <= 512) {
      dmxData[targetChannel] = dmxValue;
    }
  }

  // 2. Transmit the DMX Packet
  transmitDMX();
}

void transmitDMX() {
  // Disable hardware serial to manually control the TX pin
  Serial1.end();
  
  // Set TX pin as output for manual bit-banging
  pinMode(dmxTxPin, OUTPUT);
  
  // --- BREAK CONDITION ---
  // Pull line LOW for at least 88µs (100µs is standard)
  digitalWrite(dmxTxPin, LOW);
  delayMicroseconds(100);
  
  // --- MARK AFTER BREAK (MAB) ---
  // Pull line HIGH for at least 8µs (12µs is standard)
  digitalWrite(dmxTxPin, HIGH);
  delayMicroseconds(12);
  
  // Re-enable hardware serial at DMX specifications
  Serial1.begin(250000, SERIAL_8N2);
  
  // Transmit Start Code (0) and 512 channels
  Serial1.write(dmxData, 513);
  
  // Block until the transmission is physically complete
  Serial1.flush(); 
}