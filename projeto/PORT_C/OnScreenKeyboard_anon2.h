/* j2c v4: OnScreenKeyboard_anon2 (de OnScreenKeyboard.java) */
#ifndef J2C_ONSCREENKEYBOARD_ANON2_H
#define J2C_ONSCREENKEYBOARD_ANON2_H

typedef struct OnScreenKeyboard_anon2 {
    int32_t __cls;
    OnScreenKeyboard *j2c_outer;
    int32_t kind;
    const char * label;
} OnScreenKeyboard_anon2;


void OnScreenKeyboard_anon2___init(OnScreenKeyboard_anon2 *self);
OnScreenKeyboard_anon2 *OnScreenKeyboard_anon2_new(OnScreenKeyboard *j2c_outer, int32_t j2c_cap_kind, const char * j2c_cap_label);
void OnScreenKeyboard_anon2_onClick(OnScreenKeyboard_anon2 *self, View * v);
#endif
