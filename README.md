# Devlin Trafford — Engineering Portfolio

A collection of custom coding, embedded electronics, and mechanical projects spanning software development, DSP instrumentation, embedded lighting design, DMX/MDI show control, and mechanical dfa and design-for-manufacture. Each project is self-contained and documented by its own `README.md`.

## Repository layout
```
Portfolio/
├── README.md                     ← portfolio overview
├── projects/                     ← one self-contained folder per project
│   └── <project-slug>/
│       ├── README.md             ← project write-up
│       ├── scripts/              ← firmware / source code / CAD exports
│       └── assets/
│           ├── images/           ← photographs
│           ├── videos/           ← demo clips
│           └── cad/              ← CAD renders, drawings, exploded views
```

## Conventions

- **README-first.** Each project's `README.md` contains an overview of the project.
- **Asset naming.** All media follow `project-slug_descriptor_NN.ext` (lowercase, hyphenated, no
  spaces), so filenames are self-describing and sort predictably.
- **`scripts/`.** Reserved in every project for software, firmware, source, and CAD exports.

## Exception: thesis documentation

The [Flat-Face Algae Sensor](projects/flat-face-algae-sensor/) retains a `docs/` folder holding the
full 82-page undergraduate thesis, the summary presentation, and the CAD reference — primary
deliverables that sit outside the scope of a README.

## Projects

|  | Project | Domain | Core stack |
|---|---------|--------|-----------|
| | [Flat-Face Algae Sensor](projects/flat-face-algae-sensor/) | DSP | MATLab · Simulink · TI Delfino F28379D · Digitally implemented coherence detection · OPT101 |
| |[Crypto Market Data Telegram Bot](projects/crypto-telegram-bot/) | Software Engineering | Python · AsyncIO · SQLite · CoinGecko API · DexScreener API · GeckoTerminal API · Matplotlib · Pandas |
| | [Autonomous Bird Monitoring System](projects/bird-monitoring-system/) | Embedded Systems | Arduino · ESP32 · HX711 load cell · Data logging |
||  [Automated Custom Truck](projects/afrikaburn-tulpa-faces/) | Automation/Design-for-manufacture | Python · Art-Net · SPI decoders · Resolume|
|| [Custom LED Lightboxes](projects/custom-lightboxes/) | Addressable lighting | Arduino · WS2811 · FastLED |
|| [Custom DMX Stage Controller](projects/custom-stage-controller/) | Show control | C++/Arduino · MAX485 · DMX512 |
|| [Custom DMX AC Dimmer Pack](projects/dmx-ac-dimmer-pack/) | Mains power electronics | C++/Arduino · TRIAC phase control · DMX512 |
|| [Custom Kinetic Sculpture](projects/kinetic-sculpture/) | Mechatronics | Arduino · DC drive · WS2811 · CNC/3D print |
|| [Double-Tier LED Chandelier](projects/led-chandelier-double/) | Product design | WS2812 · DMX-to-SPI · Onshape · CNC/laser |
|| [Custom Chandelier Fixtures (×10)](projects/custom-chandelier-fixtures/) | Batch design-for-manufacture | WS2812 · DMX-to-SPI · CNC/laser |
|| [LED Jellyfish Installation](projects/led-jellyfish/) | Wireless embedded lighting | C++/Arduino · ESP32 · Wi-Fi · WS2811 |
|| [Custom Petal Fixtures (×30)](projects/custom-petal-fixtures/) | Batch design-for-manufacture | WS2812 · DMX-to-SPI · CNC/laser |
|| [Retro MIDI Controller](projects/retro-midi-controller/) | HID / MIDI | C++/Arduino · USB-MIDI |
|| [3D-Printed Lantern](projects/3d-printed-lantern/) | Mechanical design / DfA | Onshape · FDM printing |

