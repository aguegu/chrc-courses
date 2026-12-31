# rx44a: a Bluetooth remote control kit

For a coding agent (or a person) new to all of this: what the kit is, what
can be built with it, and what the code's comments don't say. The functions
themselves are described in each lesson's `inc/app.h`: read it before
writing code.

## The kit

Two parts:

- **A Bluetooth gamepad**, in a person's hands. The lessons use two by
  ShanWan: the **Q34P** (two sticks, two triggers, buttons) and the **Q36**
  (small: a D-pad and buttons, no sticks).
- **The rx44a**, a small board by **MeshMass**, inside the thing they
  control. It receives the gamepad and drives motors, servos, lights and
  sound.

They talk directly: no phone, Wi-Fi or internet. The program on the rx44a
decides what each stick and button does, and that is what these lessons are
about. The board's chip (a WCH CH592, a RISC-V microcontroller with
Bluetooth) is looked after by the firmware around the program; you don't
need its datasheet.

**MeshMass** began with 3D-printed models: designers were printing fine
excavators and tanks, and the remote controls they could buy drove them like
toys. So the motor drivers are on the board, sticks and triggers arrive as
proportional readings, and how a machine behaves is a short C program written
for that machine. The people using it are hobbyists, students, and parents
building something with their kids: many have never programmed. Explain in
plain words, and show the numbers they can change.

## What can be built

Anything a person moves, lights or sounds from a distance, often 3D-printed.
A vehicle is only one kind:

- **Things that drive:** a car with steering and gears, a dump truck (a
  motor to drive, one for the bed, a servo to steer), a tank on two tracks, a
  forklift, a loader, an excavator, a boat.
- **Things that move in place:** a tower crane, a robot arm, a gripper, a
  camera turned and tilted, a marble run's gates, a model railway's points.
- **LEGO sets that stand still, brought to life:** a windmill or a carousel
  that turns, a drawbridge or a door that opens, coloured lights in the
  windows, the sounds of a street, a station or a castle. Small motors and
  servos join the bricks with 3D-printed adapters.
- **Characters:** a puppet, an animal, a robot's face, with a mouth, eyes
  and ears on servos, and its own voice.
- **Games and shows:** a ball launcher, a claw machine, a stage with a
  curtain, lights and music, a diorama that comes alive.
- **Lessons:** a stick is a number, steering is an addition, a gear is a
  multiplication, and the result moves on the table.

What there is to build with:

| Part | How many | Good for |
|---|---|---|
| brushed DC motors (DM0 to DM3) | 4 | wheels, tracks, winches, fans, small pumps: speed and direction |
| hobby servos (SM0 to SM3) | 4 | steering, joints, doors, levers: a position |
| WS2812 / NeoPixel strip (RGB) | 1 | headlights, eyes, effects; it takes SM3's place |
| MY1690 MP3 module (MP3) | 1 | engines, voices, music, from numbered files |
| small OLED screen | 1 | the gamepad's state; drawn by the firmware, not by programs |

- **Motors:** small brushed ones for 3 to 7.4 V, such as N20, 130, 180 or
  370, with or without a gearbox, up to 2 A each. No separate speed
  controller is needed. One made for less than the battery's voltage needs
  its top speed held down in the program.
- **Servos:** 5 V ones, such as 9 g servos.
- **Battery:** a 2S lithium pack, 7.4 V (8.4 V full), and no other. The board
  doesn't charge it or measure it.

The gamepad isn't needed all the time: `tick()` runs without one, so a
program can also play a sequence by itself, or finish one a button started.

**Its limits.** Say so early if an idea needs one of these:

- A program has no sensor inputs: it can't tell distance, light, a line on
  the floor or how far a motor has turned.
- One gamepad at a time, within Bluetooth's range.
- Not for anything that carries people, or could hurt someone if the link is
  lost.

**Starting a project,** ask: what should it do, which gamepad, what is
connected to each motor and servo connector, and which way each should move.
Then the smallest first step: one motor or servo, tried, before the next.

## Safety: say this to the person

Most work is done with the battery connected: the motors run straight from
it, and don't turn on USB alone (servos do move on USB). USB and the battery
can be connected at the same time.

1. **Before a first try, or after any change to how it moves, make sure it
   can move freely and harm nothing.** Wheels off the ground, or taken off;
   an arm clear of faces and the table's edge. Keep fingers and hair away.
2. **A new program starts as soon as it is flashed**, and the gamepad may
   reconnect by itself: things can move at once. Say so before flashing.
3. **Start gently:** a motor at about 30 of 127, a servo near its centre
   (150; 100 to 200 suits an ordinary one). Beyond its end a servo hums and
   gets hot.
4. **Every program that moves something needs `onDisconnect()`.** Without
   it, motors keep their last speed when the gamepad switches off. Test it:
   gamepad off, all must be safe.
5. **To stop it:** the gamepad off, or the battery off.

## Easy to get wrong

- **`loop()` is not Arduino's.** It runs only when something on the gamepad
  changes. A stick or button held still sends nothing: anything timed, or
  "while the button is held", goes in `tick()`.
- **Never wait.** There is no `delay()`, and a long loop drops the gamepad.
  Return quickly, and count ticks.
- **`tick()` runs on after the link is lost**, and `getReport()` still gives
  the last report: have `onDisconnect()` set a flag that stops it.
- **`setMotor()` with 128 becomes -128, the brake.** The lessons stay within
  120, to spare the motor driver. A motor reversed at speed brakes by itself
  for about 0.15 s first.
- **The Q36 has no sticks**, and its triggers are only 0 or 255. Pressing its
  Home while playing switches it to media keys (a yellow light) and the
  program hears nothing; Home again goes back.
- **To show the person a button,** use the drawings with its name in the
  code: `01-Q36/q36.svg` and `02-Combo-Q34P/q34p.svg`.
- **`00-Blank`'s `app.h` doesn't name the gamepad's bytes and buttons.** Copy
  the names from `01-Q36`'s or `02-Combo-Q34P`'s. Another make of gamepad may
  order them differently: the screen's first two rows show the bytes live,
  so the person can press things and read out what changes.

## Building

A program is `src/` and `inc/`; the site adds the rest of the firmware (the
**scaffold**), which isn't in this workspace and doesn't need to be.

- Plain C (gnu99) with integers: no floating-point hardware, no `malloc`, no
  `printf`. Under 4 KB of variables in all, and no big arrays inside
  functions.
- Your own files: directly in `src/`, named `app_...` (`src/app_lights.c`).
  A `.c` file in a subfolder, or one named like the firmware's (`main.c`,
  `pad.c`, `gpio.c` ...), can be left out without a word.
- A build that succeeds hasn't been checked for much: read your code again.

## Pairing

1. The gamepad's mode switch on **D**.
2. The first time, switch it on with its **pair button**. The rx44a takes
   the first gamepad it hears and remembers it, also after a flash.
3. From then on, switch it on with **Home**. The pair button would make it a
   stranger again.
4. For another gamepad: click the board's boot button, then switch the new
   one on within 30 seconds.

## The lessons

| Lesson | What |
|---|---|
| `00-Blank` | empty functions: where to start your own |
| `01-Q36` | four motors from the Q36, two of them driving |
| `02-Combo-Q34P` | a car from the Q34P: steering, throttle, gears, brake, trim |

`01` and `02` are for different gamepads, not steps of one another. They are
vehicles, but the parts serve anything: a stick that sets a servo, a button
held to run a motor, a button that counts once per press.

**More machines to learn from:** an older MeshMass receiver, `rx4mx-ble`, has
lessons for a tank, a forklift, an excavator, a mine truck and a tracked
loader, at https://github.com/aguegu/chrc-courses/tree/main/rx4mx-ble/lessons
(READMEs in Chinese). Their `src/app.c` uses the same functions and gamepad
names, so the mixing carries over; keep the rx44a's own `app.h`, and check
which motor and servo connector does what.

## When it doesn't work

| What happens | Look at |
|---|---|
| USB doesn't show the board | a cable that carries data; then the row below |
| the new program hangs, the board is gone from USB | battery off and USB unplugged; hold the boot button, plug USB in, **keep holding for over 10 seconds**: it shows up as `bootdfu`. Flash a working program |
| the gamepad doesn't connect | its switch on D; Pairing, above |
| motors dead, servos fine | the battery |
| something moves the wrong way | negate a motor's value; mirror a servo's around 150 |
| a motor creeps with the stick released | a larger dead zone (`centered()` in `02-Combo-Q34P`) |
| something stops while a button is held | it's in `loop()`; move it to `tick()` |

A program has no console: the screen shows the gamepad and the link, not
your variables.
