# Custom DMX Stage Controller

A hand-built DMX512 lighting controller providing six potentiometers, each **assignable in firmware**
to any fixture or actuator channel for live, real-time manual control. The project was a foundational
exercise in implementing a communications protocol and its timing directly on a microcontroller.


<img src="assets/images/stage-controller_schematic_01.png" height="400" />


## Project Requirements Specification

- Generate a standards-compliant **DMX512** signal from a microcontroller.
- Provide six continuous manual controls for hands-on, real-time operation.
- Allow channel assignments to be **reconfigured in firmware** rather than fixed in hardware.
- Package the electronics into a self-contained enclosure.

## Tech Stack / Technologies Used

- **Microcontroller:** Arduino Mega.
- **Line driver:** MAX485 (RS-485) transceiver for the DMX512 physical layer.
- **User interface:** six potentiometers.
- **Custom circuitry and enclosure** (design and construction).

## System Architecture

The Arduino Mega samples the six potentiometers on its ADC and maps each to an operator-configurable
DMX channel. The firmware assembles the DMX512 frame and clocks it out through the MAX485, which
drives the balanced RS-485 bus to the fixtures. Because the pot-to-channel mapping lives in firmware,
the same hardware can be re-tasked to different rigs without rewiring. Meeting DMX's break, mark, and
slot timing on the MCU was the central engineering focus.



<img src="assets/images/custom-stage-controller_front_03.jpg" height="500" />


## Results & Performance

- Working six-channel DMX source with firmware-reconfigurable channel mapping.
- Demonstrated correct DMX512 framing and timing generated on the Arduino Mega via the MAX485.

## Local Repository Structure

```
custom-stage-controller/
├── README.md
├── scripts/                  ← controller firmware (DMX512 generation, pot mapping)
└── assets/images/            ← front and rear of the unit
```
