/* j2c v4: Video_anon1 (de Video.java) */
#ifndef J2C_VIDEO_ANON1_H
#define J2C_VIDEO_ANON1_H

typedef struct Video_anon1 {
    int32_t __cls;
    Context * context;
    Handler * handler;
    int32_t i;
} Video_anon1;


void Video_anon1___init(Video_anon1 *self);
Video_anon1 *Video_anon1_new(Context * j2c_cap_context, Handler * j2c_cap_handler, int32_t j2c_cap_i);
void Video_anon1_run(Video_anon1 *self);
#endif
