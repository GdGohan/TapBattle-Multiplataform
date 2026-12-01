/* Player de video (overlay, toca 1 vez, D-012): PMF (sceMpeg) + mascara por spans + audio OGG pelo mixer.
 * STATUS: assinaturas sceMpeg* conferidas contra o pspmpeg.h do PSPSDK (pspdev/pspsdk, master).
 * v022: PMF lido pack a pack do arquivo (vc_read_packs), nao inteiro na RAM (7,6 MB no fhgb);
 *       writeback de cache apos copiar packs para o ring e apos cada sceMpegAvcDecode.
 * Compilacao PSP verificada com mipsel-gcc + headers do PSPSDK (Tools/mips_syntax_check.sh). Validar no PPSSPP (E3). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "android_psp.h"
#include "android_core.h"
#include "android_media.h"
#include "video_core.h"
#include "video_player.h"
#include "video_ffmpeg.h"

#ifdef __PSP__
#include <malloc.h>
#include <pspgu.h>
#include <pspmpeg.h>
#include <psputils.h>                /* sceKernelDcacheWritebackInvalidateRange */
#define VP_RING_PACKETS 128          /* packs de 2048 bytes no ring buffer (~256 KB) */
#define VP_TEX 512                   /* saida do decodificador: 512 de largura, ABGR 8888 */
typedef struct {
  SceMpeg mpeg;                      /* handle do libmpeg */
  SceMpegRingbuffer ring;
  SceMpegStream *vstream;
  SceMpegAu au; int hasPending;      /* AU lida mas ainda nao decodificada (espera o PTS) */
  void *esBuf;                       /* buffer elementar da AU (sceMpegMallocAvcEsBuf) */
  int hasFrame; SceInt32 init;
  void *mpegData, *ringData;
  uint64_t feedPos;                  /* cursor de leitura do PMF para o callback do ring (bytes) */
} PspMpeg;
#endif

typedef struct VideoPlayer {
  FILE *pmfFp; uint64_t pmfLen; int packs;      /* PMF fica no arquivo; packs lidos sob demanda */
  uint8_t hdr[2 * VC_PACK_SIZE]; size_t hdrLen; /* inicio do PMF para sceMpegQueryStreamOffset */
  VcSpan *spans; int nspans;
  MediaPlayer *audio;                /* OGG pelo mixer; relogio mestre quando existe */
  uint32_t fpsNum, fpsDen;
  uint32_t curFrame; int64_t startMs;
  int durationMs;                    /* duracao do audio; 0 = desconhecida */
  bool done;
  FfPlayer *ff;                      /* plataformas SDL: mp4 pelo FFmpeg (video_ffmpeg.c) em vez de PMF */
#ifdef __PSP__
  PspMpeg m;
  uint32_t *tex;                     /* ABGR 512x512: saida do sceMpegAvcDecode */
#endif
} VideoPlayer;

static uint8_t *read_all(const char *p, size_t *len) {
  FILE *f = fopen(p, "rb"); if (!f) return NULL;
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  uint8_t *b = n > 0 ? malloc((size_t)n) : NULL;
  if (!b || fread(b, 1, (size_t)n, f) != (size_t)n) { free(b); fclose(f); return NULL; }
  fclose(f); *len = (size_t)n; return b;
}

#ifdef __PSP__
/* Callback do ring buffer: le packs de 2048 bytes do arquivo PMF para o ring. Retorna quantos leu.
 * O Media Engine le o ring pela RAM, por isso o trecho copiado vai para a RAM antes (writeback). */
static SceInt32 ring_cb(ScePVoid pData, SceInt32 iNumPackets, ScePVoid pParam) {
  VideoPlayer *v = (VideoPlayer *)pParam;
  size_t n = vc_read_packs(v->pmfFp, &v->m.feedPos, v->pmfLen, (uint8_t *)pData, (size_t)iNumPackets);
  if (n) sceKernelDcacheWritebackInvalidateRange(pData, (unsigned int)(n * VC_PACK_SIZE));
  return (SceInt32)n;
}

static int g_mpegUsers;              /* sceMpegInit/Finish sao globais: contamos os players */

static int pspmpeg_open(VideoPlayer *v) {
  if (!g_mpegUsers && sceMpegInit() != 0) return -1;
  g_mpegUsers++;
  int memsz = sceMpegQueryMemSize(0);
  if (memsz <= 0) return -2;
  v->m.mpegData = memalign(64, memsz);
  int ringSz = sceMpegRingbufferQueryMemSize(VP_RING_PACKETS);
  if (!v->m.mpegData || ringSz <= 0) return -3;
  v->m.ringData = memalign(64, ringSz);
  if (!v->m.ringData) return -3;
  if (sceMpegRingbufferConstruct(&v->m.ring, VP_RING_PACKETS, v->m.ringData, ringSz, ring_cb, v) != 0) return -4;
  if (sceMpegCreate(&v->m.mpeg, v->m.mpegData, memsz, &v->m.ring, VP_TEX, 0, 0) != 0) return -5;
  v->m.feedPos = VC_PACK_SIZE;                                  /* stream comeca apos o cabecalho de 2048 */
  { SceInt32 off = 0; if (sceMpegQueryStreamOffset(&v->m.mpeg, v->hdr, &off) == 0 && off > 0) v->m.feedPos = (uint64_t)off; }
  v->m.vstream = sceMpegRegistStream(&v->m.mpeg, 0, 0);         /* stream 0 = video */
  if (!v->m.vstream) return -6;
  /* A AU precisa de um buffer elementar do libmpeg antes de sceMpegGetAvcAu (faltava: sem isto o
   * GetAvcAu nao tem onde entregar os dados e nenhum quadro e decodificado). */
  v->m.esBuf = sceMpegMallocAvcEsBuf(&v->m.mpeg);
  if (!v->m.esBuf || sceMpegInitAu(&v->m.mpeg, v->m.esBuf, &v->m.au) != 0) return -9;
  SceMpegAvcMode mode = { -1, SCE_MPEG_AVC_FORMAT_8888 };
  if (sceMpegAvcDecodeMode(&v->m.mpeg, &mode) != 0) return -7;
  v->tex = memalign(16, VP_TEX * VP_TEX * 4);
  if (!v->tex) return -8;
  int avail = sceMpegRingbufferAvailableSize(&v->m.ring);      /* enche o ring antes do 1o quadro */
  if (avail > 0) sceMpegRingbufferPut(&v->m.ring, avail, avail);
  return 0;
}

/* Decodifica quadros cujo PTS (90 kHz) ja chegou no relogio. Marca 'done' ao esgotar o stream. */
static void pspmpeg_pump(VideoPlayer *v, uint32_t nowMs) {
  int avail = sceMpegRingbufferAvailableSize(&v->m.ring);
  if (avail > 0) sceMpegRingbufferPut(&v->m.ring, avail, avail);
  for (int guard = 0; guard < 4; guard++) {
    if (!v->m.hasPending) {
      SceInt32 unk = 0;
      if (sceMpegGetAvcAu(&v->m.mpeg, v->m.vstream, &v->m.au, &unk) != 0) {
        if (v->m.feedPos + VC_PACK_SIZE > v->pmfLen) v->done = true;   /* sem AU e sem dados: fim */
        return;
      }
      v->m.hasPending = 1;
    }
    int64_t ptsMs = (int64_t)(((uint64_t)v->m.au.iPtsMSB << 32) | v->m.au.iPts) / 90;
    if (v->m.hasFrame && ptsMs > (int64_t)nowMs) return;          /* ainda nao e hora deste quadro */
    /* pBuffer e um ponteiro PARA o ponteiro do quadro de saida (o libmpeg/PPSSPP le o endereco dali). */
    void *out = v->tex;
    SceInt32 r = sceMpegAvcDecode(&v->m.mpeg, &v->m.au, VP_TEX, &out, &v->m.init);
    /* o quadro foi escrito pelo Media Engine: a GU le da RAM, entao descarrega a cache do trecho usado */
    sceKernelDcacheWritebackInvalidateRange(v->tex, (unsigned int)(VC_H * VP_TEX * 4));
    v->m.hasPending = 0; v->m.hasFrame = 1; v->curFrame++;
    if (r != 0) return;
  }
}

static void pspmpeg_close(VideoPlayer *v) {
  if (v->m.esBuf) { sceMpegFreeAvcEsBuf(&v->m.mpeg, v->m.esBuf); v->m.esBuf = NULL; }
  if (v->m.vstream) { sceMpegUnRegistStream(v->m.mpeg, v->m.vstream); sceMpegDelete(&v->m.mpeg); }
  if (v->m.ringData) { sceMpegRingbufferDestruct(&v->m.ring); free(v->m.ringData); }
  free(v->m.mpegData);
  if (g_mpegUsers > 0 && --g_mpegUsers == 0) sceMpegFinish();
}
#endif

/* Abre o video a partir do caminho que o jogo pediu (ex.: Story/fhgb.mp4). */
VideoPlayer *VideoPlayer_openGame(const char *gamePath) {
#ifndef __PSP__
  {                                  /* mp4 direto (FFmpeg), quando compilado com -DTCB_FFMPEG */
    FfPlayer *ff = ff_open(gamePath);
    if (ff) { VideoPlayer *fv = (VideoPlayer *)calloc(1, sizeof *fv); if (fv) { fv->ff = ff; return fv; } ff_close(ff); }
  }
#endif
  VcFs fs = vc_fs_stdio(); VcFiles f;
  if (vc_resolve(gamePath, &fs, &f) != VC_OK) return NULL;
  VideoPlayer *v = calloc(1, sizeof *v); if (!v) return NULL;
  v->pmfFp = fopen(f.pmf, "rb");
  if (!v->pmfFp) goto fail;
  fseek(v->pmfFp, 0, SEEK_END); long pmfSize = ftell(v->pmfFp); fseek(v->pmfFp, 0, SEEK_SET);
  if (pmfSize < (long)VC_PACK_SIZE || pmfSize % VC_PACK_SIZE) goto fail;
  v->pmfLen = (uint64_t)pmfSize;
  /* cabecalho (ate 4096 bytes) para validar 'PSMF' e para sceMpegQueryStreamOffset */
  v->hdrLen = (size_t)(pmfSize < 2 * VC_PACK_SIZE ? pmfSize : 2 * VC_PACK_SIZE);
  if (fread(v->hdr, 1, v->hdrLen, v->pmfFp) != v->hdrLen) goto fail;
  if (memcmp(v->hdr, "PSMF", 4) != 0) goto fail;
  fseek(v->pmfFp, 0, SEEK_SET);
  v->packs = (int)(v->pmfLen / VC_PACK_SIZE) - 1;

  v->spans = malloc(sizeof(VcSpan) * VC_W * VC_H / 2 + 1);
  if (!v->spans) goto fail;
  if (f.mask[0]) {
    size_t ml = 0; uint8_t *mask = read_all(f.mask, &ml);
    if (!mask || ml != (size_t)VC_W * VC_H) { free(mask); goto fail; }
    v->nspans = vc_mask_spans(mask, VC_W, VC_H, VC_MASK_THR, v->spans, VC_W * VC_H / 2);
    free(mask);
  } else v->nspans = vc_fullscreen_spans(v->spans, VC_H);
  if (v->nspans < 0) goto fail;

  v->fpsNum = 30000; v->fpsDen = 1001;
  if (f.ogg[0]) {
    v->audio = MediaPlayer_create(NULL, f.ogg);
    if (v->audio) { v->durationMs = MediaPlayer_getDuration(v->audio); MediaPlayer_start(v->audio); }
  }
  v->startMs = SystemClock_uptimeMillis();
#ifdef __PSP__
  if (pspmpeg_open(v) != 0) { pspmpeg_close(v); if (v->audio) MediaPlayer_release(v->audio); goto fail; }
#endif
  return v;
fail:
  if (v->audio) MediaPlayer_release(v->audio);
  if (v->pmfFp) fclose(v->pmfFp);
  free(v->spans); free(v);
  return NULL;
}

/* Relogio mestre: o audio quando existe; senao, o tempo de parede. */
static uint32_t video_now_ms(const VideoPlayer *v) {
  if (v->audio) return (uint32_t)MediaPlayer_getCurrentPosition(v->audio);
  return (uint32_t)(SystemClock_uptimeMillis() - v->startMs);
}

void VideoPlayer_update(VideoPlayer *v, uint32_t unusedNowMs) {
  (void)unusedNowMs;
  if (!v || v->done) return;
  if (v->ff) { ff_update(v->ff, unusedNowMs); v->done = ff_done(v->ff); return; }
  uint32_t t = video_now_ms(v);
#ifdef __PSP__
  pspmpeg_pump(v, t);
  if (v->m.hasFrame) { /* quadro novo esta em v->tex */ }
#else
  v->curFrame = vc_frame_at(t, v->fpsNum, v->fpsDen);           /* PC: so o relogio, sem decodificar */
#endif
  if (v->audio) { if (!MediaPlayer_isPlaying(v->audio) && t > 0) v->done = true; }
  else if (v->durationMs > 0 && (int)t >= v->durationMs) v->done = true;
#ifdef __PSP__
  (void)0;
#endif
}

bool VideoPlayer_done(const VideoPlayer *v) { return !v || v->done; }

void VideoPlayer_close(VideoPlayer *v) {
  if (!v) return;
  if (v->ff) { ff_close(v->ff); free(v); return; }
  if (v->audio) { MediaPlayer_stop(v->audio); MediaPlayer_release(v->audio); }
#ifdef __PSP__
  pspmpeg_close(v);
  free(v->tex);
#endif
  if (v->pmfFp) fclose(v->pmfFp);
  free(v->spans);
  free(v);
}

#ifdef __PSP__
void VideoPlayer_draw(const VideoPlayer *v) {
  if (!v || !v->tex || !v->m.hasFrame) return;
  typedef struct { float u, v; uint32_t color; float x, y, z; } GuVtx;    /* mesmo layout de GLVertex */
  GuVtx *vt = sceGuGetMemory(sizeof(GuVtx) * 2 * v->nspans);
  for (int i = 0; i < v->nspans; i++) {
    const VcSpan *s = &v->spans[i];
    GuVtx *a = &vt[2 * i], *b = a + 1;
    a->u = s->x0 / (float)VP_TEX; a->v = s->y / (float)VP_TEX;       a->color = 0xFFFFFFFF; a->x = s->x0; a->y = s->y;     a->z = 0;
    b->u = s->x1 / (float)VP_TEX; b->v = (s->y + 1) / (float)VP_TEX; b->color = 0xFFFFFFFF; b->x = s->x1; b->y = s->y + 1; b->z = 0;
  }
  sceGuTexMode(GU_PSM_8888, 0, 0, 0); sceGuTexImage(0, VP_TEX, VP_TEX, VP_TEX, v->tex);
  sceGuDrawArray(GU_SPRITES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 2 * v->nspans, 0, vt);
}
#else
void VideoPlayer_draw(const VideoPlayer *v) { (void)v; }   /* PC: sem decodificador */
#endif

const uint32_t *VideoPlayer_rgba(const VideoPlayer *v, int *w, int *h) { return (v && v->ff) ? ff_frame(v->ff, w, h) : NULL; }
