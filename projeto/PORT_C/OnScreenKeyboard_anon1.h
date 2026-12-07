/* j2c v4: OnScreenKeyboard_anon1 (de OnScreenKeyboard.java) */
#ifndef J2C_ONSCREENKEYBOARD_ANON1_H
#define J2C_ONSCREENKEYBOARD_ANON1_H

typedef struct OnScreenKeyboard_anon1 {
    int32_t __cls;
    OnScreenKeyboard *j2c_outer;
    int32_t idx;
} OnScreenKeyboard_anon1;


void OnScreenKeyboard_anon1___init(OnScreenKeyboard_anon1 *self);
OnScreenKeyboard_anon1 *OnScreenKeyboard_anon1_new(OnScreenKeyboard *j2c_outer, int32_t j2c_cap_idx);
void OnScreenKeyboard_anon1_onClick(OnScreenKeyboard_anon1 *self, View * v);
#endif
