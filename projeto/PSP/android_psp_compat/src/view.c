#include "android_psp.h"
#include <string.h>
#include <math.h>

int   MotionEvent_getAction(const MotionEvent *e) { return e->action; }
float MotionEvent_getX(const MotionEvent *e, int i) { return (i >= 0 && i < AP_MAX_POINTERS) ? e->x[i] : 0; }
float MotionEvent_getY(const MotionEvent *e, int i) { return (i >= 0 && i < AP_MAX_POINTERS) ? e->y[i] : 0; }
float MotionEvent_getRawX(const MotionEvent *e) { return e->x[0]; }
float MotionEvent_getRawY(const MotionEvent *e) { return e->y[0]; }
int   MotionEvent_getPointerCount(const MotionEvent *e) { return e->pointerCount; }
int   MotionEvent_getPointerId(const MotionEvent *e, int i) { return (i >= 0 && i < AP_MAX_POINTERS) ? e->pointerId[i] : -1; }
int   MotionEvent_getActionIndex(const MotionEvent *e) { return e->actionIndex; }
float MotionEvent_getAxisValue(const MotionEvent *e, int a) { return (a >= 0 && a < 17) ? e->axis[a] : 0; }

static const struct { uint32_t bit; int key; } MAP[] = {
  { AP_PAD_CROSS, KeyEvent_KEYCODE_BUTTON_A }, { AP_PAD_CIRCLE, KeyEvent_KEYCODE_BUTTON_B },
  { AP_PAD_SQUARE, KeyEvent_KEYCODE_BUTTON_X }, { AP_PAD_TRIANGLE, KeyEvent_KEYCODE_BUTTON_Y },
  { AP_PAD_L, KeyEvent_KEYCODE_BUTTON_L1 }, { AP_PAD_R, KeyEvent_KEYCODE_BUTTON_R1 },
  { AP_PAD_START, KeyEvent_KEYCODE_BUTTON_START }, { AP_PAD_SELECT, KeyEvent_KEYCODE_BUTTON_SELECT },
  { AP_PAD_UP, KeyEvent_KEYCODE_DPAD_UP }, { AP_PAD_DOWN, KeyEvent_KEYCODE_DPAD_DOWN },
  { AP_PAD_LEFT, KeyEvent_KEYCODE_DPAD_LEFT }, { AP_PAD_RIGHT, KeyEvent_KEYCODE_DPAD_RIGHT },
};
int Input_padToKeyCode(uint32_t bit) { for (size_t i = 0; i < sizeof MAP / sizeof *MAP; i++) if (MAP[i].bit == bit) return MAP[i].key; return 0; }

/* No Android isso move o foco para a View. O PSP não possui uma árvore de
 * foco nativa; manter a View viva e reportar sucesso é a semântica útil para
 * os menus traduzidos. */
bool View_requestFocus(View *v) { return v != NULL; }

void Input_init(InputDispatcher *d, float w, float h) {
  memset(d, 0, sizeof *d); d->screenW = w > 0 ? w : 480; d->screenH = h > 0 ? h : 272; d->cursorSpeed = 6.f;
  d->prev.lx = d->prev.ly = 128; d->cx = d->screenW / 2; d->cy = d->screenH / 2;
}
static float norm_axis(uint8_t v) {                       /* centro 128, zona morta 12% */
  float f = ((int)v - 128) / 127.f; if (f > 1) f = 1; if (f < -1) f = -1;
  float a = fabsf(f); if (a < 0.12f) return 0; return (f < 0 ? -1.f : 1.f) * (a - 0.12f) / 0.88f;
}
static void fill_motion(MotionEvent *e, int action, float x, float y) {
  memset(e, 0, sizeof *e); e->action = action; e->pointerCount = 1; e->pointerId[0] = 0; e->x[0] = x; e->y[0] = y; e->source = 0x1002;   /* SOURCE_TOUCHSCREEN */
}
<<<<<<< HEAD
static uint32_t g_padPrev, g_padPend; static uint8_t g_padAge[32];
static void pad_track(uint32_t buttons) {
  uint32_t pressed = buttons & ~g_padPrev; g_padPrev = buttons;
  for (int i = 0; i < 32; i++) { uint32_t b = 1u << i;
    if (g_padPend & b) { if (++g_padAge[i] > 6) g_padPend &= ~b; }
    if (pressed & b) { g_padPend |= b; g_padAge[i] = 0; } }
}
uint32_t AP_padConsume(uint32_t mask) { uint32_t m = g_padPend & mask; if (!m) return 0; uint32_t one = m & (~m + 1u); g_padPend &= ~one; return one; }
int Input_dispatch(InputDispatcher *d, const ApPadState *now) {
  int n = 0; pad_track(now->buttons);
=======
int Input_dispatch(InputDispatcher *d, const ApPadState *now) {
  int n = 0;
>>>>>>> deec5fe (commit)
  uint32_t changed = now->buttons ^ d->prev.buttons;
  for (size_t i = 0; i < sizeof MAP / sizeof *MAP; i++) {
    if (!(changed & MAP[i].bit)) continue;
    KeyEvent k = { (now->buttons & MAP[i].bit) ? KeyEvent_ACTION_DOWN : KeyEvent_ACTION_UP, MAP[i].key, 0 };
    if (d->onKey) d->onKey(&k, d->keyUser); n++;
  }
  float ax = norm_axis(now->lx), ay = norm_axis(now->ly);
  float pax = norm_axis(d->prev.lx), pay = norm_axis(d->prev.ly);
  float hatX = ((now->buttons & AP_PAD_RIGHT) ? 1.f : 0) - ((now->buttons & AP_PAD_LEFT) ? 1.f : 0);
  float hatY = ((now->buttons & AP_PAD_DOWN) ? 1.f : 0) - ((now->buttons & AP_PAD_UP) ? 1.f : 0);
  float phx = ((d->prev.buttons & AP_PAD_RIGHT) ? 1.f : 0) - ((d->prev.buttons & AP_PAD_LEFT) ? 1.f : 0);
  float phy = ((d->prev.buttons & AP_PAD_DOWN) ? 1.f : 0) - ((d->prev.buttons & AP_PAD_UP) ? 1.f : 0);
  if (d->onGenericMotion && (ax != pax || ay != pay || hatX != phx || hatY != phy)) {
    MotionEvent m; fill_motion(&m, MotionEvent_ACTION_MOVE, 0, 0); m.source = 0x01000010;      /* SOURCE_JOYSTICK */
    m.axis[MotionEvent_AXIS_X] = ax; m.axis[MotionEvent_AXIS_Y] = ay; m.axis[MotionEvent_AXIS_HAT_X] = hatX; m.axis[MotionEvent_AXIS_HAT_Y] = hatY;
    d->onGenericMotion(&m, d->motionUser); n++;
  }
  if (d->touchEmulation) {
    float ox = d->cx, oy = d->cy;
    d->cx += ax * d->cursorSpeed; d->cy += ay * d->cursorSpeed;
    if (d->cx < 0) d->cx = 0; if (d->cy < 0) d->cy = 0; if (d->cx > d->screenW - 1) d->cx = d->screenW - 1; if (d->cy > d->screenH - 1) d->cy = d->screenH - 1;
    bool down = (now->buttons & AP_PAD_CROSS) != 0, wasDown = d->touching; MotionEvent m;
    if (down && !wasDown) { fill_motion(&m, MotionEvent_ACTION_DOWN, d->cx, d->cy); if (d->onTouch) d->onTouch(&m, d->touchUser); n++; d->touching = true; }
    else if (down && (d->cx != ox || d->cy != oy)) { fill_motion(&m, MotionEvent_ACTION_MOVE, d->cx, d->cy); if (d->onTouch) d->onTouch(&m, d->touchUser); n++; }
    else if (!down && wasDown) { fill_motion(&m, MotionEvent_ACTION_UP, d->cx, d->cy); if (d->onTouch) d->onTouch(&m, d->touchUser); n++; d->touching = false; }
  }
  d->prev = *now; return n;
}
