/* j2c v4: GamepadInput */
#include "j2c_all.h"
/* KeyEvent.getMaxKeyCode() do Android (KEYCODE_LAST = 316 na API 24+; folga para codigos mais novos). Antes o array tinha 1 posicao e quase todo botao era ignorado. */
#define GamepadInput_MAX_KEYCODE 330

bool GamepadInput_j;
bool GamepadInput_k;
void GamepadInput___init(GamepadInput *self) {
    if (!self) return;
}

GamepadInput *GamepadInput_new(void) {
    GamepadInput *self = (GamepadInput *)J2C_OBJECT_CALLOC(1, sizeof(GamepadInput));
    if (!self) return NULL;
    self->__cls = GamepadInput_CLSID;
    self->pressed = J2C_NEWARR(bool, (GamepadInput_MAX_KEYCODE + 1));
    GamepadInput___init(self);
    return self;
}

/* completo: 0 TODO */
bool GamepadInput_onKeyDown(GamepadInput *self, int32_t keyCode, KeyEvent * event) {
    if (((keyCode >= 0) && (keyCode < J2C_ALEN(self->pressed)))) {
        (self->pressed[keyCode] = true);
    }
    return true;
}

/* completo: 0 TODO */
bool GamepadInput_onKeyUp(GamepadInput *self, int32_t keyCode, KeyEvent * event) {
    if (((keyCode >= 0) && (keyCode < J2C_ALEN(self->pressed)))) {
        (self->pressed[keyCode] = false);
    }
    return true;
}

/* completo: 0 TODO */
bool GamepadInput_isPressed(GamepadInput *self, int32_t keyCode) {
    bool z = (((keyCode >= 0) && (keyCode < J2C_ALEN(self->pressed))) && self->pressed[keyCode]);
    (GamepadInput_k = z);
    return z;
}

/* completo: 0 TODO */
bool GamepadInput_right(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_DPAD_RIGHT) || (self->hx > 0.5f));
}

/* completo: 0 TODO */
bool GamepadInput_left(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_DPAD_LEFT) || (self->hx < (-0.5f)));
}

/* completo: 0 TODO */
bool GamepadInput_up(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_DPAD_UP) || (self->hy < (-0.5f)));
}

/* completo: 0 TODO */
bool GamepadInput_down(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_DPAD_DOWN) || (self->hy > 0.5f));
}

/* completo: 0 TODO */
bool GamepadInput_held(GamepadInput *self, int32_t keyCode) {
    return (((keyCode >= 0) && (keyCode < J2C_ALEN(self->pressed))) && self->pressed[keyCode]);
}

/* completo: 0 TODO */
int32_t GamepadInput_padBits(GamepadInput *self) {
    int32_t b = 0;
    if ((GamepadInput_held(self, KeyEvent_KEYCODE_DPAD_UP) || (self->hy < (-0.5f)))) {
        (b |= 1);
    }
    if ((GamepadInput_held(self, KeyEvent_KEYCODE_DPAD_DOWN) || (self->hy > 0.5f))) {
        (b |= 2);
    }
    if ((GamepadInput_held(self, KeyEvent_KEYCODE_DPAD_LEFT) || (self->hx < (-0.5f)))) {
        (b |= 4);
    }
    if ((GamepadInput_held(self, KeyEvent_KEYCODE_DPAD_RIGHT) || (self->hx > 0.5f))) {
        (b |= 8);
    }
    return b;
}

/* completo: 0 TODO */
int32_t GamepadInput_dirBits(GamepadInput *self) {
    float t = 0.4f;
    int32_t b = GamepadInput_padBits(self);
    if ((self->ly < (-t))) {
        (b |= 1);
    }
    if ((self->ly > t)) {
        (b |= 2);
    }
    if ((self->lx < (-t))) {
        (b |= 4);
    }
    if ((self->lx > t)) {
        (b |= 8);
    }
    return b;
}

/* completo: 0 TODO */
bool GamepadInput_anyActive(GamepadInput *self) {
    if ((GamepadInput_dirBits(self) != 0)) {
        return true;
    }
    return ((((((((GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_A) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_B)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_X)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_Y)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_L1)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_R1)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_L2)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_R2)) || GamepadInput_held(self, KeyEvent_KEYCODE_BUTTON_START));
}

/* completo: 0 TODO */
bool GamepadInput_center(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_DPAD_CENTER) || GamepadInput_isPressed(self, KeyEvent_KEYCODE_ENTER));
}

/* completo: 0 TODO */
bool GamepadInput_back(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BACK);
}

/* completo: 0 TODO */
bool GamepadInput_buttonA(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_A);
}

/* completo: 0 TODO */
bool GamepadInput_buttonB(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_B);
}

/* completo: 0 TODO */
bool GamepadInput_buttonX(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_X);
}

/* completo: 0 TODO */
bool GamepadInput_buttonY(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_Y);
}

/* completo: 0 TODO */
bool GamepadInput_buttonStart(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_START);
}

/* completo: 0 TODO */
bool GamepadInput_buttonSelect(GamepadInput *self) {
    return (GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_SELECT) || GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_MODE));
}

/* completo: 0 TODO */
bool GamepadInput_buttonL1(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_L1);
}

/* completo: 0 TODO */
bool GamepadInput_buttonR1(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_R1);
}

/* completo: 0 TODO */
bool GamepadInput_buttonL2(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_L2);
}

/* completo: 0 TODO */
bool GamepadInput_buttonR2(GamepadInput *self) {
    return GamepadInput_isPressed(self, KeyEvent_KEYCODE_BUTTON_R2);
}

/* completo: 0 TODO */
bool GamepadInput_num(GamepadInput *self, int32_t n) {
    if (((n >= 0) && (n <= 9))) {
        return GamepadInput_isPressed(self, (KeyEvent_KEYCODE_0 + n));
    }
    return false;
}

/* parcial: 1 TODO */
bool GamepadInput_onGenericMotionEvent(GamepadInput *self, MotionEvent * e) {
    int32_t src = J2C_TODO("API externa sem esse metodo", "MotionEvent.getSource");
    if (((src & 16777232) == 0)) {
        return false;
    }
    if ((MotionEvent_getAction(e) != 2)) {
        return false;
    }
    (self->lx = GamepadInput_getCenteredAxis(self, e, 0));
    (self->ly = GamepadInput_getCenteredAxis(self, e, 1));
    (self->rx = GamepadInput_getCenteredAxis(self, e, 11));
    (self->ry = GamepadInput_getCenteredAxis(self, e, 14));
    (self->hx = MotionEvent_getAxisValue(e, 15));
    (self->hy = MotionEvent_getAxisValue(e, 16));
    (GamepadInput_j = true);
    return true;
}

/* parcial: 3 TODO */
float GamepadInput_getCenteredAxis(GamepadInput *self, MotionEvent * e, int32_t axis) {
    InputDevice * dev = J2C_TODO("API externa sem esse metodo", "MotionEvent.getDevice");
    if ((dev == NULL)) {
        return 0.0f;
    }
    MotionRange * range = InputDevice_getMotionRange(dev, axis, J2C_TODO("API externa sem esse metodo", "MotionEvent.getSource"), NULL);
    if ((range == NULL)) {
        return 0.0f;
    }
    float value = MotionEvent_getAxisValue(e, axis);
    float dead = J2C_TODO("metodo de objeto externo", "MotionRange.getFlat");
    if ((fabsf(value) < dead)) {
        return 0.0f;
    }
    return value;
}

/* completo: 0 TODO */
float GamepadInput_leftX(GamepadInput *self) {
    return self->lx;
}

/* completo: 0 TODO */
float GamepadInput_leftY(GamepadInput *self) {
    return self->ly;
}

/* completo: 0 TODO */
float GamepadInput_rightX(GamepadInput *self) {
    return self->rx;
}

/* completo: 0 TODO */
float GamepadInput_rightY(GamepadInput *self) {
    return self->ry;
}

/* completo: 0 TODO */
bool GamepadInput_leftStickDown(GamepadInput *self) {
    return (self->ly > 0.5f);
}

/* completo: 0 TODO */
bool GamepadInput_leftStickUp(GamepadInput *self) {
    return (self->ly < (-0.5f));
}

/* completo: 0 TODO */
bool GamepadInput_leftStickLeft(GamepadInput *self) {
    return (self->lx < (-0.5f));
}

/* completo: 0 TODO */
bool GamepadInput_leftStickRight(GamepadInput *self) {
    return (self->lx > 0.5f);
}

/* completo: 0 TODO */
bool GamepadInput_isGamepadConnected(Context * ctx) {
    InputManager * im = ((InputManager *)(Context_getSystemService(ctx, Context_INPUT_SERVICE)));
    int32_t * ids = InputManager_getInputDeviceIdsJava();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(ids); j2c_iNone++) {
        int32_t id = ids[j2c_iNone];
        {
        InputDevice * dev = InputManager_getInputDeviceJava(id);
        if ((dev == NULL)) {
            continue;
        }
        int32_t src = InputDevice_getSources(dev);
        bool isPad = (((src & 16777232) == 16777232) || ((src & InputDevice_SOURCE_GAMEPAD) == InputDevice_SOURCE_GAMEPAD));
        if (isPad) {
            return true;
        }
        }
    }
    return false;
}

