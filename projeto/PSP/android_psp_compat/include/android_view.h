#ifndef ANDROID_VIEW_H
#define ANDROID_VIEW_H
/* android.view.KeyEvent / MotionEvent + entrada do PSP (sceCtrl) */

/* ---- android.view.KeyEvent (valores identicos aos do Android) ---- */
enum {
  KeyEvent_ACTION_DOWN = 0, KeyEvent_ACTION_UP = 1,
  KeyEvent_KEYCODE_0 = 7, KeyEvent_KEYCODE_BACK = 4,
  KeyEvent_KEYCODE_DPAD_UP = 19, KeyEvent_KEYCODE_DPAD_DOWN = 20,
  KeyEvent_KEYCODE_DPAD_LEFT = 21, KeyEvent_KEYCODE_DPAD_RIGHT = 22, KeyEvent_KEYCODE_DPAD_CENTER = 23,
  KeyEvent_KEYCODE_VOLUME_UP = 24, KeyEvent_KEYCODE_VOLUME_DOWN = 25,
  KeyEvent_KEYCODE_ENTER = 66, KeyEvent_KEYCODE_NUMPAD_ENTER = 160, KeyEvent_KEYCODE_VOLUME_MUTE = 164,
  KeyEvent_KEYCODE_BUTTON_A = 96, KeyEvent_KEYCODE_BUTTON_B = 97, KeyEvent_KEYCODE_BUTTON_X = 99,
  KeyEvent_KEYCODE_BUTTON_Y = 100, KeyEvent_KEYCODE_BUTTON_L1 = 102, KeyEvent_KEYCODE_BUTTON_R1 = 103,
  KeyEvent_KEYCODE_BUTTON_L2 = 104, KeyEvent_KEYCODE_BUTTON_R2 = 105,
  KeyEvent_KEYCODE_BUTTON_START = 108, KeyEvent_KEYCODE_BUTTON_SELECT = 109, KeyEvent_KEYCODE_BUTTON_MODE = 110,
  KeyEvent_KEYCODE_ESCAPE = 111
};
typedef struct { int action; int keyCode; int repeatCount; } KeyEvent;
static inline int KeyEvent_getAction(const KeyEvent *e) { return e ? e->action : 0; }
static inline int KeyEvent_getKeyCode(const KeyEvent *e) { return e ? e->keyCode : 0; }
static inline int KeyEvent_getRepeatCount(const KeyEvent *e) { return e ? e->repeatCount : 0; }

/* ---- android.view.MotionEvent ---- */
enum {
  MotionEvent_ACTION_DOWN = 0, MotionEvent_ACTION_UP = 1, MotionEvent_ACTION_MOVE = 2, MotionEvent_ACTION_CANCEL = 3,
  MotionEvent_AXIS_X = 0, MotionEvent_AXIS_Y = 1, MotionEvent_AXIS_Z = 11, MotionEvent_AXIS_RZ = 14,
  MotionEvent_AXIS_HAT_X = 15, MotionEvent_AXIS_HAT_Y = 16
};
#define AP_MAX_POINTERS 5   /* multitoque: o jogo guarda ate 5 toques (KeyData) */
typedef struct {
  int   action;
  int   pointerCount;
  int   actionIndex;
  int   pointerId[AP_MAX_POINTERS];
  float x[AP_MAX_POINTERS], y[AP_MAX_POINTERS];
  float axis[17];            /* indexado por MotionEvent_AXIS_* */
  int   source;
} MotionEvent;
int   MotionEvent_getAction(const MotionEvent *e);
float MotionEvent_getX(const MotionEvent *e, int idx);
float MotionEvent_getY(const MotionEvent *e, int idx);
float MotionEvent_getRawX(const MotionEvent *e);
float MotionEvent_getRawY(const MotionEvent *e);
int   MotionEvent_getPointerCount(const MotionEvent *e);
int   MotionEvent_getPointerId(const MotionEvent *e, int idx);
int   MotionEvent_getActionIndex(const MotionEvent *e);
float MotionEvent_getAxisValue(const MotionEvent *e, int axis);   /* -1..1 */

/* ---- Entrada do PSP -> eventos Android ---- */
typedef struct {            /* estado cru (bits proprios, independentes do SDK) */
  uint32_t buttons;         /* AP_PAD_* */
  uint8_t  lx, ly;          /* nub analogico 0..255, centro ~128 */
} ApPadState;
enum {
  AP_PAD_SELECT = 1u<<0, AP_PAD_START = 1u<<1, AP_PAD_UP = 1u<<2, AP_PAD_RIGHT = 1u<<3,
  AP_PAD_DOWN = 1u<<4, AP_PAD_LEFT = 1u<<5, AP_PAD_L = 1u<<6, AP_PAD_R = 1u<<7,
  AP_PAD_TRIANGLE = 1u<<8, AP_PAD_CIRCLE = 1u<<9, AP_PAD_CROSS = 1u<<10, AP_PAD_SQUARE = 1u<<11
};
typedef void (*OnKeyListener)(const KeyEvent *e, void *user);
typedef void (*OnTouchListener)(const MotionEvent *e, void *user);
typedef void (*OnGenericMotionListener)(const MotionEvent *e, void *user);
typedef struct {
  OnKeyListener onKey; void *keyUser;
  OnTouchListener onTouch; void *touchUser;
  OnGenericMotionListener onGenericMotion; void *motionUser;
  /* Cursor virtual: o nub move o ponteiro e X (CROSS) vira toque (DOWN/MOVE/UP). */
  bool  touchEmulation;
  float screenW, screenH;      /* default 480x272 */
  float cursorSpeed;           /* px/frame no deslocamento maximo (default 6) */
  /* estado interno */
  ApPadState prev; float cx, cy; bool touching, started;
} InputDispatcher;
void Input_init(InputDispatcher *d, float screenW, float screenH);
/* Compara com o frame anterior e dispara os listeners. Retorna n eventos. */
int  Input_dispatch(InputDispatcher *d, const ApPadState *now);
<<<<<<< HEAD
/* Botoes fisicos "apertados" (borda de subida) guardados por ~6 quadros; consome o primeiro bit de `mask` pendente e devolve-o (0 = nada).
 * Usado no confronto de botoes da batalha, no lugar do toque na tela. */
uint32_t AP_padConsume(uint32_t mask);
=======
>>>>>>> deec5fe (commit)
/* Le o hardware (sceCtrl no PSP; zerado no host) e despacha. */
int  Input_poll(InputDispatcher *d);
/* Mapeia botao AP_PAD_* para KEYCODE_* (0 se nao ha). */
int  Input_padToKeyCode(uint32_t padBit);
#endif
