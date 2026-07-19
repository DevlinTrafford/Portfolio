# Custom DMX AC Dimmer Pack

A four-channel mains-voltage dimmer pack that controls stage/architectural loads either from a DMX512
console or from an onboard interface. It decodes DMX over RS-485 with a **MAX485** into an **Arduino**,
which performs **TRIAC phase-control dimming** synchronised to mains zero-crossings, with
**opto-isolation** separating the low-voltage logic from the high-voltage stage. The project combines
embedded firmware, communications, and mixed low/high-voltage circuit design in one unit.

<table>
  <tr>
    <td align="center">
      <img src="assets/images/dmx-ac-dimmer-pack_01.jpg" height="500" />
      <br />
    <td align="center">
      <img src="assets/images/dmx-ac-dimmer-pack_internal-circuitry_01.jpg" height="500" />
      <br />
  </tr>
</table>


## Project Requirements Specification

- Dim **four independent mains channels**, rated **10 A per channel**.
- Accept control from either a **DMX512 console** or a standalone onboard interface.
- Maintain safe isolation between the control electronics and the mains stage.
- Package the mixed-voltage system in a custom 3D-printed enclosure.

## Tech Stack / Technologies Used

- **Microcontroller:** Arduino.
- **Comms:** DMX512 over RS-485, decoded via a MAX485 transceiver.
- **Dimming stage:** TRIAC phase control with zero-cross detection; **opto-isolator** between logic
  and AC to prevent mains contamination of the control side.
- **Onboard UI:** one switch and two potentiometers for standalone mode.
- **Enclosure:** 3D-modelled and 3D-printed.

## System Architecture

A zero-cross detector establishes the mains phase reference. On each half-cycle, an interrupt starts a
per-channel timer; when the firing delay derived from the channel's level elapses, the Arduino gates
the corresponding TRIAC, so conduction angle (and therefore brightness) tracks the commanded level.
Channel levels come either from the decoded DMX stream (MAX485 → Arduino) or from the onboard switch
and potentiometers. Opto-isolation keeps the microcontroller electrically separated from the AC stage.


## Results & Performance

- Working **four-channel** dimmer, **10 A/channel**, controllable over DMX or standalone.
- Began as a single-channel proof-of-concept and was scaled to four channels for live use.
- **Known limitation:** at four channels, transient dimming curves showed artifacts attributed to
  clock-cycle overhead in the zero-cross interrupt path — flagged for further investigation and a
  future timing/architecture refinement.

## Local Repository Structure

```
dmx-ac-dimmer-pack/
├── README.md
├── scripts/                  ← Arduino firmware 
└── assets/
    ├── images/               ← internal circuitry
```
