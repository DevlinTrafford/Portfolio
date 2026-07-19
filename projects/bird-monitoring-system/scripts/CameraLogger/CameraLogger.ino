#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"

// Standard pinout mapping for the AI-Thinker ESP32-CAM board
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// --- The Fixed Safe Pins ---
#define RXD2 13       // Connect to Arduino TX (via level shifter)
#define TXD2 4        // Connect to Arduino RX
#define WAKE_PIN 12   // Connect to Arduino Wake Pin

RTC_DATA_ATTR int pictureNumber = 0; 

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2); 
  
  // 1. Spin up the camera
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_UXGA; // Now safe to use because PSRAM is uninterrupted
  config.jpeg_quality = 10;
  config.fb_count = 2;

  if(esp_camera_init(&config) != ESP_OK) {
    goToSleep();
  }

  // 2. Mount the SD card in 1-BIT MODE (The 'true' parameter is the magic key)
  if(!SD_MMC.begin("/sdcard", true)){
    goToSleep();
  }

  // 3. Handshake: Tell the Arduino we are fully awake and ready
  Serial2.println("READY");

  // 4. Grab the weight reading from the Arduino
  String weightData = "UNKNOWN";
  unsigned long startTime = millis();
  
  // 3-second timeout for the Arduino to reply
  while (millis() - startTime < 3000) { 
    if (Serial2.available()) {
      String incoming = Serial2.readStringUntil('\n');
      if (incoming.startsWith("WEIGHT:")) {
        weightData = incoming.substring(7);
        weightData.trim();
        break;
      }
    }
  }

  // 5. Capture the photo to the frame buffer
  camera_fb_t * fb = esp_camera_fb_get();
  if(!fb) {
    goToSleep();
  }

  // 6. Write the JPEG out to the SD card
  pictureNumber++;
  String path = "/bird_" + String(pictureNumber) + ".jpg";
  fs::FS &fs = SD_MMC;
  File file = fs.open(path.c_str(), FILE_WRITE);
  if(file){
    file.write(fb->buf, fb->len);
  }
  file.close();
  esp_camera_fb_return(fb);

  // 7. Append the data to our log text file
  String logEntry = "Img: " + path + ", Weight: " + weightData + "g\n";
  File logFile = fs.open("/datalog.txt", FILE_APPEND);
  if(logFile){
    logFile.print(logEntry);
  }
  logFile.close();

  // 8. Job's done. Go back to sleep.
  goToSleep();
}

void loop() {}

void goToSleep() {
  // Set up ext0 wakeup on GPIO 12 
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_12, 1); 
  
  Serial.println("Going to deep sleep now");
  delay(100);
  esp_deep_sleep_start();
}
