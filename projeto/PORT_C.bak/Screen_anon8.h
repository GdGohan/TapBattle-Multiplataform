/* j2c v4: Screen_anon8 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON8_H
#define J2C_SCREEN_ANON8_H

typedef struct Screen_anon8 {
    int32_t __cls;
    Screen *j2c_outer;
    Track * t;
} Screen_anon8;


void Screen_anon8___init(Screen_anon8 *self);
Screen_anon8 *Screen_anon8_new(Screen *j2c_outer, Track * j2c_cap_t);
void Screen_anon8_onSeekComplete(Screen_anon8 *self, MediaPlayer * mp);
#endif
