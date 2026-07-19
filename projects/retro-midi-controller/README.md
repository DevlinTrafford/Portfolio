# Retro MIDI Controller

A compact, hand-built **USB-MIDI** control surface based on an **Arduino**, using five
potentiometers and two switches as standard MIDI Control Change messages. Conceived for live-visual controller in **Resolume**, where its controls can be mapped
to any parameter. The build emphasised tight packaging: fitting the wiring and boards into a small
wooden enclosure demanded careful internal layout and soldering.


<img src="assets/images/retro-midi-controller_front_02.jpg" width="700" />

## Project Requirements Specification

- Present physical controls to a host as a **class-compliant USB-MIDI** device.
- Provide five continuous (pot) and two discrete (switch) controls.
- Map cleanly to standard MIDI Control Change numbers for use in any MIDI-aware software.
- Fit into a compact, hand-finished enclosure.

## Tech Stack / Technologies Used

- **Microcontroller:** Arduino.
- **Interface:** USB-MIDI.
- **Inputs:** five potentiometers, two switches.
- **Enclosure:** hand-crafted wooden housing.

## System Architecture

The Arduino samples the five potentiometers and two switches, scales and debounces the inputs, and
emits standard MIDI Control Change messages over USB to the host. The default control map is:

| Physical control | Arduino pin | MIDI CC | Function | Typical software behaviour |
|------------------|-------------|---------|----------|----------------------------|
| Potentiometer 1 | A0 | CC 7 | Volume | Master / track volume |
| Potentiometer 2 | A1 | CC 10 | Panning | Left–right in the stereo field |
| Potentiometer 3 | A2 | CC 11 | Expression | Secondary volume (swells / dynamics) |
| Potentiometer 4 | A3 | CC 74 | Brightness | Low-pass filter cutoff |
| Potentiometer 5 | A4 | CC 71 | Resonance | Filter Q / resonance |
| Switch 1 | D2 | CC 80 | General Purpose 5 | Generic toggle (e.g. effect on/off) |
| Switch 2 | D3 | CC 81 | General Purpose 6 | Generic toggle (e.g. mute / arm record) |

Because the output is standard MIDI CC, the same controller drives a DAW or, remapped, **Resolume**
for live visual control.




<table>
  <tr>
    <td align="center">
      <img src="assets/images/retro-midi-controller_front_01.jpg" height = "400"/>
      <br />
    <td align="center">
      <img src="assets/images/retro-midi-controller_side-profile_01.jpg" height = "400"/>
      <br />
  </tr>
</table>


## Results & Performance

- Working class-compliant USB-MIDI controller with the seven-control map above.
- Verified in a DAW context and repurposed for live visuals in Resolume.

## Local Repository Structure

```
retro-midi-controller/
├── README.md
├── scripts/                  ← Arduino USB-MIDI sketch
└── assets/images/            ← front views, side profile
```
