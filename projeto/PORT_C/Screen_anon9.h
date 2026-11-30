/* j2c v4: Screen_anon9 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON9_H
#define J2C_SCREEN_ANON9_H

typedef struct Screen_anon9 {
    int32_t __cls;
    Screen *j2c_outer;
} Screen_anon9;


void Screen_anon9___init(Screen_anon9 *self);
Screen_anon9 *Screen_anon9_new(Screen *j2c_outer);
void Screen_anon9_onCompletion(Screen_anon9 *self, MediaPlayer * mp);
#endif
