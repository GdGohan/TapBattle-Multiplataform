/* Mixer de audio por software (44.1 kHz estereo 16-bit) + MediaPlayer, SoundPool, AudioTrack.
 *
 * Arquitetura (rodada 11, causa do chiado da BGM no PPSSPP):
 *  - A thread de saida (tempo real) so MISTURA: nunca decodifica, nunca faz E/S, nunca usa o mutex
 *    global (log/Looper). Usa uma trava propria e curta: ap_plat_audio_lock().
 *  - Streams (MediaPlayer) sao decodificados ADIANTADO por um servico de decodificacao para um anel
 *    por voz (SRING quadros, ~370 ms). No PSP ele roda numa thread propria (prioridade entre a de
 *    audio e a principal); no PC/testes roda dentro de Audio_render antes de misturar.
 *  - O OGG/MP3 comprimido de ate AP_AUDIO_RAM_MAX bytes fica na RAM (as BGMs do jogo tem 40-510 KB):
 *    o decodificador nao le o Memory Stick, que fica ocupado por minutos com leituras de .pac.
 *    Arquivos maiores continuam em streaming do arquivo.
 *  - Reamostragem em ponto fixo 16.16 (o Allegrex nao tem FPU de precisao dupla; double era emulado).
 *  - Falta de dados num stream (underrun) vira silencio SO daquela voz, sem encerrar a faixa.
 */
#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "minimp3_ex.h"
#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

#if defined(TCB_NDS)
#define OUT_RATE 16000                 /* DS: mixagem em software no ARM9 + mmStream do ARM7 */
#define MIDI_RATE 16000
#else
#define OUT_RATE 44100
#endif
#define MAX_VOICES 32
#define BLK 512
#define SRING 16384                     /* quadros pre-decodificados por stream (~370 ms, 64 KB) */
#define FILL_CHUNK 2048                 /* quadros decodificados por passo do servico */
#ifndef AP_AUDIO_RAM_MAX
#define AP_AUDIO_RAM_MAX (1536 * 1024)  /* comprimido ate este tamanho fica na RAM */
#endif
#define MIX_CHUNK 1024

/* ======================= Fontes (arquivo ou memoria) ======================= */
typedef struct { FILE *fp; uint8_t *mem; long off, len, pos; bool own; } Sec;      /* janela [off, off+len) */
static size_t sec_read(void *buf, size_t n, Sec *s) {
  if (s->pos >= s->len) return 0; if ((long)n > s->len - s->pos) n = (size_t)(s->len - s->pos);
  if (s->mem) { memcpy(buf, s->mem + s->off + s->pos, n); s->pos += (long)n; return n; }
  fseek(s->fp, s->off + s->pos, SEEK_SET); size_t r = fread(buf, 1, n, s->fp); s->pos += (long)r; return r;
}
static void sec_close(Sec *s) { if (s->own) { if (s->mem) free(s->mem); else if (s->fp) fclose(s->fp); } s->mem = NULL; s->fp = NULL; }
/* Cria a fonte: le para a RAM se couber (e fecha o FILE se for nosso); senao usa o FILE. */
static Sec src_make(FILE *fp, long off, long len, bool ownFp) {
  Sec s = { fp, NULL, off, len, 0, ownFp };
  if (len > 0 && len <= AP_AUDIO_RAM_MAX) {
    uint8_t *m = malloc((size_t)len);
    if (m) {
      fseek(fp, off, SEEK_SET);
      if (fread(m, 1, (size_t)len, fp) == (size_t)len) { if (ownFp) fclose(fp); s.fp = NULL; s.mem = m; s.off = 0; s.own = true; return s; }
      free(m);
    }
  }
  return s;
}

/* ======================= Decoders ======================= */
typedef struct Decoder Decoder;
struct Decoder {
  int  (*read)(Decoder *d, int16_t *out, int frames);   /* estereo intercalado; 0 = fim */
  bool (*seek)(Decoder *d, int64_t frame);
  void (*close)(Decoder *d);
  int rate; int64_t total;                              /* total < 0: desconhecido */
};

/* ---- WAV ---- */
typedef struct { Decoder d; Sec s; long dataOff, dataLen; int ch, bits, bpf; } WavDec;
static int wav_read(Decoder *d, int16_t *out, int frames) {
  WavDec *w = (WavDec *)d; uint8_t tmp[BLK * 8]; int done = 0;
  while (done < frames) {
    int want = frames - done; if (want > BLK) want = BLK;
    long left = (w->dataLen - (w->s.pos - w->dataOff)) / w->bpf; if (left <= 0) break; if (want > left) want = (int)left;
    w->s.pos = w->s.pos < w->dataOff ? w->dataOff : w->s.pos;
    size_t r = sec_read(tmp, (size_t)want * w->bpf, &w->s); int got = (int)(r / w->bpf); if (got <= 0) break;
    for (int i = 0; i < got; i++) {
      int16_t v[2]; const uint8_t *p = tmp + (size_t)i * w->bpf; int bytes = w->bits / 8;
      for (int c = 0; c < (w->ch > 1 ? 2 : 1); c++) {
        const uint8_t *q = p + c * bytes; int16_t s16;
        if (w->bits == 8) s16 = (int16_t)(((int)q[0] - 128) << 8); else if (w->bits == 16) s16 = (int16_t)(q[0] | q[1] << 8);
        else if (w->bits == 24) s16 = (int16_t)(q[1] | q[2] << 8); else s16 = (int16_t)(q[2] | q[3] << 8);
        v[c] = s16;
      }
      if (w->ch == 1) v[1] = v[0];
      out[(done + i) * 2] = v[0]; out[(done + i) * 2 + 1] = v[1];
    }
    done += got; if (got < want) break;
  }
  return done;
}
static bool wav_seek(Decoder *d, int64_t f) { WavDec *w = (WavDec *)d; if (f < 0) f = 0; if (f > d->total) f = d->total; w->s.pos = w->dataOff + (long)f * w->bpf; return true; }
static void wav_close(Decoder *d) { WavDec *w = (WavDec *)d; sec_close(&w->s); free(w); }
static Decoder *wav_open(Sec src) {
  WavDec *w = calloc(1, sizeof *w); if (!w) return NULL; w->s = src; w->s.pos = 0;
  uint8_t h[12]; if (sec_read(h, 12, &w->s) != 12 || memcmp(h, "RIFF", 4) || memcmp(h + 8, "WAVE", 4)) { free(w); return NULL; }
  int fmt = 0, rate = 0; bool haveFmt = false, haveData = false;
  while (!haveData) {
    uint8_t ch[8]; if (sec_read(ch, 8, &w->s) != 8) break; uint32_t sz = ch[4] | ch[5] << 8 | ch[6] << 16 | (uint32_t)ch[7] << 24;
    if (!memcmp(ch, "fmt ", 4) && sz >= 16) {
      uint8_t f[40]; uint32_t rd = sz < sizeof f ? sz : (uint32_t)sizeof f; if (sec_read(f, rd, &w->s) != rd) break;
      fmt = f[0] | f[1] << 8; w->ch = f[2] | f[3] << 8; rate = f[4] | f[5] << 8 | f[6] << 16 | f[7] << 24; w->bits = f[14] | f[15] << 8;
      if (fmt == 0xFFFE && rd >= 26) fmt = f[24] | f[25] << 8;
      w->s.pos += (long)sz - (long)rd + (sz & 1); haveFmt = true;
    } else if (!memcmp(ch, "data", 4)) { w->dataOff = w->s.pos; w->dataLen = sz; if (w->dataOff + w->dataLen > w->s.len) w->dataLen = w->s.len - w->dataOff; haveData = true; }
    else w->s.pos += (long)sz + (sz & 1);
  }
  if (!haveFmt || !haveData || fmt != 1 || w->ch < 1 || (w->bits != 8 && w->bits != 16 && w->bits != 24 && w->bits != 32) || rate <= 0) { free(w); return NULL; }
  w->bpf = w->ch * w->bits / 8; w->d.rate = rate; w->d.total = w->dataLen / w->bpf; w->s.pos = w->dataOff;
  w->d.read = wav_read; w->d.seek = wav_seek; w->d.close = wav_close; return &w->d;
}

/* ---- OGG Vorbis ---- */
typedef struct { Decoder d; stb_vorbis *v; Sec s; } OggDec;
static int ogg_read(Decoder *d, int16_t *out, int frames) { OggDec *o = (OggDec *)d; return stb_vorbis_get_samples_short_interleaved(o->v, 2, out, frames * 2); }
static bool ogg_seek(Decoder *d, int64_t f) { return stb_vorbis_seek(((OggDec *)d)->v, (unsigned)(f < 0 ? 0 : f)) != 0; }
static void ogg_close(Decoder *d) { OggDec *o = (OggDec *)d; stb_vorbis_close(o->v); sec_close(&o->s); free(o); }
static Decoder *ogg_open(Sec src) {
  int err = 0; stb_vorbis *v;
  if (src.mem) v = stb_vorbis_open_memory(src.mem + src.off, (int)src.len, &err, NULL);
  else { fseek(src.fp, src.off, SEEK_SET); v = stb_vorbis_open_file_section(src.fp, src.own, &err, NULL, (unsigned)src.len); }
  if (!v) return NULL;
  OggDec *o = calloc(1, sizeof *o); if (!o) { if (!src.mem && src.own) src.own = false; stb_vorbis_close(v); return NULL; }
  o->v = v; o->s = src; if (!src.mem) o->s.own = false;   /* o stb_vorbis fecha o FILE (close_on_free) */
  o->d.rate = (int)stb_vorbis_get_info(v).sample_rate; o->d.total = stb_vorbis_stream_length_in_samples(v);
  o->d.read = ogg_read; o->d.seek = ogg_seek; o->d.close = ogg_close; return &o->d;
}

/* ---- MP3 (minimp3_ex, streaming por callbacks, seek por byte) ---- */
typedef struct { Decoder d; mp3dec_ex_t ex; mp3dec_io_t io; Sec s; int ch; } Mp3Dec;
static size_t mp3_rd(void *buf, size_t n, void *u) { return sec_read(buf, n, &((Mp3Dec *)u)->s); }
static int mp3_sk(uint64_t pos, void *u) { Mp3Dec *m = u; m->s.pos = (long)pos; return 0; }
static int mp3_read(Decoder *d, int16_t *out, int frames) {
  Mp3Dec *m = (Mp3Dec *)d; int got = 0;
  if (m->ch == 2) { got = (int)(mp3dec_ex_read(&m->ex, out, (size_t)frames * 2) / 2); }
  else { int16_t tmp[BLK]; while (got < frames) { int n = frames - got; if (n > BLK) n = BLK; size_t r = mp3dec_ex_read(&m->ex, tmp, (size_t)n); if (!r) break;
           for (size_t i = 0; i < r; i++) { out[(got + i) * 2] = out[(got + i) * 2 + 1] = tmp[i]; } got += (int)r; if ((int)r < n) break; } }
  return got;
}
static bool mp3_seek(Decoder *d, int64_t f) { Mp3Dec *m = (Mp3Dec *)d; return mp3dec_ex_seek(&m->ex, (uint64_t)(f < 0 ? 0 : f) * m->ch) == 0; }
static void mp3_close(Decoder *d) { Mp3Dec *m = (Mp3Dec *)d; mp3dec_ex_close(&m->ex); sec_close(&m->s); free(m); }
static Decoder *mp3_open(Sec src) {
  Mp3Dec *m = calloc(1, sizeof *m); if (!m) return NULL; m->s = src; m->s.pos = 0;
  m->io.read = mp3_rd; m->io.read_data = m; m->io.seek = mp3_sk; m->io.seek_data = m;
  if (mp3dec_ex_open_cb(&m->ex, &m->io, MP3D_SEEK_TO_BYTE)) { free(m); return NULL; }
  m->ch = m->ex.info.channels > 1 ? 2 : 1; m->d.rate = m->ex.info.hz;
  m->d.total = m->ex.samples ? (int64_t)(m->ex.samples / (m->ex.info.channels ? m->ex.info.channels : 1)) : -1;
  m->d.read = mp3_read; m->d.seek = mp3_seek; m->d.close = mp3_close; return &m->d;
}
/* Abre pelo magic number. Em falha NAO libera a fonte (o chamador decide). */
#include "midi_dec.h"
static Decoder *dec_open(Sec src) {
  uint8_t m[4] = {0}; Sec s = src; s.pos = 0; sec_read(m, 4, &s);
  if (!memcmp(m, "MThd", 4)) return midi_open(src);
  if (!memcmp(m, "RIFF", 4)) return wav_open(src);
  if (!memcmp(m, "OggS", 4)) return ogg_open(src);
  return mp3_open(src);
}

/* ======================= Vozes ======================= */
typedef enum { VK_NONE, VK_STREAM, VK_PCM, VK_RING } VKind;
typedef struct { int16_t *data; int64_t frames; int rate; int mono; } Pcm;   /* mono: 1 amostra por quadro (L == R no arquivo) */
typedef struct Voice {
  VKind kind; bool playing, loopForever, finished, primed; int loopsLeft;
  float vl, vr, pitch; uint32_t gen, seq;
  /* STREAM: o Decoder pertence ao servico de decodificacao; a API so pede comandos (seekReq/cmd). */
  Decoder *dec; int16_t *sring; int sr, sw, scount; bool eof, busy, closing, rewind; uint32_t cmd; int64_t seekReq, consumed;
  Pcm *pcm; int64_t pcmPos; void *owner;                                       /* PCM (SoundPool) */
  int16_t *ring; int ringCap, ringR, ringW, ringCount; bool drainStop;        /* RING (AudioTrack) */
  int16_t a[2], b[2]; uint32_t frac; int rate;
  void (*onEnd)(struct Voice *v, void *u); void *onEndUser;
} Voice;
static Voice g_v[MAX_VOICES]; static uint32_t g_gen = 1, g_seq; static float g_master = 1.f;
static Handler *g_audioHandler;
static volatile bool g_decThreaded;     /* true: uma thread chama Audio_decodeService(); false: Audio_render chama */
static ApSem g_decSem;

static Voice *voice_alloc(VKind k, int rate) {
  for (int i = 0; i < MAX_VOICES; i++) if (g_v[i].kind == VK_NONE) {
    Voice *v = &g_v[i]; memset(v, 0, sizeof *v); v->kind = k; v->vl = v->vr = 1.f; v->pitch = 1.f; v->gen = g_gen++; v->seq = g_seq++; v->rate = rate; v->seekReq = -1; return v;
  }
  return NULL;
}
static void voice_finish_free(Voice *v) {
  if (v->kind == VK_STREAM) { if (v->dec) v->dec->close(v->dec); free(v->sring); }
  if (v->kind == VK_RING) free(v->ring);
  memset(v, 0, sizeof *v);
}
/* Com a trava de audio. Um stream em decodificacao (busy) e liberado pelo servico ao terminar. */
static void voice_free(Voice *v) {
  if (v->kind == VK_STREAM && v->busy) { v->closing = true; v->playing = false; v->onEnd = NULL; return; }
  voice_finish_free(v);
}
/* Descarta o que foi pre-decodificado e pede ao servico para reposicionar o decoder. */
static void stream_command_seek(Voice *v, int64_t frame) {
  v->sr = v->sw = v->scount = 0; v->eof = false; v->rewind = false; v->seekReq = frame < 0 ? 0 : frame; v->cmd++; v->primed = false; v->frac = 0;
  v->consumed = v->seekReq;
}

/* 1 = quadro lido; 0 = sem dados agora (underrun/anel vazio); -1 = fim dos dados. */
static int next_frame(Voice *v, int16_t out[2]) {
  switch (v->kind) {
    case VK_STREAM:
      if (v->scount == 0) return v->eof ? -1 : 0;
      out[0] = v->sring[v->sr * 2]; out[1] = v->sring[v->sr * 2 + 1]; v->sr = (v->sr + 1) % SRING; v->scount--; v->consumed++; return 1;
    case VK_PCM:
      if (v->pcmPos >= v->pcm->frames) {
        if (v->pcm->frames > 0 && (v->loopForever || v->loopsLeft > 0)) { if (!v->loopForever) v->loopsLeft--; v->pcmPos = 0; }
        else return -1;
      }
      if (v->pcm->mono) out[0] = out[1] = v->pcm->data[v->pcmPos]; else { out[0] = v->pcm->data[v->pcmPos * 2]; out[1] = v->pcm->data[v->pcmPos * 2 + 1]; } v->pcmPos++; return 1;
    case VK_RING:
      if (v->ringCount == 0) return 0;
      out[0] = v->ring[v->ringR * 2]; out[1] = v->ring[v->ringR * 2 + 1]; v->ringR = (v->ringR + 1) % v->ringCap; v->ringCount--; return 1;
    default: return -1;
  }
}

/* ======================= Servico de decodificacao ======================= */
static int16_t g_dtmp[FILL_CHUNK * 2];   /* protegido por g_svcRunning: so um servico roda por vez */
static bool g_svcRunning;
bool Audio_decodeService(void) {
  bool did = false;
  ap_plat_audio_lock();
  if (g_svcRunning) { ap_plat_audio_unlock(); return false; }
  g_svcRunning = true;
  ap_plat_audio_unlock();
  for (int i = 0; i < MAX_VOICES; i++) {
    ap_plat_audio_lock();
    Voice *v = &g_v[i];
    if (v->kind != VK_STREAM || v->busy || v->closing || !v->dec) { ap_plat_audio_unlock(); continue; }
    int64_t seek = v->seekReq; bool rew = v->rewind;
    bool need = seek >= 0 || rew || (!v->eof && v->scount <= SRING - FILL_CHUNK && (v->playing || v->scount < FILL_CHUNK * 2));
    if (!need) { ap_plat_audio_unlock(); continue; }
    v->busy = true; v->seekReq = -1; v->rewind = false;
    uint32_t cmd = v->cmd, gen = v->gen; Decoder *d = v->dec; bool loop = v->loopForever;
    int room = SRING - v->scount; if (room > FILL_CHUNK) room = FILL_CHUNK;
    ap_plat_audio_unlock();

    if (seek >= 0 || rew) d->seek(d, seek >= 0 ? seek : 0);
    int got = 0, wraps = 0; bool eof = false;
    while (got < room) {
      int r = d->read(d, g_dtmp + got * 2, room - got);
      if (r > 0) { got += r; continue; }
      if (loop && wraps++ < 2 && d->seek(d, 0)) continue;      /* loop: volta ao inicio (limite evita laco em arquivo vazio) */
      eof = true; break;
    }

    ap_plat_audio_lock();
    v->busy = false;
    if (v->closing) voice_finish_free(v);
    else if (v->gen == gen && v->cmd == cmd) {            /* nenhum comando chegou durante a decodificacao */
      for (int k = 0; k < got && v->scount < SRING; k++) {
        v->sring[v->sw * 2] = g_dtmp[k * 2]; v->sring[v->sw * 2 + 1] = g_dtmp[k * 2 + 1]; v->sw = (v->sw + 1) % SRING; v->scount++;
      }
      if (eof) v->eof = true;
      did = did || got > 0 || eof;
    }
    ap_plat_audio_unlock();
  }
  ap_plat_audio_lock(); g_svcRunning = false; ap_plat_audio_unlock();
  return did;
}
/* Laco da thread de decodificacao (platform_psp.c). Acorda a cada bloco de audio ou a cada 10 ms. */
void Audio_decodeThreadLoop(volatile int *running) {
  if (!g_decSem) g_decSem = ap_plat_sem_create(0);
  g_decThreaded = true;
  while (*running) { if (!Audio_decodeService()) ap_plat_sem_wait(g_decSem, 10); }
  g_decThreaded = false;
}

/* ======================= Mixer ======================= */
void Audio_setMasterVolume(float v) { g_master = v < 0 ? 0 : v > 1 ? 1 : v; }
static int32_t g_acc[MIX_CHUNK * 2];
static void voice_ended(Voice *v);
static void mix_chunk(int16_t *out, int frames) {
  memset(g_acc, 0, (size_t)frames * 2 * sizeof g_acc[0]);
  ap_plat_audio_lock();
  for (int i = 0; i < MAX_VOICES; i++) {
    Voice *v = &g_v[i]; if (v->kind == VK_NONE || !v->playing || v->closing) continue;
    uint32_t step = (uint32_t)((float)v->rate * v->pitch * (65536.0f / OUT_RATE) + 0.5f); if (!step) step = 1;
    int32_t lv = (int32_t)(v->vl * g_master * 256.0f + 0.5f), rv = (int32_t)(v->vr * g_master * 256.0f + 0.5f);
    bool ended = false;
    for (int n = 0; n < frames; n++) {
      if (!v->primed) {
        int r = next_frame(v, v->a);
        if (r == 0) break;                                    /* sem dados agora: silencio no resto do bloco */
        if (r < 0) { ended = true; break; }
        if (next_frame(v, v->b) <= 0) { v->b[0] = v->a[0]; v->b[1] = v->a[1]; }
        v->primed = true; v->frac = 0;
      }
      int32_t f15 = (int32_t)(v->frac >> 1);                  /* 0..32767: (b-a)*f15 cabe em 32 bits */
      int32_t l = v->a[0] + (((v->b[0] - v->a[0]) * f15) >> 15), r = v->a[1] + (((v->b[1] - v->a[1]) * f15) >> 15);
      g_acc[n * 2] += (l * lv) >> 8; g_acc[n * 2 + 1] += (r * rv) >> 8;
      v->frac += step;
      while (v->frac >= 65536u) {
        v->frac -= 65536u; v->a[0] = v->b[0]; v->a[1] = v->b[1];
        int k = next_frame(v, v->b);
        if (k == 0) { v->primed = false; break; }
        if (k < 0) { ended = true; break; }
      }
      if (ended || !v->primed) break;
    }
    if (v->kind == VK_RING && v->drainStop && v->ringCount == 0) { v->playing = false; v->drainStop = false; v->primed = false; }
    if (ended) voice_ended(v);
  }
  ap_plat_audio_unlock();
  for (int n = 0; n < frames * 2; n++) { int32_t s = g_acc[n]; out[n] = (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s); }
}
void Audio_render(int16_t *out, int frames) {
  if (!g_decThreaded) Audio_decodeService();
  for (int done = 0; done < frames; ) { int n = frames - done; if (n > MIX_CHUNK) n = MIX_CHUNK; mix_chunk(out + done * 2, n); done += n; }
  if (g_decThreaded && g_decSem) ap_plat_sem_post(g_decSem);
}

/* ======================= MediaPlayer ======================= */
struct MediaPlayer {
  Voice *voice; uint32_t gen; bool prepared, looping, hasSource, errored; float vl, vr;
  MediaPlayer_Listener onComplete, onPrepared, onSeek; void *uComplete, *uPrepared, *uSeek;
  MediaPlayer_ErrorListener onError; void *uError; Context *ctx;
};
#define MAX_MP 64
static MediaPlayer *g_mps[MAX_MP];
static bool mp_alive(const MediaPlayer *mp) { for (int i = 0; i < MAX_MP; i++) if (g_mps[i] == mp) return true; return false; }
static Handler *audio_handler(void) { if (!g_audioHandler) g_audioHandler = Handler_new(Looper_getMainLooper()); return g_audioHandler; }
MediaPlayer *MediaPlayer_new(void) {
  MediaPlayer *mp = calloc(1, sizeof *mp); if (!mp) return NULL; mp->vl = mp->vr = 1.f;
  bool reg = false;
  ap_plat_audio_lock(); for (int i = 0; i < MAX_MP; i++) if (!g_mps[i]) { g_mps[i] = mp; reg = true; break; } ap_plat_audio_unlock();
  if (!reg) { free(mp); Log_e("MediaPlayer", "limite de MediaPlayers"); return NULL; } return mp;
}
static void fire_complete(void *u) { MediaPlayer *mp = u; if (mp_alive(mp) && mp->onComplete) mp->onComplete(mp, mp->uComplete); }
/* Fim de dados de uma voz (com a trava de audio, na thread de audio). */
static void voice_ended(Voice *v) {
  v->playing = false; v->finished = true; v->primed = false;
  if (v->onEnd) v->onEnd(v, v->onEndUser);
  if (v->kind == VK_PCM) voice_free(v);                    /* efeitos sonoros liberam o slot */
}
static void mp_voice_ended(Voice *v, void *u) { (void)v; Handler_post(audio_handler(), fire_complete, u); }     /* callback roda na thread principal */
static bool attach(MediaPlayer *mp, FILE *fp, long off, long len, bool own) {
  Sec src = src_make(fp, off, len, own);
  Decoder *d = dec_open(src);
  if (!d) { sec_close(&src); mp->errored = true; if (mp->onError) mp->onError(mp, 1, -1004, mp->uError); Log_e("MediaPlayer", "formato de audio nao suportado (WAV/OGG/MP3)"); return false; }
  int16_t *ring = malloc((size_t)SRING * 4);
  if (!ring) { d->close(d); Log_e("MediaPlayer", "sem memoria para o anel de audio"); return false; }
  ap_plat_audio_lock();
  Voice *v = voice_alloc(VK_STREAM, d->rate);
  if (!v) { ap_plat_audio_unlock(); d->close(d); free(ring); Log_e("MediaPlayer", "sem vozes livres"); return false; }
  v->dec = d; v->sring = ring; v->vl = mp->vl; v->vr = mp->vr; v->loopForever = mp->looping; v->onEnd = mp_voice_ended; v->onEndUser = mp;
  mp->voice = v; mp->gen = v->gen; mp->hasSource = true; mp->prepared = false; ap_plat_audio_unlock();
  if (!g_decThreaded) Audio_decodeService();                 /* pre-carrega (no PSP a thread faz isso) */
  return true;
}
static Voice *V(const MediaPlayer *mp) { return (mp && mp->voice && mp->voice->gen == mp->gen && mp->voice->kind == VK_STREAM && !mp->voice->closing) ? mp->voice : NULL; }
#if defined(TCB_NDS)
/* NDS: a musica toca a versao MIDI (bgm_NN.mid ao lado do bgm_NN.ogg): o ogg decodificado nao cabe nem na RAM nem na CPU do DS. */
static bool nds_mid_path(const char *p, char *out, size_t n) {
  size_t l = p ? strlen(p) : 0; if (l < 5 || l + 1 > n || strcmp(p + l - 4, ".ogg")) return false;
  memcpy(out, p, l - 4); memcpy(out + l - 4, ".mid", 5);
  FILE *f = fopen(out, "rb"); if (!f) return false; fclose(f); return true;
}
#endif
bool MediaPlayer_setDataSource(MediaPlayer *mp, const char *path) {
  if (!mp) return false;
#if defined(TCB_NDS)
  { char mid[600]; if (nds_mid_path(path, mid, sizeof mid)) path = mid; }
#endif
  MediaPlayer_reset(mp); FILE *fp = fopen(path, "rb"); if (!fp) { Log_ef("MediaPlayer", "nao abriu %s", path); mp->errored = true; return false; }
  fseek(fp, 0, SEEK_END); long len = ftell(fp); return attach(mp, fp, 0, len, true);
}
bool MediaPlayer_setDataSourceFd(MediaPlayer *mp, const AssetFileDescriptor *fd) {
  if (!mp) return false;
  MediaPlayer_reset(mp); if (!fd || !fd->fp) return false;
  long len = fd->length;
  if (len < 0) { long cur = ftell(fd->fp); fseek(fd->fp, 0, SEEK_END); len = ftell(fd->fp) - fd->startOffset; fseek(fd->fp, cur, SEEK_SET); }
#if defined(TCB_NDS)
  { char mid[600]; if (fd->path[0] && nds_mid_path(fd->path, mid, sizeof mid)) { FILE *mf = fopen(mid, "rb"); if (mf) { fseek(mf, 0, SEEK_END); long ml = ftell(mf); return attach(mp, mf, 0, ml, true); } } }
#endif
  /* O FILE e do chamador (fecha logo apos o prepare): copiamos para a RAM; se nao couber, reabrimos pelo caminho. */
  if (len <= AP_AUDIO_RAM_MAX) return attach(mp, fd->fp, fd->startOffset, len, false);
  if (fd->path[0]) { FILE *own = fopen(fd->path, "rb"); if (own) return attach(mp, own, fd->startOffset, len, true); }
  return attach(mp, fd->fp, fd->startOffset, len, false);
}
bool MediaPlayer_setDataSourceAsset(MediaPlayer *mp, const AssetFileDescriptor *fd) {
  if (!mp || !fd || !fd->path[0]) return false;
  return MediaPlayer_setDataSource(mp, fd->path);
}
MediaPlayer *MediaPlayer_create(Context *ctx, const char *path) {
  MediaPlayer *mp = MediaPlayer_new(); if (!mp) return NULL; mp->ctx = ctx;
  FILE *fp = ctx ? AssetManager_open(Context_getAssets(ctx), path) : NULL; if (!fp) fp = fopen(path, "rb");
  if (!fp) { Log_ef("MediaPlayer", "create: nao achou %s", path); MediaPlayer_release(mp); return NULL; }
  fseek(fp, 0, SEEK_END); long len = ftell(fp);
  if (!attach(mp, fp, 0, len, true)) { MediaPlayer_release(mp); return NULL; }
  mp->prepared = true; return mp;                      /* create() ja devolve preparado */
}
bool MediaPlayer_prepare(MediaPlayer *mp) { if (!V(mp)) return false; mp->prepared = true; return true; }
static void fire_prepared(void *u) { MediaPlayer *mp = u; if (mp_alive(mp) && mp->onPrepared) mp->onPrepared(mp, mp->uPrepared); }
void MediaPlayer_prepareAsync(MediaPlayer *mp) { if (!mp) return; mp->prepared = V(mp) != NULL; Handler_post(audio_handler(), fire_prepared, mp); }
void MediaPlayer_start(MediaPlayer *mp) {
  ap_plat_audio_lock(); Voice *v = V(mp);
  if (v) { if (v->finished) { stream_command_seek(v, 0); v->finished = false; } v->playing = true; }
  ap_plat_audio_unlock();
}
void MediaPlayer_pause(MediaPlayer *mp) { ap_plat_audio_lock(); Voice *v = V(mp); if (v) v->playing = false; ap_plat_audio_unlock(); }
void MediaPlayer_stop(MediaPlayer *mp) {
  ap_plat_audio_lock(); Voice *v = V(mp); if (v) { v->playing = false; v->finished = false; stream_command_seek(v, 0); } ap_plat_audio_unlock();
}
void MediaPlayer_reset(MediaPlayer *mp) {
  if (!mp) return;
  ap_plat_audio_lock(); Voice *v = V(mp); if (v) voice_free(v); mp->voice = NULL; mp->prepared = false; mp->hasSource = false; ap_plat_audio_unlock();
}
void MediaPlayer_release(MediaPlayer *mp) {
  if (!mp) return; MediaPlayer_reset(mp); ap_plat_audio_lock();
  for (int i = 0; i < MAX_MP; i++) if (g_mps[i] == mp) g_mps[i] = NULL;
  ap_plat_audio_unlock(); if (g_audioHandler) Handler_removeCallbacks(g_audioHandler, fire_complete, mp), Handler_removeCallbacks(g_audioHandler, fire_prepared, mp);
  free(mp);
}
bool MediaPlayer_isPlaying(const MediaPlayer *mp) { ap_plat_audio_lock(); Voice *v = V(mp); bool p = v && v->playing; ap_plat_audio_unlock(); return p; }
void MediaPlayer_setLooping(MediaPlayer *mp, bool l) {
  if (!mp) return; mp->looping = l; ap_plat_audio_lock(); Voice *v = V(mp);
  if (v) { v->loopForever = l; if (l && v->eof) { v->eof = false; v->rewind = true; } }   /* ja tinha chegado ao fim: continua do inicio */
  ap_plat_audio_unlock();
}
static void fire_seek(void *u) { MediaPlayer *mp = u; if (mp_alive(mp) && mp->onSeek) mp->onSeek(mp, mp->uSeek); }
void MediaPlayer_seekTo(MediaPlayer *mp, int ms) {
  if (!mp) return;
  ap_plat_audio_lock(); Voice *v = V(mp);
  if (v) { stream_command_seek(v, (int64_t)ms * v->rate / 1000); v->finished = false; }
  ap_plat_audio_unlock(); Handler_post(audio_handler(), fire_seek, mp);
}
int MediaPlayer_getDuration(const MediaPlayer *mp) {
  ap_plat_audio_lock(); Voice *v = V(mp); int r = (v && v->dec && v->dec->total >= 0 && v->rate > 0) ? (int)(v->dec->total * 1000 / v->rate) : 0; ap_plat_audio_unlock(); return r;
}
int MediaPlayer_getCurrentPosition(const MediaPlayer *mp) {
  ap_plat_audio_lock(); Voice *v = V(mp); int r = 0;
  if (v && v->rate > 0) { int64_t c = v->consumed; if (v->dec && v->dec->total > 0) c %= v->dec->total; r = (int)(c * 1000 / v->rate); }
  ap_plat_audio_unlock(); return r;
}
void MediaPlayer_setVolume(MediaPlayer *mp, float l, float r) { if (!mp) return; mp->vl = l; mp->vr = r; ap_plat_audio_lock(); Voice *v = V(mp); if (v) { v->vl = l; v->vr = r; } ap_plat_audio_unlock(); }
void MediaPlayer_setOnCompletionListener(MediaPlayer *mp, MediaPlayer_Listener l, void *u) { if (mp) { mp->onComplete = l; mp->uComplete = u; } }
void MediaPlayer_setOnPreparedListener(MediaPlayer *mp, MediaPlayer_Listener l, void *u) { if (mp) { mp->onPrepared = l; mp->uPrepared = u; } }
void MediaPlayer_setOnSeekCompleteListener(MediaPlayer *mp, MediaPlayer_Listener l, void *u) { if (mp) { mp->onSeek = l; mp->uSeek = u; } }
void MediaPlayer_setOnErrorListener(MediaPlayer *mp, MediaPlayer_ErrorListener l, void *u) { if (mp) { mp->onError = l; mp->uError = u; } }

/* ======================= SoundPool ======================= */
#define SP_MAX_SOUNDS 128
#define SP_MAX_FRAMES (OUT_RATE * 20)           /* ~20 s por efeito (limita RAM) */
struct SoundPool { Pcm snd[SP_MAX_SOUNDS]; int n, maxStreams; };
size_t ap_pcm_bytes;                            /* estatistica: PCM dos SoundPools vivos */
SoundPool *SoundPool_new(int maxStreams) { SoundPool *s = calloc(1, sizeof *s); if (s) s->maxStreams = maxStreams > 0 ? maxStreams : 8; return s; }
static int sp_load(SoundPool *sp, FILE *fp, long off, long len, bool own) {
  if (sp->n >= SP_MAX_SOUNDS) { if (own) fclose(fp); return 0; }
#if defined(TCB_NDS)
  /* NDS/DSi: ainda sem saida de audio e o heap util e ~13 MB: os efeitos (~4 MB de PCM) nao sao decodificados; o id existe e toca "silencio". */
  (void)off; (void)len; if (own) fclose(fp);
  { Pcm *p = &sp->snd[sp->n]; p->data = NULL; p->frames = 0; p->rate = 22050; p->mono = 1; return ++sp->n; }
#endif
  Sec src = src_make(fp, off, len, own);
  Decoder *d = dec_open(src); if (!d) { sec_close(&src); Log_e("SoundPool", "formato nao suportado"); return 0; }
  int64_t cap = d->total > 0 ? d->total : OUT_RATE * 5; if (cap > SP_MAX_FRAMES) cap = SP_MAX_FRAMES;
  int16_t *buf = malloc((size_t)cap * 4); if (!buf) { d->close(d); return 0; }
  int64_t n = 0;
  for (;;) {
    if (n + BLK > cap) { if (d->total > 0 || cap >= SP_MAX_FRAMES) { if (n >= cap) break; } else { cap = cap * 2 > SP_MAX_FRAMES ? SP_MAX_FRAMES : cap * 2; int16_t *nb = realloc(buf, (size_t)cap * 4); if (!nb) break; buf = nb; } }
    int want = (int)((cap - n) < BLK ? (cap - n) : BLK); if (want <= 0) break;
    int r = d->read(d, buf + n * 2, want); if (r <= 0) break; n += r;
  }
  /* efeito mono (o decodificador sempre entrega estereo, L == R): guarda 1 canal, metade da RAM */
  int mono = n > 0; for (int64_t k = 0; k < n && mono; k++) if (buf[k * 2] != buf[k * 2 + 1]) mono = 0;
  if (mono) for (int64_t k = 0; k < n; k++) buf[k] = buf[k * 2];
  size_t keep = (size_t)n * (mono ? 2 : 4);
  if (n > 0 && keep < (size_t)cap * 4) { int16_t *nb = realloc(buf, keep); if (nb) buf = nb; }   /* devolve a folga do buffer (cap e estimado) */
  Pcm *p = &sp->snd[sp->n]; p->data = buf; p->frames = n; p->rate = d->rate; p->mono = mono; d->close(d); ap_pcm_bytes += keep; return ++sp->n;
}
int SoundPool_load(SoundPool *sp, const char *path, int prio) {
  (void)prio; if (!sp) return 0; FILE *fp = fopen(path, "rb"); if (!fp) { Log_ef("SoundPool", "nao abriu %s", path); return 0; }
  fseek(fp, 0, SEEK_END); long len = ftell(fp); return sp_load(sp, fp, 0, len, true);
}
int SoundPool_loadFd(SoundPool *sp, const AssetFileDescriptor *fd, int prio) {
  (void)prio; if (!sp || !fd || !fd->fp) return 0;
  long len = fd->length;
  if (len < 0) { long cur = ftell(fd->fp); fseek(fd->fp, 0, SEEK_END); len = ftell(fd->fp) - fd->startOffset; fseek(fd->fp, cur, SEEK_SET); }
  return sp_load(sp, fd->fp, fd->startOffset, len, false);       /* decodifica tudo na hora: o fd pode ser fechado em seguida */
}
int SoundPool_play(SoundPool *sp, int id, float l, float r, int prio, int loop, float rate) {
  (void)prio; if (!sp || id < 1 || id > sp->n) return 0; ap_plat_audio_lock();
  int active = 0; Voice *oldest = NULL;
  for (int i = 0; i < MAX_VOICES; i++) if (g_v[i].kind == VK_PCM && g_v[i].owner == sp) { active++; if (!oldest || g_v[i].seq < oldest->seq) oldest = &g_v[i]; }
  if (active >= sp->maxStreams && oldest) voice_free(oldest);
  Voice *v = voice_alloc(VK_PCM, sp->snd[id - 1].rate);
  if (!v) { ap_plat_audio_unlock(); return 0; }
  v->pcm = &sp->snd[id - 1]; v->owner = sp; v->vl = l; v->vr = r; v->pitch = rate > 0 ? (rate > 2 ? 2 : rate < 0.5f ? 0.5f : rate) : 1.f;
  v->loopForever = loop < 0; v->loopsLeft = loop > 0 ? loop : 0; v->playing = true;
  int slot = (int)(v - g_v); int sid = (slot + 1) | (int)((v->gen & 0xFFFFFF) << 6);
  ap_plat_audio_unlock(); return sid;
}
void SoundPool_stop(SoundPool *sp, int sid) {
  int slot = (sid & 63) - 1; if (!sp || slot < 0 || slot >= MAX_VOICES) return; ap_plat_audio_lock();
  Voice *v = &g_v[slot]; if (v->kind == VK_PCM && v->owner == sp && (v->gen & 0xFFFFFF) == (uint32_t)((sid >> 6) & 0xFFFFFF)) voice_free(v);
  ap_plat_audio_unlock();
}
void SoundPool_release(SoundPool *sp) {
  if (!sp) return; ap_plat_audio_lock();
  for (int i = 0; i < MAX_VOICES; i++) if (g_v[i].kind == VK_PCM && g_v[i].owner == sp) voice_free(&g_v[i]);
  ap_plat_audio_unlock(); for (int i = 0; i < sp->n; i++) { ap_pcm_bytes -= (size_t)sp->snd[i].frames * (sp->snd[i].mono ? 2 : 4); free(sp->snd[i].data); } free(sp);
}

/* ======================= AudioTrack ======================= */
struct AudioTrack { Voice *voice; uint32_t gen; int ch, rate; int state; };   /* state = PLAYSTATE_* */
static Voice *TV(const AudioTrack *t) { return (t && t->voice && t->voice->gen == t->gen && t->voice->kind == VK_RING) ? t->voice : NULL; }
int AudioTrack_getMinBufferSize(int rate, int ch) { if (rate < 4000 || rate > 192000 || ch < 1 || ch > 2) return -2; int b = rate * ch * 2 / 10; return (b + 1023) & ~1023; }
AudioTrack *AudioTrack_new(int rate, int ch, int bytes) {
  if (rate < 4000 || rate > 48000 || (ch != 1 && ch != 2)) return NULL;
  AudioTrack *t = calloc(1, sizeof *t); if (!t) return NULL; t->ch = ch; t->rate = rate; t->state = AudioTrack_PLAYSTATE_STOPPED;
  int frames = bytes / (ch * 2); if (frames < 2048) frames = 2048;
  int16_t *ring = calloc((size_t)frames, 4); if (!ring) { free(t); return NULL; }
  ap_plat_audio_lock(); Voice *v = voice_alloc(VK_RING, rate);
  if (v) { v->ring = ring; v->ringCap = frames; t->voice = v; t->gen = v->gen; }
  ap_plat_audio_unlock(); if (!v) { free(ring); free(t); return NULL; } return t;
}
int AudioTrack_getState(const AudioTrack *t) { ap_plat_audio_lock(); int s = TV(t) ? AudioTrack_STATE_INITIALIZED : AudioTrack_STATE_UNINITIALIZED; ap_plat_audio_unlock(); return s; }
int AudioTrack_getPlayState(const AudioTrack *t) { return t ? t->state : AudioTrack_PLAYSTATE_STOPPED; }
void AudioTrack_play(AudioTrack *t) {
  if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t); if (v) { v->playing = true; v->drainStop = false; } t->state = AudioTrack_PLAYSTATE_PLAYING; ap_plat_audio_unlock();
}
/* Escreve quadros ja convertidos para estereo; bloqueia enquanto o anel esta cheio e a faixa toca. */
static int at_write_frames(AudioTrack *t, const int16_t *s, const int8_t *b, int frames) {
  int done = 0;
  while (done < frames) {
    ap_plat_audio_lock(); Voice *v = TV(t); if (!v) { ap_plat_audio_unlock(); return done ? done : -1; }
    while (done < frames && v->ringCount < v->ringCap) {
      int16_t l, r;
      if (s) { l = s[done * t->ch]; r = t->ch == 2 ? s[done * t->ch + 1] : l; }
      else { const uint8_t *p = (const uint8_t *)b + (size_t)done * t->ch * 2; l = (int16_t)(p[0] | p[1] << 8); r = t->ch == 2 ? (int16_t)(p[2] | p[3] << 8) : l; }
      v->ring[v->ringW * 2] = l; v->ring[v->ringW * 2 + 1] = r; v->ringW = (v->ringW + 1) % v->ringCap; v->ringCount++; done++;
    }
    bool wait = done < frames; bool consuming = v->playing; ap_plat_audio_unlock();
    if (wait) { if (!consuming) break; ap_plat_sleep_ms(4); }
  }
  return done;
}
int AudioTrack_write(AudioTrack *t, const int16_t *s, int count) {
  if (!t || !s || count < 0) return -2;
  int f = at_write_frames(t, s, NULL, count / t->ch); return f < 0 ? f : f * t->ch;
}
int AudioTrack_writeBytes(AudioTrack *t, const int8_t *data, int off, int size) {
  if (!t || !data || off < 0 || size < 0) return -2;
  int f = at_write_frames(t, NULL, data + off, size / (2 * t->ch)); return f < 0 ? f : f * 2 * t->ch;
}
void AudioTrack_flush(AudioTrack *t) {
  if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t);
  if (v && t->state != AudioTrack_PLAYSTATE_PLAYING) { v->ringR = v->ringW = v->ringCount = 0; v->primed = false; if (v->drainStop) { v->drainStop = false; v->playing = false; } }
  ap_plat_audio_unlock();
}
void AudioTrack_stop(AudioTrack *t) {
  if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t);
  if (v) { if (v->playing && v->ringCount > 0) v->drainStop = true; else { v->playing = false; v->drainStop = false; } }
  t->state = AudioTrack_PLAYSTATE_STOPPED; ap_plat_audio_unlock();
}
void AudioTrack_pause(AudioTrack *t) { if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t); if (v) { v->playing = false; v->drainStop = false; } t->state = AudioTrack_PLAYSTATE_PAUSED; ap_plat_audio_unlock(); }
void AudioTrack_setStereoVolume(AudioTrack *t, float l, float r) { if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t); if (v) { v->vl = l; v->vr = r; } ap_plat_audio_unlock(); }
void AudioTrack_release(AudioTrack *t) { if (!t) return; ap_plat_audio_lock(); Voice *v = TV(t); if (v) voice_free(v); ap_plat_audio_unlock(); free(t); }
