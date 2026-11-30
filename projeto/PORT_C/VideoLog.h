/* j2c v4: VideoLog (de VideoLog.java) */
#ifndef J2C_VIDEOLOG_H
#define J2C_VIDEOLOG_H

typedef struct VideoLog {
    int32_t __cls;
} VideoLog;

extern bool VideoLog_DEBUG;
extern J2CSB * VideoLog_sb;
extern int64_t VideoLog_T0;
extern int64_t VideoLog_lastFlush;
extern bool VideoLog_first;
extern int32_t VideoLog_bytes;

void VideoLog___init(VideoLog *self);
VideoLog *VideoLog_new(void);
void VideoLog_log(const char * m);
void VideoLog_flush(void);
void VideoLog__clinit(void);
#endif
