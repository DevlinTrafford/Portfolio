# Automated Custom Truck

A large-scale lighting installation for **Afrikaburn 2024**: two **3 m × 4.5 m** illuminated faces
mounted on a **modified flat-bed truck**. Each face is laser-cut from **12 mm aluminium** into 13 cross-sectional
panels holding 12 mm perspex inserts, with the geometry lined by a net total of **500 m of WS2811** addressable
LED. Content is media-server driven and runs **unmanned** via a Python scheduler, with manual override
from an iPad pushing OSC commands. Delivered as **Head Lighting Designer and Fabrication Manager**, directing a team of
5–10 across build sequencing, workflow, and procurement.

![Tulpa Faces installation](assets/images/desert_deployment-01.png)


## Project Requirements Specification

- Two large (3 m × 4.5 m) illuminated faces built to be **structurally robust on a moving vehicle**.
- **Signal integrity** maintained over ~500 m of addressable LED on a vibrating platform.
- **Unmanned operation** with a scheduled show, plus a manual override path.
- Fabrication and delivery coordinated across a multi-person team, on budget.

<table>
  <tr>
    <td align="center">
      <img src="assets/images/cad-front-profile-01.png" height="500" />
      <br />
    <td align="center">
      <img src="assets/images/cad-side-profile-01.png" height="500" />
      <br />
  </tr>
</table>

## Tech Stack / Technologies Used

- **LEDs:** ~500 m WS2811 addressable strip.
- **Signal chain:** Resolume media server → **Art-Net** → **Art-Net-to-SPI decoders** → WS2811;
  custom 4-pin power/data cabling.
- **Automation:** Python-based scheduler for unmanned playback.
- **Manual control:** TouchOSC on an iPad.
- **Structure:** laser-cut 12 mm aluminium (13 cross-sectional panels per face) with 12 mm perspex
  inserts.


## System Architecture

Resolume generates the visuals and outputs them as **Art-Net** over the network. Art-Net-to-SPI
decoders convert that data into SPI, distributing it
across the ~500 m of LED lining the two aluminium/perspex faces. A **Python scheduler** sequences the
show for unmanned operation, while an operator can take manual control at any time via **TouchOSC**
on an iPad. The aluminium construction and custom 4-pin cabling were chosen specifically to hold up —
mechanically and electrically — to continuous motion on the truck.

## Results & Performance

- Two 3 m × 4.5 m faces built and run at **Afrikaburn 2024** on a moving vehicle.
- ~500 m of WS2811 driven reliably via Art-Net → SPI, engineered for a mobile platform.
- Unmanned scheduled playback with live TouchOSC override delivered in the field.

## Local Repository Structure

```
afrikaburn-tulpa-faces/
├── README.md
├── scripts/                  ← Python scheduler, .stl file
└── assets/videos/            ← colour-effect clips (purple/orange, turquoise)
└── assets/images/            ← deployment photos/CAD renders (purple/orange, turquoise)
```
