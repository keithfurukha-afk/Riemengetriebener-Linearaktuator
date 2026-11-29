# Riemengetriebener-Linearaktuator
 

> Konstruktion und Entwicklung eines riemengetriebenen Linearaktuators mit 3D-gedruckten Bauteilen, ESP32 und manueller sowie automatisierter Schrittmotorsteuerung.

## Demonstration

<div align="center">
<table>
<tr>
<th align="center">Automatic Motion</th>
<th align="center">Manual Jog Control</th>
</tr>
<tr>
<td align="center"><img src="Docs/images/demo_motionTest.gif" width="300"></td>
<td align="center"><img src="Docs/images/demo_manualJog.gif" width="300"></td>
</tr>
</table>
</div>


## Assembled Linear Actuator

The assembled linear actuator features custom-designed 
3D-printed components, an MGN9 linear guide and a 
NEMA 17 stepper motor with a GT2 belt drive.

<p align="center">
  <img src="Docs/images/Assembly.png" width="600">
</p>


## Overview

A compact linear actuator: a carriage on an MGN9C rail, pulled by a GT2 timing belt, driven by a NEMA 17 stepper motor through a TMC2209 driver and controlled by an ESP32. The base, carriage plate, idler mount and motor mount are 3D printed.

The project covers the full chain from mechanical design (CAD, tolerances for 3D printing) through electronics (stepper driver, wiring) to firmware (manual and automatic control).

## Status

Working prototype (v0.1). Both firmware modes run on the hardware. The mounts are on their second iteration, and a third is planned (see [Next steps](#next-steps)).

## Specifications

| Parameter | Value |
|---|---|
| Rail | MGN9C, 150 mm long |
| Theoretical Usable travel | 120.5 mm |
| Motor | NEMA 17, StepperOnline 17HE12-1204S, 1.2 A per phase |
| Driver | TMC2209 V2.0 |
| Controller | ESP32 dev board (USB-C) |
| Supply voltage | 12 V, 5 A |
| Belt and pulley | GT2 belt (2 mm pitch), 20-tooth drive pulley: 40 mm of travel per motor revolution |
| Max speed | Reliable up to 100,000 steps/s² acceleration (about 22,000 steps/s peak over the full travel), see [speed test](Tests/SpeedTest/README.md) |
| Printed parts material | PLA (PETG planned) |
| Parts cost | about 74 EUR for the items with known prices, see [BOM](bom/bom.csv) |

## Features

- **Manual jog:** move the carriage with push buttons (`Firmware/ManualJog`).
- **Automatic motion test:** repeated back-and-forth movement (`Firmware/MotionTest`).
- **Mechanical end stoppers** on the base as a safety net if the code drives the carriage too far.
- **Speed test:** finds the speed limit of the actuator, see [`Tests/SpeedTest`](Tests/SpeedTest/README.md).

## Repository structure

```
.
├── CAD/        STL files for each part and the assembly (STEP)
├── Docs/             design notes and images
├── Electronics/      wiring diagrams for both firmware modes
├── Firmware/
│   ├── MotionTest/
│   └── ManualJog/
├── Tests/            speed test: data, scripts and results
├── bom/              bill of materials (bom.csv)
├── drawings/         technical drawings (PDF)
└── README.md
```

## Hardware

- The full parts list with links and prices is in [`bom/bom.csv`](bom/bom.csv).
- Wiring diagrams are in [`Electronics/`](Electronics/).
- Technical drawings of the printed parts are in [`drawings/`](drawings/): [Base v1](drawings/LA-001_Base_v1.pdf), [Idler mount v2](drawings/LA-002_IdlerMount_v2.pdf), [Motor mount v2](drawings/LA-003_MotorMount_v2.pdf), [Mounting plate v1](drawings/LA-004_MountingPlate_v1.pdf).
- Pin assignments: DIR_PIN = 19; STEP_PIN = 18;

## Getting started

1. Print the parts from `CAD/` (see [design notes](Docs/design-notes.md) for hole sizes and tolerances).
2. Assemble the rail, base, motor mount, idler mount and carriage plate. The belt is fastened to the carriage plate with zip ties.
3. Wire the ESP32, TMC2209, motor and 12 V supply as shown in `Electronics/`. Put a 100 uF capacitor across the driver's motor supply pins.
4. Open the sketch you want in the Arduino IDE (`Firmware/MotionTest/MotionTest.ino` or `Firmware/ManualJog/ManualJog.ino`), select your ESP32 board and upload.

**Safety:** wire everything with the 12 V supply unplugged, plug it in last and unplug it first, and never connect or disconnect the motor while the supply is on.

## Design iterations

| Part | Versions | Main change |
|---|---|---|
| Base | v1 | Custom end stoppers for more travel, lowered side for the belt. Rail holes need realigning for v2. |
| Carriage plate | v1 | Belt tied into two pockets with zip ties. |
| Idler mount | [v1](Docs/images/IdlerMount.png), v2 | v2 added spacers so the idler can be tight and still turn. |
| Motor mount | [v1](Docs/images/MotorMount.png), v2 | v2 raised the platform and added recesses for the motor boss and pulley. |

The full list of problems and how I solved them is in [`Docs/design-notes.md`](Docs/design-notes.md).
I forgot to save v1 of the Idler mount and Motor mount, so only v2 of both is provided.

## Next steps

- Motor mount v3: raise the screw holes, fix the boss recesses, add shaft clearance and print the holes flat.
- Idler mount v3: correct the clearance holes to 3.5 mm.
- Base v2: align the holes with the rail, make the stoppers thicker.
- Reprint in PETG and reduce material use.
- Measure travel, load and repeatability and fill in the rest of the specification table.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
