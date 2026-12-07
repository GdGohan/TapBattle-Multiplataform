/* j2c v4: Screen_anon11 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON11_H
#define J2C_SCREEN_ANON11_H

typedef struct Screen_anon11 {
    int32_t __cls;
    Screen *j2c_outer;
    bool animate;
    int32_t mine;
} Screen_anon11;


void Screen_anon11___init(Screen_anon11 *self);
Screen_anon11 *Screen_anon11_new(Screen *j2c_outer, bool j2c_cap_animate, int32_t j2c_cap_mine);
void Screen_anon11_onLoaded(Screen_anon11 *self, File * file, Bitmap * bmp);
#endif
