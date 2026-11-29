# Design notes: belt-driven linear actuator

Compact belt-driven linear actuator built on an MGN9C rail, with 3D-printed mounts. This document records the design choices, the problems I ran into and how I solved (or plan to solve) them.

**Main components:** MGN9C rail and carriage, NEMA 17 stepper (StepperOnline 17HE12-1204S), TMC2209v2.0 driver, ESP32, 12 V supply, timing belt with motor pulley and 16 mm idler.

---

## 1. Why 3D printing

I chose 3D printing for the mounts because it is sturdy enough for this load, cheap, and accessible. The first set was printed in PLA, because I did not know my university offered other materials. For the next revision I will switch to **PETG**, which is tougher. Overheating or melting of the plastic is a possible concern, but it is not a realistic risk at these loads and temperatures.

Printing for the first time also taught me how much tolerances matter. The hardest part of the whole project was **aligning everything** (rail, motor, belt, idler) and working with tolerances for the first time.

---

## 2. Parts and revisions

### Base (v1)
- Holds the MGN9C rail, with screw holes to fix the rail down.
- **End stoppers on each side** stop the carriage from leaving the rail. I added them because the orange stoppers that came with the rail limited the range of motion (ROM) too much. Moving the stoppers to the sides of the base gave more ROM.
- The stoppers are also a safety net if my code fails. This proved useful: the motor sometimes drove the carriage past the real ROM and it hit the stoppers repeatedly.
- **One side of the base is lowered** so the belt has enough room to run comfortably.
- **Problem:** the base holes do not align well with the holes in the rail. The distance from the rail end to the first hole measured 3.75 to 4.75 mm, not the 7.5 mm I assumed.
- **Plan for v2:** realign the rail holes, make the stoppers thicker so I can run riskier tests safely, and reduce the amount of material.

### Carriage plate
Connects the belt to the MGN9C carriage.
- Four M3 holes screw it onto the carriage.
- Two square pockets hold the belt. I tie the belt into the pockets with zip ties, which keeps assembly simple.

### Idler mount
- **v1 (white):** holds the idler pulley that the belt wraps around. M5 holes carry the bolt and nut for the idler. Two holes at the bottom screw it to the base.
- **Problem:** the idler could not be tightened without stopping it from turning.
- **v2 (black):** added spacers so the bolt can be tight while the idler still turns freely, plus extra clearance.
- **Mistake:** the clearance holes in the idler mount were modeled at 2.6 mm instead of 3.5 mm. This will be corrected in v3.

### Motor mount
- **v1 (white):** four M3 holes for the stepper and two holes at the bottom to fix it to the base.
- **Problems:**
  - The screw holes were too low.
  - The print was incomplete because of a material shortage at the print lab.
  - The motor has a **2 mm circular boss** around the shaft. It pushed the motor, and so the shaft, further back, which misaligned the motor and idler mounts.
- **v2:** raised the platform and added recesses for the motor boss and for the pulley on the motor shaft.
- **Problems that remain:**
  - The circular recesses came out flattened in the print. I expected some of this, but the extra tolerance I added did not fix it.
  - The motor screw holes are still too low.
  - The motor shaft passes through a 6.5 mm through hole, which I made large so the shaft can spin comfortably. Because of the misalignment, I still had to cut the hole open a little during assembly.
- **Plan for v3:** adjust the hole height, add more clearance around the motor shaft hole, and find a way to print the mount so the holes lie flat and do not disturb the print.

---

## 3. Hole sizes and fasteners

| Use | Hole size | Reason |
|---|---|---|
| M3 clearance holes (motor mount, carriage plate) | 3.5 mm | Screw passes through comfortably |
| M3 holes in the base | 2.6 mm | Screw cuts its own thread in the plastic |
| M5 holes (idler mount) | 5.6 mm | Bolt and nut for the idler |
| Stepper motor shaft hole (motor mount, through hole) | 6.5 mm | Clearance so the shaft spins freely; more needed in v3 |

I wanted to model real threads at first, but that seemed too complicated. Since I knew I wanted screws, the simplest solution was to make the holes slightly small so the screws cut their own thread.

All parts have **fillets around the edges** to reduce elephant's foot on the print.

---

## 4. Problem log

| # | Problem | Cause | Fix |
|---|---|---|---|
| 1 | Not enough ROM with the stock stoppers | Orange stoppers sit inside the usable range | Custom stoppers on the sides of the base |
| 2 | Carriage hit the stoppers repeatedly | Motor drove it past the real ROM | Stoppers as a safety net; thicker stoppers planned for v2 |
| 3 | Belt needed more room | Belt path interfered with the base | Lowered one side of the base |
| 4 | Base holes do not match the rail holes | Measured spacing differed from my assumption | Realign in base v2 |
| 5 | Idler could not be tight and still turn | No spacing around the bolt | Spacers and extra clearance (idler mount v2) |
| 6 | Motor and idler misaligned | Motor's 2 mm boss pushed the shaft back | Raised platform and recesses (motor mount v2) |
| 7 | Print incomplete (motor mount v1) | Material shortage at the print lab | Reprinted in v2 |
| 8 | Boss recesses flattened in the print | Printing small circular recesses and the tolerance I gave was not enough | To solve in v3 |
| 9 | Motor screw holes too low | Modeling error | Fix in v3 |
| 10 | Idler mount clearance holes 2.6 mm | Design mistake | Change to 3.5 mm in v3 |
| 11 | Parts use more material than needed | First iteration was not optimized | Reduce material in the next revision |
| 12 | Shaft through hole too tight in the assembly | Misalignment between motor and mount | Cut the hole open a little by hand; add more clearance in v3 |

---

## 5. Lessons learned

- Alignment between the motor, belt and idler is the critical dimension, so small errors add up quickly.
- Measure the real parts before modeling them. The rail hole spacing and the motor boss were both different from what I assumed.
- Always include a mechanical safety stop in addition to the code.
- Better measuring tools (calipers) will reduce tolerance guesswork next time.

## 6. Next revision (v3 / base v2)

- Motor mount v3: raise the screw holes, fix the boss recesses, add more clearance to the shaft hole, print so the holes are flat.
- Idler mount v3: correct the clearance holes to 3.5 mm.
- Base v2: align the holes to the rail, thicker stoppers.
- Print in PETG and reduce material across all parts.
- Buy calipers for accurate measurements.
