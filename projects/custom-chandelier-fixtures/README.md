# Custom Chandelier Fixtures (Rugged Modular Series)

A production run of **ten** rugged, modular single-tier chandelier fixtures, commissioned by
"We Love Summer" for their Cabo Beach (V&A Waterfront, Cape Town) venue. The series was engineered for **repeated transport and
reinstallation**: layered plywood, bending plywood, and perspex assembled with countersunk bolts,
lit by **WS2812** addressable strips through a **DMX-to-SPI decoder**. Delivered as sole designer,
managing budget and suppliers and leading a five-person fabrication team to build all ten units on a
tight timeline.


<table>
  <tr>
    <td align="center">
      <img src="assets/cad/custom-chandelier-fixtures_cad-exploded-view_01.jpg" height="400" />
      <br />
    <td align="center">
      <img src="assets/cad/custom-chandelier-fixtures_cad-model_01.jpg" height="400" />
      <br />
  </tr>
</table>

## Project Requirements Specification

- **Ten identical units**, batch-produced to a tight deadline.
- **Ruggedness and modularity** for frequent rig/de-rig without damage.
- DMX-controllable addressable lighting.
- A design resolved for **CNC + laser** fabrication and repeatable bolt-together assembly.

## Tech Stack / Technologies Used

- **LEDs:** WS2812 addressable strips at 60 px/m.
- **Control:** DMX-to-SPI decoder.
- **Structure:** layered plywood / bending plywood / perspex, countersunk-bolt assembly.
- **CAD / fabrication:** Onshape; CNC and laser cutting.

<img src="assets/images/custom-chandelier-fixtures_test-assembly_01.png" alt="Finished stack" width="500">

## System Architecture

A DMX source drives the DMX-to-SPI decoder feeding the WS2812 strips in each fixture. Mechanically,
the design is **built for manufacture and reassembly**: parts are cut on CNC and laser, then bolted
together with countersunk fixings so a unit can be disassembled and rebuilt for transport without
compromising the structure. Standardising the design across all ten units was key to hitting the
production timeline.


<img src="assets/images/custom-chandelier-fixtures_final-construction-stack_01.png" alt="Finished stack" width="500">

## Results & Performance

- **Ten units** designed, fabricated, and delivered to the client venue on a tight schedule.
- Design-for-manufacture approach enabled batch production with a five-person team.
- Modular bolt-together construction validated for repeated transport and install.

## Local Repository Structure

```
custom-chandelier-fixtures/
├── README.md
├── scripts/                  ← Onshape/CAD exports
└── assets/
    ├── cad/                  ← model, exploded view, technical drawing
    └── images/               ← build stages, test assembly, finished stacks
```
