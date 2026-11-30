/* j2c v4: Screen_anon7 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON7_H
#define J2C_SCREEN_ANON7_H

typedef struct Screen_anon7 {
    int32_t __cls;
    Screen *j2c_outer;
} Screen_anon7;


void Screen_anon7___init(Screen_anon7 *self);
Screen_anon7 *Screen_anon7_new(Screen *j2c_outer);
void Screen_anon7_onPrepared(Screen_anon7 *self, MediaPlayer * mp);
#endif
