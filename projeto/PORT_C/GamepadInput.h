/* j2c v4: GamepadInput (de GamepadInput.java) */
#ifndef J2C_GAMEPADINPUT_H
#define J2C_GAMEPADINPUT_H

typedef struct GamepadInput {
    int32_t __cls;
    bool * pressed;
    float lx;
    float ly;
    float rx;
    float ry;
    float hx;
    float hy;
} GamepadInput;

extern bool GamepadInput_j;
extern bool GamepadInput_k;

void GamepadInput___init(GamepadInput *self);
GamepadInput *GamepadInput_new(void);
bool GamepadInput_onKeyDown(GamepadInput *self, int32_t keyCode, KeyEvent * event);
bool GamepadInput_onKeyUp(GamepadInput *self, int32_t keyCode, KeyEvent * event);
bool GamepadInput_isPressed(GamepadInput *self, int32_t keyCode);
bool GamepadInput_right(GamepadInput *self);
bool GamepadInput_left(GamepadInput *self);
bool GamepadInput_up(GamepadInput *self);
bool GamepadInput_down(GamepadInput *self);
bool GamepadInput_held(GamepadInput *self, int32_t keyCode);
int32_t GamepadInput_padBits(GamepadInput *self);
int32_t GamepadInput_dirBits(GamepadInput *self);
bool GamepadInput_anyActive(GamepadInput *self);
bool GamepadInput_center(GamepadInput *self);
bool GamepadInput_back(GamepadInput *self);
bool GamepadInput_buttonA(GamepadInput *self);
bool GamepadInput_buttonB(GamepadInput *self);
bool GamepadInput_buttonX(GamepadInput *self);
bool GamepadInput_buttonY(GamepadInput *self);
bool GamepadInput_buttonStart(GamepadInput *self);
bool GamepadInput_buttonSelect(GamepadInput *self);
bool GamepadInput_buttonL1(GamepadInput *self);
bool GamepadInput_buttonR1(GamepadInput *self);
bool GamepadInput_buttonL2(GamepadInput *self);
bool GamepadInput_buttonR2(GamepadInput *self);
bool GamepadInput_num(GamepadInput *self, int32_t n);
bool GamepadInput_onGenericMotionEvent(GamepadInput *self, MotionEvent * e);
float GamepadInput_getCenteredAxis(GamepadInput *self, MotionEvent * e, int32_t axis);
float GamepadInput_leftX(GamepadInput *self);
float GamepadInput_leftY(GamepadInput *self);
float GamepadInput_rightX(GamepadInput *self);
float GamepadInput_rightY(GamepadInput *self);
bool GamepadInput_leftStickDown(GamepadInput *self);
bool GamepadInput_leftStickUp(GamepadInput *self);
bool GamepadInput_leftStickLeft(GamepadInput *self);
bool GamepadInput_leftStickRight(GamepadInput *self);
bool GamepadInput_isGamepadConnected(Context * ctx);
#endif
