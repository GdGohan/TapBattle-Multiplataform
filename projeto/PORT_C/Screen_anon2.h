/* j2c v4: Screen_anon2 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON2_H
#define J2C_SCREEN_ANON2_H

typedef struct Screen_anon2 {
    int32_t __cls;
    Screen *j2c_outer;
} Screen_anon2;


void Screen_anon2___init(Screen_anon2 *self);
Screen_anon2 *Screen_anon2_new(Screen *j2c_outer);
void Screen_anon2_onLeft(Screen_anon2 *self);
void Screen_anon2_onRight(Screen_anon2 *self);
void Screen_anon2_onUp(Screen_anon2 *self);
void Screen_anon2_onDown(Screen_anon2 *self);
void Screen_anon2_onConfirm(Screen_anon2 *self);
void Screen_anon2_onCancel(Screen_anon2 *self);
#endif
