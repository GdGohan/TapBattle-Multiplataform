/* j2c v4: Video_anon2 (de Video.java) */
#ifndef J2C_VIDEO_ANON2_H
#define J2C_VIDEO_ANON2_H

typedef struct Video_anon2 {
    int32_t __cls;
    Context * context;
    Handler * handler;
    const char * str;
} Video_anon2;


void Video_anon2___init(Video_anon2 *self);
Video_anon2 *Video_anon2_new(Context * j2c_cap_context, Handler * j2c_cap_handler, const char * j2c_cap_str);
void Video_anon2_run(Video_anon2 *self);
#endif
