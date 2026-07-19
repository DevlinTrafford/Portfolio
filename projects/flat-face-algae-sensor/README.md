# Flat-Face Algae Sensor

A low-cost, submersible optical instrument that measures chlorophyll **fluorescence** and optical
**back-scatter** for in-situ monitoring of algae concentration, with a focus on early detection of
harmful algal blooms. Developed as a final-year BSc Mechatronic Engineering thesis at the University
of Cape Town (Department of Electrical Engineering, 2023; supervisor Dr. Fred Nicolls). The core of
the design is a **software lock-in amplifier** that recovers weak, modulated optical signals from a
noisy ambient-light background.

![Final device design](assets/cad/flat-face-algae-sensor_final-design_01.png)

## Project Requirements Specification

- Detect low chlorophyll concentrations in water via fluorescence and back-scatter.
- Operate **in situ** and **submerged** (waterproof to ~1 m), with a flat optical face to simplify
  the water interface and reduce fouling.
- Reject ambient light and electrical noise well enough to resolve a weak return signal.
- Be validated against a research-grade reference instrument.
- Be buildable at low cost from accessible components.

## Tech Stack / Technologies Used

- **Control / DSP:** Texas Instruments **Delfino F28379D LaunchPad XL** (TMS320F28379D, 200 MHz C2000).
- **Signal processing:** **Simulink**-implemented software lock-in amplifier (final modulation
  frequency 2 kHz).
- **Photodetection:** **OPT101** monolithic photodiode-plus-transimpedance amplifier.
- **Excitation:** Kingbright **645 nm** (L-53SURCK, red) and **460 nm** (L-7113QBC-D, blue) LEDs,
  driven by a voltage-controlled current source (VCCS).
- **Analogue conditioning:** Sallen-Key filtering and gain staging into the LaunchPad ADC.
- **Optics:** hand-cut and polished **polycarbonate** light guides; LEE 285 orange long-pass filters.
- **Mechanical:** **Onshape** CAD; machined acetal base, perspex keeper, glass window, O-ring
  sealing and cable gland; 3D printing and laser cutting.


![Full assembly](assets/cad/flat-face-algae-sensor_drawing-full-assembly_01.png)


## System Architecture

The excitation LEDs are current-driven by a VCCS and **intensity-modulated** at a fixed reference
frequency. Light passes through polycarbonate guides and a glass window into the water sample; the
returned fluorescence / back-scatter is collected by the OPT101, conditioned through gain and
Sallen-Key filtering, and sampled by the F28379D ADC. The **Simulink lock-in amplifier** multiplies
the sampled signal by the reference and low-pass filters the product, extracting only the component
coherent with the modulation and rejecting ambient light and broadband noise. An angled (37.7°)
optical face refracts the beam ~45° into the water, improving coupling.

![Full assembly](assets/cad/flat-face-algae-sensor_full-assembly_01.png)
![Exploded CAD view](assets/cad/flat-face-algae-sensor_cad-exploded_01.png)

## Results & Performance

- **Calibration R² = 0.9932** against a Wetlabs BB3 reference sensor (CSIR).
- Resolved chlorophyll changes down to **~10 µg/l** (extract).
- **Waterproof to ~1 m** depth.
- Angled light-guide face measured **~13.8 %** transmission gain (red channel).
- **Total purchased-parts cost: R1271.03**, meeting the low-cost objective.

## Local Repository Structure

```
flat-face-algae-sensor/
├── README.md
├── docs/                     ← full thesis
│   ├── flat-face-algae-sensor_thesis-report.pdf
├── scripts/                  ← CAD link and firmware
└── assets/cad/               ← renders, exploded views, assembly drawing
```

The full engineering write-up, methodology, and results are in
[`docs/`](docs/flat-face-algae-sensor_thesis-report.pdf).
