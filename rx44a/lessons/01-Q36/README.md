RX44A: four motors from a ShanWan Q36
===

The Q36 is a small Bluetooth gamepad with no sticks, so its D-pad drives. This
suits a tracked vehicle, or any with a motor on each side.

![The Q36's buttons, and their names in the code](q36.svg)

| Gamepad | What it does |
| - | - |
| D-pad up / down | forward / back: motors DM0 (left) and DM1 (right) |
| D-pad left / right | turns on the spot |
| D-pad diagonals | turns while driving |
| Y / A, held | motor DM2 one way / the other |
| B / X, held | motor DM3 one way / the other |
| (link lost) | all four motors stop |

The motors run from the battery: on USB alone they don't turn. Try it first
with the wheels off the ground, or taken off: the program starts as soon as
it is flashed.

**Pairing:** the gamepad's switch on **D**; the first time, switch it on with
its pair button, later with Home.

**To change:** `DRIVE_SPEED`, `YA_SPEED` and `BX_SPEED` in `src/app.c` are the
speeds, up to 127. If DM2 or DM3 turns the wrong way, make its speed negative.
