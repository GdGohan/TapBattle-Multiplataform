/* j2c v4: Screen_anon3 (de MusicMenu.java) */
#ifndef J2C_SCREEN_ANON3_H
#define J2C_SCREEN_ANON3_H

typedef struct Screen_anon3 {
    int32_t __cls;
    Screen *j2c_outer;
} Screen_anon3;


void Screen_anon3___init(Screen_anon3 *self);
Screen_anon3 *Screen_anon3_new(Screen *j2c_outer);
void Screen_anon3_onItemClick(Screen_anon3 *self, AdapterView * p, View * v, int32_t position, int64_t id);
#endif
