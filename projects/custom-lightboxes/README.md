# Custom LED Lightboxes

A set of three addressable-LED lightboxes built over several years, each pairing **WS2811** pixels
with an **Arduino** running the **FastLED** library to generate dynamic colour animations behind a
diffuser, housed in hand-built wooden enclosures. The three units share a common electronics and firmware approach.


<img src="./assets/images/custom-lightboxes_shelf-purple_01.jpg" width="700">

## Project Requirements Specification

- Drive addressable pixels with smooth, dynamic colour animations (chases, warps, solid fields).
- Keep the electronics low-voltage, and self-contained.
- Present the light through a diffuse front face inside a clean, hand-finished enclosure.
- Reuse one firmware/hardware pattern across multiple physical form factors.

## Tech Stack / Technologies Used

- **Controller:** Arduino.
- **LEDs:** WS2811 addressable pixels at 60 px/m.
- **Firmware:** FastLED animation library.
- **Power:** 5 V supply.
- **Enclosure:** hand-built wooden construction with a diffuser front.

## System Architecture

Each lightbox runs FastLED animation routines on the Arduino, streaming per-pixel colour data to a
WS2811 strip mounted behind a diffuser panel. Because all three units use the same WS2811 + Arduino +
FastLED stack on a 5 V rail, effects and code port directly between the different enclosures.

<img src="./assets/images/custom-lightboxes_small-purple_01.jpg" width="700">

<img src="./assets/images/custom-lightboxes_big-front_01.jpg" width="700">

## Results & Performance

- Three working units delivered across successive builds.
- Demonstrated effects include colour chases, colour warps, and solid-colour fields
  (see [`assets/videos/`](assets/videos/)).

## Local Repository Structure

```
custom-lightboxes/
├── README.md
├── scripts/                  ← Arduino / FastLED sketches
└── assets/
    ├── images/               ← the three units (Big, Shelf, Small)
    └── videos/               ← colour-chase / warp / swirl demos
```
