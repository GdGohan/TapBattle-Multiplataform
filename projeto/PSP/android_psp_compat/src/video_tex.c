/* video_tex.c - textura de video por FFmpeg. Decodifica no proprio quadro do jogo (sem thread), lendo da memoria. */
#include <stdlib.h>
#include <string.h>
#include "video_tex.h"
#ifdef TCB_FFMPEG
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
#include "android_psp.h"

#define BEHIND 6                         /* quadros por chamada; se o aparelho nao acompanha, o video anda mais devagar */

struct TcbVTex {
  uint8_t *data; int64_t len, pos;
  AVIOContext *io; AVFormatContext *fmt; AVCodecContext *dec, *adec; struct SwsContext *sws;
  AVFrame *fr, *alpha; AVPacket *pk;
  int stream, w, h, aw, ah;
  uint32_t *out; uint8_t *mask;
  int64_t clock, last; double pts, base, dur; bool paused, first, bad;
};

static int rd(void *o, uint8_t *buf, int n) {
  TcbVTex *v = o; int64_t left = v->len - v->pos;
  if (left <= 0) return AVERROR_EOF;
  if (n > left) n = (int)left;
  memcpy(buf, v->data + v->pos, (size_t)n); v->pos += n; return n;
}
static int64_t sk(void *o, int64_t off, int whence) {
  TcbVTex *v = o;
  if (whence & AVSEEK_SIZE) return v->len;
  int64_t p = (whence & 3) == SEEK_CUR ? v->pos + off : (whence & 3) == SEEK_END ? v->len + off : off;
  if (p < 0 || p > v->len) return -1;
  return v->pos = p;
}

static AVCodecContext *decoder(const AVCodecParameters *par) {
  const AVCodec *c = avcodec_find_decoder(par->codec_id);
  AVCodecContext *x = c ? avcodec_alloc_context3(c) : NULL;
  if (!x) return NULL;
  avcodec_parameters_to_context(x, par);
  x->thread_count = 1;
  if (avcodec_open2(x, c, NULL) < 0) avcodec_free_context(&x);
  return x;
}

/* WebM com alfa: cada bloco traz um segundo quadro VP8/VP9 (BlockAdditional 1) cujo plano Y e a transparencia. */
static void decode_alpha(TcbVTex *v, const AVPacket *pk) {
  size_t n = 0;
  const uint8_t *side = (const uint8_t *)av_packet_get_side_data(pk, AV_PKT_DATA_MATROSKA_BLOCKADDITIONAL, (void *)&n);
  if (!side || n <= 8 || side[7] != 1) return;                        /* 8 bytes: BlockAddID em big-endian */
  if (!v->adec) { v->adec = decoder(v->fmt->streams[v->stream]->codecpar); if (!v->adec) return; }
  AVPacket *a = av_packet_alloc();
  if (!a) return;
  if (av_new_packet(a, (int)n - 8) == 0) {
    memcpy(a->data, side + 8, n - 8);
    if (avcodec_send_packet(v->adec, a) == 0)
      while (avcodec_receive_frame(v->adec, v->alpha) == 0) {
        if (!v->mask) { v->aw = v->alpha->width; v->ah = v->alpha->height; v->mask = malloc((size_t)v->aw * v->ah); }
        if (v->mask && v->alpha->width == v->aw && v->alpha->height == v->ah)
          for (int y = 0; y < v->ah; y++) memcpy(v->mask + (size_t)y * v->aw, v->alpha->data[0] + (ptrdiff_t)y * v->alpha->linesize[0], (size_t)v->aw);
      }
  }
  av_packet_free(&a);
}

/* Decodifica o proximo quadro (volta ao inicio no fim). */
static bool next(TcbVTex *v) {
  for (int loops = 0, guard = 0; guard < 10000; guard++) {
    int r = avcodec_receive_frame(v->dec, v->fr);
    if (r == 0) {
      int64_t t = v->fr->best_effort_timestamp;
      double s = t == AV_NOPTS_VALUE ? 0 : t * av_q2d(v->fmt->streams[v->stream]->time_base);
      v->pts = v->base + s;
      return true;
    }
    if (r == AVERROR_EOF) {                                            /* fim, ja sem quadros presos no decodificador */
      if (++loops > 1) return false;
      if (av_seek_frame(v->fmt, v->stream, 0, AVSEEK_FLAG_BACKWARD) < 0) return false;
      avcodec_flush_buffers(v->dec); if (v->adec) avcodec_flush_buffers(v->adec);
      v->base = v->pts + v->dur;                                       /* o laco continua no mesmo relogio */
      continue;
    }
    if (av_read_frame(v->fmt, v->pk) < 0) { avcodec_send_packet(v->dec, NULL); continue; }
    if (v->pk->stream_index == v->stream) { decode_alpha(v, v->pk); avcodec_send_packet(v->dec, v->pk); }
    av_packet_unref(v->pk);
  }
  return false;
}

static bool convert(TcbVTex *v) {
  if (!v->out) {
    v->w = v->fr->width; v->h = v->fr->height;
    if (v->w < 1 || v->h < 1 || v->w > 2048 || v->h > 2048) return false;
    v->out = malloc((size_t)v->w * v->h * 4);
    v->sws = sws_getContext(v->w, v->h, v->fr->format, v->w, v->h, AV_PIX_FMT_BGRA, SWS_POINT, NULL, NULL, NULL);
  }
  if (!v->out || !v->sws || v->fr->width != v->w || v->fr->height != v->h) return false;
  uint8_t *dst[4] = { (uint8_t *)v->out }; int line[4] = { v->w * 4 };       /* BGRA em memoria = ARGB num uint32 little-endian */
  sws_scale(v->sws, (const uint8_t *const *)v->fr->data, v->fr->linesize, 0, v->h, dst, line);
#if AV_HAVE_BIGENDIAN
  for (size_t i = 0, n = (size_t)v->w * v->h; i < n; i++) v->out[i] = av_bswap32(v->out[i]);
#endif
  if (v->mask && v->aw == v->w && v->ah == v->h)
    for (size_t i = 0, n = (size_t)v->w * v->h; i < n; i++) v->out[i] = (v->out[i] & 0x00FFFFFFu) | ((uint32_t)v->mask[i] << 24);
  return true;
}

bool tcb_vtex_supported(void) { return true; }

TcbVTex *tcb_vtex_open(const void *data, int len) {
  if (!data || len <= 0) return NULL;
  TcbVTex *v = calloc(1, sizeof *v);
  if (!v) return NULL;
  v->len = len; v->first = true;
  v->data = malloc((size_t)len);
  if (v->data) memcpy(v->data, data, (size_t)len);
  unsigned char *buf = av_malloc(16384);
  if (v->data && buf) v->io = avio_alloc_context(buf, 16384, 0, v, rd, NULL, sk);
  if (!v->io) { av_free(buf); tcb_vtex_close(v); return NULL; }
  v->fmt = avformat_alloc_context();
  if (v->fmt) v->fmt->pb = v->io;
  if (!v->fmt || avformat_open_input(&v->fmt, NULL, NULL, NULL) < 0 || avformat_find_stream_info(v->fmt, NULL) < 0) { tcb_vtex_close(v); return NULL; }
  v->stream = av_find_best_stream(v->fmt, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
  if (v->stream >= 0) v->dec = decoder(v->fmt->streams[v->stream]->codecpar);
  v->dur = 1.0 / 30;
  if (v->stream >= 0) { AVRational fps = v->fmt->streams[v->stream]->avg_frame_rate; if (fps.num > 0 && fps.den > 0) v->dur = av_q2d(av_inv_q(fps)); }
  v->fr = av_frame_alloc(); v->alpha = av_frame_alloc(); v->pk = av_packet_alloc();
  if (!v->dec || !v->fr || !v->alpha || !v->pk) { Log_w("video", "textura de video: formato sem decodificador"); tcb_vtex_close(v); return NULL; }
  return v;
}

const uint32_t *tcb_vtex_frame(TcbVTex *v, bool used, int *w, int *h) {
  if (!v || v->bad) return NULL;
  int64_t now = (int64_t)SystemClock_uptimeMillis();
  if (!v->first && used && !v->paused) { int64_t d = now - v->last; v->clock += d > 100 ? 100 : d; }
  v->last = now;
  if (!v->first && (!used || v->paused || v->clock < (v->pts + v->dur) * 1000.0)) return NULL;
  int n = 0;
  do { if (!next(v)) { v->bad = true; return NULL; } } while (!v->first && ++n < BEHIND && (v->pts + v->dur) * 1000.0 <= v->clock);
  v->first = false;
  if (!convert(v)) { v->bad = true; return NULL; }
  if (w) *w = v->w;
  if (h) *h = v->h;
  return v->out;
}

void tcb_vtex_pause(TcbVTex *v, bool paused) { if (v) v->paused = paused; }

void tcb_vtex_close(TcbVTex *v) {
  if (!v) return;
  if (v->sws) sws_freeContext(v->sws);
  if (v->dec) avcodec_free_context(&v->dec);
  if (v->adec) avcodec_free_context(&v->adec);
  if (v->fmt) avformat_close_input(&v->fmt);
  if (v->io) { av_freep(&v->io->buffer); avio_context_free(&v->io); }
  av_frame_free(&v->fr); av_frame_free(&v->alpha); av_packet_free(&v->pk);
  free(v->out); free(v->mask); free(v->data); free(v);
}
#else
bool tcb_vtex_supported(void) { return false; }
TcbVTex *tcb_vtex_open(const void *data, int len) { (void)data; (void)len; return NULL; }
const uint32_t *tcb_vtex_frame(TcbVTex *v, bool used, int *w, int *h) { (void)v; (void)used; (void)w; (void)h; return NULL; }
void tcb_vtex_pause(TcbVTex *v, bool paused) { (void)v; (void)paused; }
void tcb_vtex_close(TcbVTex *v) { (void)v; }
#endif
