# Custom Petal Fixtures (Rugged Modular Series)

A production run of **thirty** rugged, modular petal-shaped lighting fixtures. Like the chandelier
series, the fixtures are engineered for repeated transport and reinstallation — layered plywood and
perspex, CNC- and laser-cut, assembled with countersunk bolts — and lit by **WS2812** addressable
strips through a **DMX-to-SPI decoder**. Delivered by running the full design process end to end,
managing budget and suppliers, and leading a five-person fabrication team to build all thirty units
on a tight deadline.

<table>
  <tr>
    <td align="center">
      <img src="assets/images/custom-petal-fixtures_blue_red_01.png" height="400" />
      <br />
    <td align="center">
      <img src="assets/images/custom-petal-fixtures_blue_01.png" height="400" />
      <br />
  </tr>
</table>

## Project Requirements Specification

- **Thirty units** batch-produced to a tight deadline.
- **Ruggedness and modularity** for repeated rig/de-rig.
- Multiple size variants (small / medium / large) from one design language.
- DMX-controllable addressable lighting via bought-in decoder hardware.
- A design resolved for **CNC + laser** fabrication and repeatable assembly.

## Tech Stack / Technologies Used

- **LEDs:** WS2812 addressable strips at 60 px/m.
- **Control:** DMX-to-SPI decoder.
- **Structure:** layered plywood / perspex, countersunk-bolt assembly.
- **CAD / fabrication:** Onshape; CNC and laser cutting.

<table>
  <tr>
    <td align="center">
      <img src="assets/cad/custom-petal_cad-exploded-view_01.png" height="500" />
      <br />
    <td align="center">
      <img src="assets/cad/custom-petal-flower-config_cad_01.png" height="500" />
      <br />
  </tr>
</table>


## System Architecture

A DMX source drives the DMX-to-SPI decoder feeding the WS2812 strips in each petal body. The
mechanical design is the core of the work: a modular, bolt-together plywood/perspex structure that is
laser- and CNC-cut for repeatable production and can be disassembled for transport. Standardising the
design across thirty units — in several size variants — enabled batch fabrication by the team.


<table>
  <tr>
    <td align="center">
      <img src="assets/images/custom-petal-fixtures_medium-stack_01.jpg" height="500" />
      <br />
    <td align="center">
      <img src="assets/images/custom-petal-fixtures_small-stack_01.jpg" height="500" />
      <br />
  </tr>
</table>


## Results & Performance

- **Thirty units** designed, fabricated, and delivered within a month.
- Multiple size variants produced from a single modular design.
- Batch design-for-manufacture validated with a five-person fabrication team.

## Local Repository Structure

```
custom-petal-fixtures/
├── README.md
├── scripts/                  ← CAD exports (STL files and link to Onshape)
└── assets/
    ├── images/               ← size variants, stacks, LED connections
    └── videos/               ← chases, solid colours, finish details
```
