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
| `loop()` | each time something on the gamepad changes |
| `onDisconnect()` | the gamepad is switched off or out of range: stop everything here |

`loop()` isn't called while a stick or button is held still. For anything timed,
or that goes on while a button is held, add a fourth function, `void tick()`. The
board calls it 32 times a second, with or without a gamepad, so stop what it moves
in `onDisconnect()` too.

A first try: a servo on SM0 that follows the left stick, and returns to its
centre when the gamepad is gone.

```
void setup() { setServo(0, 150); }

void loop() { setServo(0, 100 + getReport(0) * 100 / 255); }

void onDisconnect() { setServo(0, 150); }
```

`getReport(0)` is the left stick, 0 at the left and 255 at the right. A servo
takes 100 to 200, with 150 in the middle.

All the functions are in `inc/app.h`. The names of the gamepad's other bytes
and buttons are in the `app.h` of `01-Q36` and `02-Combo-Q34P`.
