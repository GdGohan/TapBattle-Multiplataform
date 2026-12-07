/* j2c v4: GamePad (de Controller.java) */
#ifndef J2C_GAMEPAD_H
#define J2C_GAMEPAD_H

typedef struct GamePad {
    int32_t __cls;
    Controller *j2c_outer;
    int32_t buttonCount;
    ButtonObject * * buttonObj;
    Controller * this$0;
} GamePad;


void GamePad___init(GamePad *self, Controller * var1);
GamePad *GamePad_new(Controller *j2c_outer, Controller * var1);
#endif
