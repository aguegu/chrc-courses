RX44A: a blank program
===

The rx44a makes things remote controlled: a car, a crane, a robot arm, a puppet.
It connects to a Bluetooth gamepad, such as the ShanWan Q34P, and drives up to
four motors and four servos, with lights and sound if you like. Your program
decides which stick or button does what.

⚠️ **A program starts as soon as it is flashed.** Try new ones where nothing can
drive off or hit anything: wheels off the ground, or taken off.

This lesson is empty, a place to start your own. The board calls these three
functions in `src/app.c`:

| Function | When |
| - | - |
| `setup()` | once, at power-on |
| `loop()` | 50 times a second, with a gamepad or without |
| `onDisconnect()` | once, when the gamepad is switched off or out of range |

When the gamepad is gone, its sticks read as centred and its buttons as not
pressed, so what follows them in `loop()` stops by itself. `onDisconnect()` is for
the rest: ending a sequence, or a speed you keep in a variable.

A first try: a servo on SM0 that follows the left stick, and returns to its
centre when the gamepad is gone.

```
void loop() { setServo(0, 100 + getReport(0) * 100 / 255); }
```

`getReport(0)` is the left stick, 0 at the left and 255 at the right. A servo
takes 100 to 200, with 150 in the middle.

All the functions are in `inc/app.h`. The names of the gamepad's other bytes
and buttons are in the `app.h` of `01-Q36` and `02-Combo-Q34P`.
