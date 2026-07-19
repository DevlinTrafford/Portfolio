# LED Jellyfish Installation

A festival installation of **six** wirelessly-controlled LED "jellyfish", each driven by an **ESP32**
serving a local Wi-Fi control interface over which colour and pattern can be set from a phone. The
light is produced by **WS2811** addressable strips arranged in a tentacle configuration. Deployed at
PANGEA 2022.


<table>
  <tr>
    <td align="center">
      <img src="assets/images/led-jellyfish_orange_01.png" height="500" />
      <br />
    <td align="center">
      <img src="assets/images/led-jellyfish_purple_01.png" height="500" />
      <br />
  </tr>
</table>


## Project Requirements Specification

- Build **multiple independent units** (six) sharing one design.
- Provide **wireless, phone-based** colour/pattern control per unit.
- Diffuse the LEDs into an organic, tentacle-like form suitable for a festival environment.
- Keep each unit self-contained on a single microcontroller.

## Tech Stack / Technologies Used

- **Microcontroller:** ESP32 (one per unit).
- **Wireless control:** local Wi-Fi network with a phone-facing interface (WLED).
- **LEDs:** WS2811 addressable strips in a tentacle layout.

## System Architecture

Each jellyfish is a standalone node: the ESP32 hosts a control interface on a local Wi-Fi network,
receives colour/pattern commands from a phone, and drives its WS2811 tentacle strips accordingly.
Because control is per-unit over Wi-Fi, the six jellyfish can be operated individually without any
wired control infrastructure — well suited to a distributed festival install.

## Results & Performance

- **Six units** built and deployed at PANGEA 2022.
- Per-unit wireless colour/pattern control demonstrated (see [`assets/videos/`](assets/videos/)).

## Local Repository Structure

```
led-jellyfish/
├── README.md
└── assets/videos/            ← colour demos (blue, orange, purple)
```
