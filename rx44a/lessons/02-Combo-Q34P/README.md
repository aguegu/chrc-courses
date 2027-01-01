RX44A: a car from a ShanWan Q34P
===

A car with a servo to steer and one motor to drive, controlled by a Q34P, a
Bluetooth gamepad with two sticks and two triggers.

![The Q34P's sticks and buttons, and their names in the code](q34p.svg)

| Gamepad | What it does |
| - | - |
| left stick, left / right | steers: servo SM0 |
| RT | throttle: motor DM0 |
| LB, held | reverse |
| RB, held | brake |
| Y / A | a gear up / down: 12, 25, 50 or 100 % of the throttle |
| View / Menu | moves the steering's centre a little left / right |
| (link lost) | brakes, wheels straight |

The motor runs from the battery: on USB alone it doesn't turn. Try it first
with the wheels off the ground, or taken off: the program starts as soon as
it is flashed.

**Pairing:**

  1. Set the gamepad's switch to **D**, the Bluetooth mode the rx44a understands.
  2. The first time, switch it on with its **pair button**. The board's LED stops
     blinking and stays on: connected.
  3. After that, switch it on with **Home**. With the pair button it counts as a
     new gamepad, and the board ignores it.

**Another gamepad, or it no longer connects?** Click the board's boot button, then
switch the gamepad on with its pair button within 30 seconds. The board remembers
only the last one.

**To suit your car**, in `src/app.c`:

  * `SERVO_STEER_SWING`: how far the servo goes either side of its centre, in
    0.01 ms. `50` (1.0 to 2.0 ms) suits an ordinary servo. One made for more
    can take up to `80` (0.7 to 2.3 ms); too much, and it hums and gets hot.
  * `STEER_RATIO`: how much of that the stick uses, in percent. The rest is
    left for View and Menu.
  * `DRIVE_MAX`: the most throttle, `120` of 127, to spare the motor driver.
  * Steering the wrong way: change `150 +` to `150 -` in both `loop()` and
    `onDisconnect()`.
