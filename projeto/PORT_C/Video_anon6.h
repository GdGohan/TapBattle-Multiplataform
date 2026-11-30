/* j2c v4: Video_anon6 (de Video.java) */
#ifndef J2C_VIDEO_ANON6_H
#define J2C_VIDEO_ANON6_H

typedef struct Video_anon6 {
    int32_t __cls;
    Context * context;
    Handler * handler;
    int32_t i;
    const char * str;
} Video_anon6;


void Video_anon6___init(Video_anon6 *self);
Video_anon6 *Video_anon6_new(Context * j2c_cap_context, Handler * j2c_cap_handler, int32_t j2c_cap_i, const char * j2c_cap_str);
void Video_anon6_run(Video_anon6 *self);
#endif
