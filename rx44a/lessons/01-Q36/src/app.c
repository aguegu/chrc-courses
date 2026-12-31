#include "app.h"

// The ShanWan Q36 on the rx44a: two motors driven by its D-pad, the other
// two by its buttons (mode switch on D, "Q36 for Android"; it has no sticks
// and no analog triggers).
//   D-pad      -> DM0 and DM1, the left and right side, mixed in an X
//                 (arcade): up ahead, down back, left and right turning on
//                 the spot, the diagonals curving
//   Y / A      -> DM2: held, one way / the other; released, it stops
//   B / X      -> DM3: held, one way / the other; released, it stops
//   link lost  -> every motor stopped
// DM1 is negated for mirrored wiring (two motors facing opposite ways).

#define MOTOR_LEFT 0  // DM0
#define MOTOR_RIGHT 1 // DM1
#define MOTOR_YA 2    // DM2
#define MOTOR_BX 3    // DM3
// the drive's speed at full D-pad, of setMotor's 127: the Q36's D-pad is
// all or nothing, so this sets how fast it goes
#define DRIVE_SPEED 100
#define FULL 127 // a D-pad direction, as a stick pushed all the way
// DM2's and DM3's speed while a button is held, of setMotor's 127; negate
// one to turn its motor the other way (its wiring)
#define YA_SPEED 100
#define BX_SPEED 100

// a motor run by two buttons in REPORT_BUTTONS1: `plus` held, +speed;
// `minus` held, -speed; neither or both, stopped
static int8_t twoButtons(uint8_t buttons, uint8_t plus, uint8_t minus,
                         int8_t speed) {
  bool p = buttons & plus, m = buttons & minus;
  return p == m ? 0 : p ? speed : -speed;
}

// The D-pad as a stick: throttle (up +) and turn (right +), each -FULL, 0
// or FULL. From the hat, its directions clockwise from up; or, in the Q36's
// joystick mode (View and Home together), from X and Y at full deflection
// only (0, 0x80, 0xFF; X 0 left, Y 0 up)
static void dpad(int16_t *throttle, int16_t *turn) {
  static const int8_t hatThrottle[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const int8_t hatTurn[8] = {0, 1, 1, 1, 0, -1, -1, -1};
  uint8_t hat = getReport(REPORT_HAT) & HAT_MASK;
  if (hat < 8) {
    *throttle = hatThrottle[hat] * FULL;
    *turn = hatTurn[hat] * FULL;
    return;
  }
  uint8_t x = getReport(REPORT_X), y = getReport(REPORT_Y);
  *throttle = y < 0x40 ? FULL : y > 0xC0 ? -FULL : 0;
  *turn = x < 0x40 ? -FULL : x > 0xC0 ? FULL : 0;
}

void loop() {
  // the arcade mix: throttle and turn added on one side,
  // taken away on the other, scaled back by the larger when that passes
  // FULL, so a diagonal keeps its proportions
  int16_t throttle, turn;
  dpad(&throttle, &turn);
  int16_t left = throttle + turn;
  int16_t right = throttle - turn;
  int16_t m = abs(left) > abs(right) ? abs(left) : abs(right);
  if (m < FULL)
    m = FULL;
  setMotor(MOTOR_LEFT, left * DRIVE_SPEED / m);
  setMotor(MOTOR_RIGHT, -right * DRIVE_SPEED / m);

  // the Q36's face: Y top, A bottom, B right, X left
  uint8_t buttons = getReport(REPORT_BUTTONS1);
  setMotor(MOTOR_YA, twoButtons(buttons, BTN1_Y, BTN1_A, YA_SPEED));
  setMotor(MOTOR_BX, twoButtons(buttons, BTN1_B, BTN1_X, BX_SPEED));
}

// The pad's link lost (switched off, out of range): every motor stopped
// until the pad's next report
void onDisconnect() {
  setMotor(MOTOR_LEFT, 0);
  setMotor(MOTOR_RIGHT, 0);
  setMotor(MOTOR_YA, 0);
  setMotor(MOTOR_BX, 0);
}
