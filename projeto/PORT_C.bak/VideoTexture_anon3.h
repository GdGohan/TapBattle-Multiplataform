/* j2c v4: VideoTexture_anon3 (de VideoTexture.java) */
#ifndef J2C_VIDEOTEXTURE_ANON3_H
#define J2C_VIDEOTEXTURE_ANON3_H

typedef struct VideoTexture_anon3 {
    int32_t __cls;
    VideoTexture *j2c_outer;
} VideoTexture_anon3;


void VideoTexture_anon3___init(VideoTexture_anon3 *self);
VideoTexture_anon3 *VideoTexture_anon3_new(VideoTexture *j2c_outer);
void VideoTexture_anon3_onSeekComplete(VideoTexture_anon3 *self, MediaPlayer * mp);
#endif
