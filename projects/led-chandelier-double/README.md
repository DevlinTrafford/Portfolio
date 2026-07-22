# Double-Tier LED Chandelier

A custom double-tier LED chandelier commissioned as a **permanent centrepiece** for for the club "Baby" (Sea Point, Cape Town). The fixture uses **WS2812** addressable strips arranged across two tiers, driven through
a **DMX-to-SPI decoder** allowing for straightforward integration into a venue's DMX lighting system. It was fully
modelled in **Onshape** and fabricated from CNC-milled wood and laser-cut perspex. Scope spanned the
design, budgeting, manufacturer coordination, task design and management of a small build/finishing team.

<table>
  <tr>
    <td align="center">
      <img src="./assets/images/led-chandelier-double_final-installation_01.jpg" height="450"><br>
      <b>Final Installation</b>
    </td>
    <td align="center">
      <img src="./assets/cad/led-chandelier-double_cad-exploded-view_01.png" height="450"><br>
      <b>Exploded CAD view</b>
    </td>
  </tr>
</table>




## Project Requirements Specification

- A permanent, feature-grade two-tier chandelier for a fixed venue install.
- DMX-controllable colour/animation via the house lighting console.
- A design resolved for CNC and laser cutting in wood and perspex.
- Managed within a defined budget and supplier chain.

## Tech Stack / Technologies Used

- **LEDs:** WS2812 addressable strips at 60 px/m, across two tiers.
- **Control:** DMX-to-SPI decoder (driven by the venue's separate DMX console).
- **CAD / fabrication:** Onshape; CNC-milled wood and laser-cut perspex.

## System Architecture

The venue's DMX console feeds a DMX-to-SPI decoder, which converts the DMX stream into the SPI protocol for the WS2812 strips. The pixels are laid out across the two tiers of a layered wood/perspex body that diffuses the output. Considerations around the development of a custom PCB with dedicated firmware was explored but using an off-the-shelf DMX-to-SPI decoder mitigated the risk of extended troubleshooting and kept the fixture an easily maintainable,
console-controllable lighting element within the venue's existing infrastructure.

<table>
  <tr>
    <td align="center">
      <img src="./assets/cad/led-chandelier-double_cad_01.png" height="450"><br>
      <b>CAD render</b>
    </td>
    <td align="center">
      <img src="./assets/cad/led-chandelier-double_technical-drawing_01.png" height="450"><br>
      <b>technical drawing</b>
    </td>
  </tr>
</table>

## Results & Performance

- Delivered and permanently installed as the central feature at the venue.
- Multiple colour/animation effects demonstrated (see [`assets/videos/`](assets/videos/)).

## Local Repository Structure

```
led-chandelier-double/
├── README.md
├── scripts/                  ← Onshape CAD link
└── assets/
    ├── cad/                  ← exploded view, technical drawing
    ├── images/               ← final installation, effects
    └── videos/               ← colour / strobe / chase effects
```
