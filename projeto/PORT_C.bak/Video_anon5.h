/* j2c v4: Video_anon5 (de Video.java) */
#ifndef J2C_VIDEO_ANON5_H
#define J2C_VIDEO_ANON5_H

typedef struct Video_anon5 {
    int32_t __cls;
    int32_t duration;
    Handler * handler;
} Video_anon5;


void Video_anon5___init(Video_anon5 *self);
Video_anon5 *Video_anon5_new(int32_t j2c_cap_duration, Handler * j2c_cap_handler);
void Video_anon5_run(Video_anon5 *self);
#endif
