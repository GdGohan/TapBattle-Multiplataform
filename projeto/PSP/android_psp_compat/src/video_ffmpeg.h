#ifndef VIDEO_FFMPEG_H
#define VIDEO_FFMPEG_H
/* Decodificador mp4 opcional (FFmpeg) das plataformas SDL; ver video_ffmpeg.c. Compile com -DTCB_FFMPEG. */
#include <stdint.h>
#include <stdbool.h>
typedef struct FfPlayer FfPlayer;
#ifdef TCB_FFMPEG
FfPlayer *ff_open(const char *path);            /* NULL se nao abrir; a decodificacao comeca ja (thread propria) */
void ff_update(FfPlayer *p, uint32_t nowMs);
bool ff_done(const FfPlayer *p);
const uint32_t *ff_frame(FfPlayer *p, int *w, int *h);   /* ultimo quadro ABGR 480x272, ou NULL */
void ff_close(FfPlayer *p);
#else
static inline FfPlayer *ff_open(const char *p) { (void)p; return 0; }
static inline void ff_update(FfPlayer *p, uint32_t t) { (void)p; (void)t; }
static inline bool ff_done(const FfPlayer *p) { (void)p; return true; }
static inline const uint32_t *ff_frame(FfPlayer *p, int *w, int *h) { (void)p; (void)w; (void)h; return 0; }
static inline void ff_close(FfPlayer *p) { (void)p; }
#endif
#endif
