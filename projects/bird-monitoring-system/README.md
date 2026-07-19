# Autonomous Bird Monitoring System

A battery-powered, perch-mounted monitoring station built for a
design project to develop a non-invasive means of gathering critical weight data about the endangered **Southern Ground Hornbill**. When a bird lands, the system
records its **weight**, captures a **photograph**, and logs a **timestamp** to a removable SD card,
then returns to a low-power sleep state for unattended field operation. Designed and built with a three-person team; responsibilities here covered the power circuitry,
the weighing circuitry and calibration, and the camera subsystem as well as the embedded firmware to control these subsytems and handle data-logging.

![Completed system with enclosures](assets/images/bird-monitoring-system_final-product_01.jpg)

## Project Requirements Specification

- Autonomously capture **weight + image + time/date** on each perch landing.
- Run unattended on battery for extended periods (aggressive power budget).
- Store data to a **removable SD card** for periodic field retrieval.
- Survive outdoor deployment in a rugged, low-maintenance enclosure.
- Weigh a live, moving subject with usable accuracy.

## Tech Stack / Technologies Used

- **Microcontroller / imaging:** ESP32 with a camera module/Arduino Uno.
- **Weighing:** load cell conditioned by an **HX711** 24-bit ADC / amplifier.
- **Storage:** SD-card data logging (weight, timestamp, image).
- **Power:** battery supply with custom power-conditioning circuitry and low-power firmware.
- **Enclosure:** 3D-printed housing.

## System Architecture

The perch load cell, read through the HX711, provides the wake trigger: a landing event brings the
ESP32 out of sleep. On wake, the firmware reads the stabilised weight, captures an image from the
camera module, and appends the weight, timestamp, and image reference to the SD card, before
returning to low-power sleep. Duty-cycling the ESP32 and peripherals between events is what makes
long unattended operation on battery feasible.

![Internal circuitry](assets/images/bird-monitoring-system_internal-circuitry_01.jpg)
![System in 3D-printed housing](assets/images/bird-monitoring-system_full-system-housing_01.jpg)

## Results & Performance

- Fully **built and bench-tested** end to end (weigh → capture → log → sleep).
- Weighing implemented and calibrated on the HX711 signal chain.
- Low-power sleep / wake-on-landing behaviour implemented for efficient battery operation.
- Status: validated on the bench; not yet field-deployed.

## Local Repository Structure

```
bird-monitoring-system/
├── README.md
├── scripts/
│   ├── ScaleTrigger/
│   │   └── ScaleTrigger.ino        ← Arduino script - handles weight sensing and triggers event capture
│   └── CameraLogger/
│       └── CameraLogger.ino        ← ESP32 script - Handles photo capture and data logging
└── assets/images/            ← internal circuitry, housing, completed unit
```
