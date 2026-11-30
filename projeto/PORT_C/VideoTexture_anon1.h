/* j2c v4: VideoTexture_anon1 (de VideoTexture.java) */
#ifndef J2C_VIDEOTEXTURE_ANON1_H
#define J2C_VIDEOTEXTURE_ANON1_H

typedef struct VideoTexture_anon1 {
    int32_t __cls;
    VideoTexture *j2c_outer;
} VideoTexture_anon1;


void VideoTexture_anon1___init(VideoTexture_anon1 *self);
VideoTexture_anon1 *VideoTexture_anon1_new(VideoTexture *j2c_outer);
void VideoTexture_anon1_onFrameAvailable(VideoTexture_anon1 *self, SurfaceTexture * st);
#endif
