/* j2c v4: Screen_anon10 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON10_H
#define J2C_SCREEN_ANON10_H

typedef struct Screen_anon10 {
    int32_t __cls;
    Screen *j2c_outer;
    Track * t;
} Screen_anon10;


void Screen_anon10___init(Screen_anon10 *self);
Screen_anon10 *Screen_anon10_new(Screen *j2c_outer, Track * j2c_cap_t);
bool Screen_anon10_onError(Screen_anon10 *self, MediaPlayer * mp, int32_t what, int32_t extra);
#endif
