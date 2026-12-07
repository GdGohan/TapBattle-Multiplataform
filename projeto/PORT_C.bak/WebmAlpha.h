/* j2c v4: WebmAlpha (de WebmAlpha.java) */
#ifndef J2C_WEBMALPHA_H
#define J2C_WEBMALPHA_H

typedef struct WebmAlpha {
    int32_t __cls;
    int64_t * ptsUs;
    int32_t * offset;
    int32_t * length;
    int32_t count;
    const char * mime;
    int32_t width;
    int32_t height;
    int64_t durationUs;
} WebmAlpha;

extern const char * WebmAlpha_MIME_VP8;
extern const char * WebmAlpha_MIME_VP9;
extern int32_t WebmAlpha_ID_EBML;
extern int32_t WebmAlpha_ID_SEGMENT;
extern int32_t WebmAlpha_ID_INFO;
extern int32_t WebmAlpha_ID_TIMECODESCALE;
extern int32_t WebmAlpha_ID_TRACKS;
extern int32_t WebmAlpha_ID_TRACKENTRY;
extern int32_t WebmAlpha_ID_TRACKNUMBER;
extern int32_t WebmAlpha_ID_TRACKTYPE;
extern int32_t WebmAlpha_ID_CODECID;
extern int32_t WebmAlpha_ID_VIDEO;
extern int32_t WebmAlpha_ID_PIXELWIDTH;
extern int32_t WebmAlpha_ID_PIXELHEIGHT;
extern int32_t WebmAlpha_ID_CLUSTER;
extern int32_t WebmAlpha_ID_TIMECODE;
extern int32_t WebmAlpha_ID_SIMPLEBLOCK;
extern int32_t WebmAlpha_ID_BLOCKGROUP;
extern int32_t WebmAlpha_ID_BLOCK;
extern int32_t WebmAlpha_ID_BLOCKADDITIONS;
extern int32_t WebmAlpha_ID_BLOCKMORE;
extern int32_t WebmAlpha_ID_BLOCKADDID;
extern int32_t WebmAlpha_ID_BLOCKADDITIONAL;

void WebmAlpha___init(WebmAlpha *self, int64_t * p, int32_t * o, int32_t * l, int32_t n, const char * mime, int32_t w, int32_t h);
WebmAlpha *WebmAlpha_new(int64_t * p, int32_t * o, int32_t * l, int32_t n, const char * mime, int32_t w, int32_t h);
WebmAlpha * WebmAlpha_scan(int8_t * d, int32_t off, int32_t len);
WebmAlpha * WebmAlpha_scanImpl(int8_t * d, int32_t pos, int32_t end);
int64_t WebmAlpha_readUInt(int8_t * d, int32_t p, int32_t sz);
void WebmAlpha__clinit(void);
#endif
