RX44A: a self-test, to find a broken part
===

Something doesn't move: is it the motor, its wire, the board's motor driver, the
battery, or the program? This program moves one connector at a time, over and over,
and needs no gamepad. **You are its eyes:** the board can't feel whether a motor
really turns.

⚠️ **Stop and take the battery off** if anything smells burnt, smokes, or gets too
hot to touch. Wheels off the ground, arms free to move, fingers away: the test
starts 5 seconds after it is flashed or switched on.

| Turn | Connector | What you should see |
| - | - | - |
| | (5 seconds) | nothing moves |
| 1 to 4 | DM0, DM1, DM2, DM3 | the motor turns one way, stops, turns the other way, stops |
| 5 to 8 | SM0, SM1, SM2, SM3 | the servo moves a little to one side, to the other, and back to the middle |
| 9 | the MP3 module | file 1 plays |

Each turn is 4 seconds, and then it starts again. Connect the battery: on USB alone
the motors don't turn.

## A motor doesn't turn

**Swap it.** With the battery off, plug a motor that works into the connector that
doesn't, and the silent motor into a connector that works. Run the test again.

| What you see | What is broken |
| - | - |
| the good motor turns there, the silent one still doesn't | the motor, or its wire |
| the good motor doesn't turn there either | **the board's motor driver** for that connector |
| it turns one way only, and a good motor there does the same | that driver, half of it |
| it turns while it isn't its turn | that driver: take the battery off |
| no motor turns, but the servos move | the battery: is it connected, charged, its plug in well? |
| nothing moves at all | the battery, or the board: ask it over USB, below |

With only one good motor, move it through all four connectors: each has its turn
within 41 seconds.

A broken driver can't be repaired by a program. The other three still work: move
the motor to a free connector and change its number in your program. Drivers break
from a motor that needs more than 2 A (or is blocked while it's on), a short in its
wires, or a battery other than 2S.

## A servo doesn't move

Swap it the same way. The good servo moves there: the other servo is broken. It
doesn't move there either: that connector. No servo moves: the board's 5 V. Check
that the plug is the right way round first: signal, +5V, GND.

## Testing one part, and the LED strip

In `src/app.c`, set `ONLY` to one connector to repeat just that one: `0` to `3` for
DM0 to DM3, `4` to `7` for SM0 to SM3, `8` for the sound.

For an LED strip, set `NEO_ON_SM3` to `1` in `inc/app.h`: it shows red, green, blue
and white, a second each.

## Asking the board

With the devkit, while the test runs (`AGENTS.md` explains the answers):

```
devkit ask AT+VERSION AT+RESETCAUSE AT+TASKS AT+MOTORS AT+SERVOS
```

If it answers, the chip, its USB and the program work. `AT+MOTORS` showing `3C` or
`C4` (60 or -60) for a connector whose motor stands still means the program did its
part, and the fault is after it: driver, wire, motor or battery.
