/* j2c v4: Video_anon2_anon1_anon1 (de Video.java) */
#ifndef J2C_VIDEO_ANON2_ANON1_ANON1_H
#define J2C_VIDEO_ANON2_ANON1_ANON1_H

typedef struct Video_anon2_anon1_anon1 {
    int32_t __cls;
    Video_anon2_anon1 *j2c_outer;
    VideoView * videoView;
} Video_anon2_anon1_anon1;


void Video_anon2_anon1_anon1___init(Video_anon2_anon1_anon1 *self);
Video_anon2_anon1_anon1 *Video_anon2_anon1_anon1_new(Video_anon2_anon1 *j2c_outer, VideoView * j2c_cap_videoView);
void Video_anon2_anon1_anon1_onPrepared(Video_anon2_anon1_anon1 *self, MediaPlayer * vp);
#endif
