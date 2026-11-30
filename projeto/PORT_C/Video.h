/* j2c v4: Video (de Video.java) */
#ifndef J2C_VIDEO_H
#define J2C_VIDEO_H

typedef struct Video {
    int32_t __cls;
    GlobalWork * globalWork;
} Video;

extern Context * Video_context;
extern bool Video_dialogshow;
extern bool Video_videoshow;
extern bool Video_pausegm;
extern bool Video_dialogisshow;
extern int32_t Video_REQUEST_PERMISSION;
extern J2CList * Video_imageBitmaps;
extern ImageView * Video_imageView;
extern int32_t Video_currentIndex;
extern int64_t Video_FRAME_DELAY;

void Video___init(Video *self);
Video *Video_new(void);
void Video_onCreate(Video *self, Bundle * savedInstanceState);
void Video_Video(int32_t i, Context * context);
void Video_VideoBG(const char * str, Context * context);
void Video_VideoTime(int32_t duration, Dialog * dialog);
void Video_VideoTime2(int32_t duration, RelativeLayout * myLayout, VideoView * videoView);
void Video_VideoTimeFS(int32_t duration);
void Video_VideoBGSE(const char * str, int32_t i, Context * context);
void Video_loadImages(const char * n, Context * context);
void Video_startFrameDisplay(RelativeLayout * myLayout2);
void Video__clinit(void);
#endif
