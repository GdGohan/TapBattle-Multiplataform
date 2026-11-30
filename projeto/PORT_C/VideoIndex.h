/* j2c v4: VideoIndex (de Video.java) */
#ifndef J2C_VIDEOINDEX_H
#define J2C_VIDEOINDEX_H

typedef struct VideoIndex {
    int32_t __cls;
} VideoIndex;

extern int64_t VideoIndex_stamp;
extern J2CList * VideoIndex_sepv;
extern J2CList * VideoIndex_bgpv;
extern J2CList * VideoIndex_bgpvSepv;

void VideoIndex___init(VideoIndex *self);
VideoIndex *VideoIndex_new(void);
void VideoIndex_refresh(Context * ctx);
bool VideoIndex_hasSe(Context * c, int32_t se);
bool VideoIndex_hasBg(Context * c, const char * bg);
bool VideoIndex_hasBgSe(Context * c, const char * bg, int32_t se);
void VideoIndex__clinit(void);
#endif
