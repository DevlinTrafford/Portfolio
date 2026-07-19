# Custom Kinetic Sculpture

A motorised kinetic light installation built for the Smalltown Beat 2024 event, combining a
continuously **rotating front panel** with an **addressable-LED** system under unified microcontroller
control. This build covered the drive system, the LED system, and the control code.

![Front of the sculpture](assets/images/kinetic-sculpture_front_01.jpg)

## Project Requirements Specification

- Continuously rotate a patterned front panel with a compact, robust drivetrain.
- Illuminate the piece with programmable addressable-LED animation.
- Coordinate motion and lighting from a single controller.
- Fabricate mechanical parts suitable for an installation environment.

## Tech Stack / Technologies Used

- **Controller:** Arduino, driving both motion and lighting.
- **Drive:** low-power DC motor via an Arduino motor-driver module; motion transferred by a
  3D-printer timing belt.
- **LEDs:** WS2811 addressable pixels animated with FastLED.
- **Fabrication:** 3D-printed gearing/pulley and motor housing; CNC-cut patterned wooden panels;
  modelled in Onshape.

## System Architecture

The Arduino runs the motor control and the FastLED lighting routines together. The DC motor turns a
3D-printed pulley, and a timing belt transfers that motion to spin the CNC-cut front panel, while the
WS2811 array lights the rotating surface. Concentrating both subsystems on one controller keeps the
drive and the lighting synchronised.

![Drivetrain detail](assets/images/kinetic-sculpture_drive-train_01.jpg)
![Rear assembly](assets/images/kinetic-sculpture_back_01.jpg)

## Results & Performance

- Completed, working installation exhibited at Smalltown Beat 2024.
- Integrated motion + addressable lighting driven from a single Arduino.
- 3D-printed drivetrain and CNC panels validated in an installation setting.

## Local Repository Structure

```
kinetic-sculpture/
├── README.md
├── scripts/                  ← Onshape/CAD exports
└── assets/
    ├── images/               ← front, rear, drivetrain
    └── videos/               ← LED system running (pre-drivetrain)
```
