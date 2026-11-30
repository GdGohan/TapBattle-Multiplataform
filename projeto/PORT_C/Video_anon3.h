/* j2c v4: Video_anon3 (de Video.java) */
#ifndef J2C_VIDEO_ANON3_H
#define J2C_VIDEO_ANON3_H

typedef struct Video_anon3 {
    int32_t __cls;
    Dialog * dialog;
    int32_t duration;
    Handler * handler;
} Video_anon3;


void Video_anon3___init(Video_anon3 *self);
Video_anon3 *Video_anon3_new(Dialog * j2c_cap_dialog, int32_t j2c_cap_duration, Handler * j2c_cap_handler);
void Video_anon3_run(Video_anon3 *self);
#endif
