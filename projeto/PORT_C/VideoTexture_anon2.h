/* j2c v4: VideoTexture_anon2 (de VideoTexture.java) */
#ifndef J2C_VIDEOTEXTURE_ANON2_H
#define J2C_VIDEOTEXTURE_ANON2_H

typedef struct VideoTexture_anon2 {
    int32_t __cls;
    VideoTexture *j2c_outer;
} VideoTexture_anon2;


void VideoTexture_anon2___init(VideoTexture_anon2 *self);
VideoTexture_anon2 *VideoTexture_anon2_new(VideoTexture *j2c_outer);
bool VideoTexture_anon2_onError(VideoTexture_anon2 *self, MediaPlayer * mp, int32_t what, int32_t extra);
#endif
