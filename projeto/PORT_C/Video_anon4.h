/* j2c v4: Video_anon4 (de Video.java) */
#ifndef J2C_VIDEO_ANON4_H
#define J2C_VIDEO_ANON4_H

typedef struct Video_anon4 {
    int32_t __cls;
    int32_t duration;
    Handler * handler;
    RelativeLayout * myLayout;
    VideoView * videoView;
} Video_anon4;


void Video_anon4___init(Video_anon4 *self);
Video_anon4 *Video_anon4_new(int32_t j2c_cap_duration, Handler * j2c_cap_handler, RelativeLayout * j2c_cap_myLayout, VideoView * j2c_cap_videoView);
void Video_anon4_run(Video_anon4 *self);
#endif
