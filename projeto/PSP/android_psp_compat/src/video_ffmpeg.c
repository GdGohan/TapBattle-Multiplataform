/* video_ffmpeg.c - decodificador de video (mp4/h264 e o que o FFmpeg abrir) para as plataformas SDL (PC, Android, iOS...).
 * Opcional: so compila com -DTCB_FFMPEG e as bibliotecas libavformat/libavcodec/libswscale/libswresample/libavutil.
 * No PSP o video e PMF (video_psp.c + sceMpeg); aqui nao entra.
 *
 * Uma thread le/decodifica: audio -> AudioTrack (mixer da camada, bloqueia ate caber, o que dita o ritmo) e video -> um
 * quadro RGBA 480x272 (com barras pretas) publicado quando o relogio chega no PTS. A thread do jogo so le o ultimo quadro. */
#ifdef TCB_FFMPEG
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
#include <libswresample/swresample.h>
#include <libavutil/imgutils.h>
#include <libavutil/opt.h>
#include <libavutil/version.h>
#include "android_psp.h"
#include "video_ffmpeg.h"

#define OUT_W 480
#define OUT_H 272

struct FfPlayer {
  pthread_t th; bool threadOn;
  volatile bool stop, done;
  pthread_mutex_t mu;
  uint32_t front[OUT_W * OUT_H]; bool hasFrame;      /* ultimo quadro publicado (ABGR = bytes R,G,B,A) */
  int64_t startMs;
  char path[1024];
};

static int64_t now_ms(void) { return (int64_t)SystemClock_uptimeMillis(); }

static void *run(void *arg) {
  FfPlayer *p = (FfPlayer *)arg;
  AVFormatContext *fmt = NULL; AVCodecContext *vc = NULL, *ac = NULL; struct SwsContext *sws = NULL; struct SwrContext *swr = NULL;
  AVFrame *fr = av_frame_alloc(); AVPacket *pk = av_packet_alloc(); AudioTrack *track = NULL;
  uint8_t *rgba[4] = { NULL }; int rgbaLine[4] = { 0 }; int vs = -1, as = -1;
  uint32_t *canvas = (uint32_t *)calloc(OUT_W * OUT_H, 4);
  if (!fr || !pk || !canvas || avformat_open_input(&fmt, p->path, NULL, NULL) < 0) goto end;
  if (avformat_find_stream_info(fmt, NULL) < 0) goto end;
  vs = av_find_best_stream(fmt, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
  as = av_find_best_stream(fmt, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
  if (vs < 0) goto end;
  {
    const AVCodec *dec = avcodec_find_decoder(fmt->streams[vs]->codecpar->codec_id);
    if (!dec) goto end;
    vc = avcodec_alloc_context3(dec); avcodec_parameters_to_context(vc, fmt->streams[vs]->codecpar);
    if (avcodec_open2(vc, dec, NULL) < 0) goto end;
  }
  if (as >= 0) {
    const AVCodec *dec = avcodec_find_decoder(fmt->streams[as]->codecpar->codec_id);
    if (dec) {
      ac = avcodec_alloc_context3(dec); avcodec_parameters_to_context(ac, fmt->streams[as]->codecpar);
      if (avcodec_open2(ac, dec, NULL) < 0) { avcodec_free_context(&ac); ac = NULL; }
    }
    if (ac) {
#if LIBAVUTIL_VERSION_INT >= AV_VERSION_INT(57, 24, 100)
      AVChannelLayout out; av_channel_layout_default(&out, 2);
      if (swr_alloc_set_opts2(&swr, &out, AV_SAMPLE_FMT_S16, 44100, &ac->ch_layout, ac->sample_fmt, ac->sample_rate, 0, NULL) < 0) swr = NULL;
#else
      swr = swr_alloc_set_opts(NULL, AV_CH_LAYOUT_STEREO, AV_SAMPLE_FMT_S16, 44100,
                               ac->channel_layout ? ac->channel_layout : av_get_default_channel_layout(ac->channels),
                               ac->sample_fmt, ac->sample_rate, 0, NULL);
#endif
      if (swr && swr_init(swr) < 0) { swr_free(&swr); swr = NULL; }
      if (swr) { track = AudioTrack_new(44100, 2, 44100 * 4 / 4); if (track) AudioTrack_play(track); }
    }
  }
  /* escala para caber em 480x272 mantendo a proporcao */
  {
    int w = vc->width > 0 ? vc->width : OUT_W, h = vc->height > 0 ? vc->height : OUT_H;
    double s = (double)OUT_W / w < (double)OUT_H / h ? (double)OUT_W / w : (double)OUT_H / h;
    int dw = (int)(w * s) & ~1, dh = (int)(h * s) & ~1; if (dw < 2) dw = 2; if (dh < 2) dh = 2;
    sws = sws_getContext(w, h, vc->pix_fmt, dw, dh, AV_PIX_FMT_RGBA, SWS_BILINEAR, NULL, NULL, NULL);
    if (!sws || av_image_alloc(rgba, rgbaLine, dw, dh, AV_PIX_FMT_RGBA, 16) < 0) goto end;
    int ox = (OUT_W - dw) / 2, oy = (OUT_H - dh) / 2;
    p->startMs = now_ms();
    double vtb = av_q2d(fmt->streams[vs]->time_base);
    while (!p->stop && av_read_frame(fmt, pk) >= 0) {
      if (pk->stream_index == vs) {
        if (avcodec_send_packet(vc, pk) == 0) while (!p->stop && avcodec_receive_frame(vc, fr) == 0) {
          double pts = (fr->best_effort_timestamp != AV_NOPTS_VALUE ? fr->best_effort_timestamp : 0) * vtb;
          sws_scale(sws, (const uint8_t *const *)fr->data, fr->linesize, 0, vc->height, rgba, rgbaLine);
          memset(canvas, 0, OUT_W * OUT_H * 4);
          for (int y = 0; y < dh; y++) memcpy(canvas + (size_t)(oy + y) * OUT_W + ox, rgba[0] + (size_t)y * rgbaLine[0], (size_t)dw * 4);
          while (!p->stop && pts * 1000.0 > (double)(now_ms() - p->startMs) + 15.0) usleep(4000);   /* espera o PTS */
          pthread_mutex_lock(&p->mu); memcpy(p->front, canvas, OUT_W * OUT_H * 4); p->hasFrame = true; pthread_mutex_unlock(&p->mu);
        }
      } else if (pk->stream_index == as && ac && swr && track) {
        if (avcodec_send_packet(ac, pk) == 0) while (!p->stop && avcodec_receive_frame(ac, fr) == 0) {
          int maxOut = swr_get_out_samples(swr, fr->nb_samples) + 64; int16_t *buf = (int16_t *)malloc((size_t)maxOut * 4);
          if (buf) {
            int n = swr_convert(swr, (uint8_t **)&buf, maxOut, (const uint8_t **)fr->extended_data, fr->nb_samples);
            if (n > 0) AudioTrack_write(track, buf, n * 2);
            free(buf);
          }
        }
      }
      av_packet_unref(pk);
    }
  }
end:
  if (track) { AudioTrack_stop(track); AudioTrack_release(track); }
  if (sws) sws_freeContext(sws); if (swr) swr_free(&swr);
  if (rgba[0]) av_freep(&rgba[0]);
  if (vc) avcodec_free_context(&vc); if (ac) avcodec_free_context(&ac);
  if (fmt) avformat_close_input(&fmt);
  av_frame_free(&fr); av_packet_free(&pk); free(canvas);
  p->done = true;
  return NULL;
}

FfPlayer *ff_open(const char *path) {
  if (!path || !*path) return NULL;
  FILE *f = fopen(path, "rb"); if (!f) return NULL; fclose(f);
  FfPlayer *p = (FfPlayer *)calloc(1, sizeof *p); if (!p) return NULL;
  snprintf(p->path, sizeof p->path, "%s", path);
  pthread_mutex_init(&p->mu, NULL);
  if (pthread_create(&p->th, NULL, run, p) != 0) { free(p); return NULL; }
  p->threadOn = true; return p;
}
void ff_update(FfPlayer *p, uint32_t nowMs) { (void)p; (void)nowMs; }       /* a thread de decodificacao faz tudo */
bool ff_done(const FfPlayer *p) { return !p || p->done; }
const uint32_t *ff_frame(FfPlayer *p, int *w, int *h) {
  if (!p || !p->hasFrame) return NULL;
  if (w) *w = OUT_W; if (h) *h = OUT_H;
  return p->front;                                                           /* leitura sem trava: pior caso, 1 quadro rasgado */
}
void ff_close(FfPlayer *p) {
  if (!p) return;
  p->stop = true; if (p->threadOn) pthread_join(p->th, NULL);
  pthread_mutex_destroy(&p->mu); free(p);
}
#endif
