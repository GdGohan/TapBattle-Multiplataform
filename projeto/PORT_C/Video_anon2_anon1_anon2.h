/* j2c v4: Video_anon2_anon1_anon2 (de Video.java) */
#ifndef J2C_VIDEO_ANON2_ANON1_ANON2_H
#define J2C_VIDEO_ANON2_ANON1_ANON2_H

typedef struct Video_anon2_anon1_anon2 {
    int32_t __cls;
    Video_anon2_anon1 *j2c_outer;
    RelativeLayout * myLayout;
    VideoView * videoView;
} Video_anon2_anon1_anon2;


void Video_anon2_anon1_anon2___init(Video_anon2_anon1_anon2 *self);
Video_anon2_anon1_anon2 *Video_anon2_anon1_anon2_new(Video_anon2_anon1 *j2c_outer, RelativeLayout * j2c_cap_myLayout, VideoView * j2c_cap_videoView);
bool Video_anon2_anon1_anon2_onTouch(Video_anon2_anon1_anon2 *self, View * v, MotionEvent * event);
#endif
