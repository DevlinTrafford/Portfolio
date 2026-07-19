# Custom 3D-Printed Lantern

A mechanical design study in **CAD** and **3D printing**, focused on complex geometry, precise
tolerancing, and **Design-for-Assembly (DFA)**. Its defining feature is a set of **modular, swappable
wall panels** that can be exchanged without intrusive disassembly of the core structure. The project
is purely mechanical — it contains no electronics.

<p align="left">
  <a href="https://cad.onshape.com/documents/668f328b48b254a0bdf9bb92/w/42dfb60c72b9ccdb7bdcaf56/e/1d8d33a48d106c8be3814df2">
    <img src="assets/cad/3d-printed-lantern_cad-model_01.png" alt="3D Printed Lantern Exploded View" width="600"/>
  </a>
</p>


## Project Requirements Specification

- Explore and resolve **complex printable geometry**.
- Hold **tolerances** appropriate for parts that mate and slide together.
- Apply **Design-for-Assembly**: modular wall patterns that swap in and out without tools or
  destructive disassembly.
- Produce a fully **FDM-printable** multi-part assembly.
<p align="left">
  <a href="https://cad.onshape.com/documents/668f328b48b254a0bdf9bb92/w/42dfb60c72b9ccdb7bdcaf56/e/1d8d33a48d106c8be3814df2">
    <img src="assets/cad/3d-printed-lantern_cad-exploded-view_01.png" alt="3D Printed Lantern Exploded View" width="400"/>
  </a>
</p>

## Tech Stack / Technologies Used

- **CAD:** Onshape and Prusa Slicer.
- **Manufacturing:** FDM 3D printing.
- **Design method:** Design-for-Assembly / modular component design.

## System Architecture

The lantern is a multi-part printed assembly whose decorative wall panels are designed as
interchangeable modules: the core structure provides the mounting interface, and panels register into
it so they can be swapped without dismantling the frame. The engineering interest is entirely in the
mechanical design — tolerancing the mating features so parts assemble cleanly off the printer while
keeping the panel-swap interaction simple.

## Results & Performance
<p align="left">
  <a href="https://cad.onshape.com/documents/668f328b48b254a0bdf9bb92/w/42dfb60c72b9ccdb7bdcaf56/e/1d8d33a48d106c8be3814df2">
    <img src="assets/cad/3d-printed-lantern_model_01.png" alt="3D Printed Lantern Exploded View" width="400"/>
  </a>
</p>



- Fully resolved, print-ready modular assembly demonstrating the swappable-panel concept.

## Local Repository Structure

```
3d-printed-lantern/
├── README.md
├── scripts/                  ← CAD exports (STL files and link to Onshape)
└── assets/cad/               ← model and exploded views
```
