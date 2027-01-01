#include "app.h"

// A self-test, to find a broken part: each connector has its turn, one at a
// time, over and over, no gamepad needed.
//   5 s      nothing moves: hands away
//   DM0-DM3  4 s each: 1.5 s one way, a stop, 1.5 s the other way, a stop
//   SM0-SM3  4 s each: 1.2 ms, 1.8 ms, back to the middle
//   sound    4 s: the MP3 module's file 1
// With NEO_ON_SM3 1 (inc/app.h) the strip shows red, green, blue and white in
// turn all along, and SM3's turn passes with nothing moving.

// one connector over and over, or ALL: 0-3 DM0-DM3, 4-7 SM0-SM3, 8 the sound
#define ALL 0xFF
#define ONLY ALL

#define SPEED 60       // the motors', of 127
#define SERVO_MID 150  // 1.5 ms
#define SERVO_SWING 30 // 0.3 ms either side, well within an ordinary servo's
#define VOLUME 20      // of 30

#define SECOND 50 // loop() calls
#define WAIT (5 * SECOND)
#define TURN (4 * SECOND)

#define SERVOS 4 // the turns: motors from 0, servos from 4, then the sound
#define SOUND 8
#define TURNS 9

#define PIXELS 16

static int8_t motorAt(uint16_t at) { // `at`: calls into the turn
  if (at < 75)
    return SPEED;
  if (at >= 100 && at < 175)
    return -SPEED;
  return 0;
}

static uint8_t servoAt(uint16_t at) {
  if (at < 75)
    return SERVO_MID - SERVO_SWING;
  if (at < 150)
    return SERVO_MID + SERVO_SWING;
  return SERVO_MID;
}

// 50 times a second
void loop() {
  static uint16_t wait = WAIT, at;
  static uint8_t turn;
  if (wait) {
    wait--;
    return;
  }

  uint8_t now = ONLY == ALL ? turn : ONLY;
  for (uint8_t i = 0; i < 4; i++) {
    setMotor(i, now == i ? motorAt(at) : 0);
    setServo(i, now == SERVOS + i ? servoAt(at) : SERVO_MID);
  }
  if (now == SOUND && at == 0)
    mpPlay(1, true);
  if (now == SOUND && at == TURN - SECOND / 2)
    mpStop();

  if (++at < TURN)
    return;
  at = 0;
  if (++turn == TURNS) {
    turn = 0;
    wait = WAIT;
  }
}

void onPlayerReady() {
  mpVolume(VOLUME);
  mpLoop(false);
}

#if NEO_ON_SM3
void setup() { neoSetup(PIXELS); }

void neo() { // 8 times a second: a colour a second
  static const uint16_t colors[] = {COLOR_RED, COLOR_GREEN, COLOR_BLUE,
                                    COLOR_WHITE};
  static uint8_t n;
  for (uint8_t i = 0; i < PIXELS; i++)
    neoSetColor(i, colors[n / 8], 32);
  n = (n + 1) % 32;
}
#endif
