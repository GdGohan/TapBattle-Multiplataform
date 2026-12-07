/* midi_dec.h - decodificador de arquivos MIDI (SMF 0/1) com sintetizador simples, incluido por media.c.
 * Entra no mesmo contrato de Decoder do ogg/mp3/wav: read() devolve PCM estereo intercalado de 16 bits.
 * Feito para plataformas sem RAM/CPU para decodificar ogg (NDS, GBA...): so aritmetica inteira (o ARM9 do DS nao tem FPU),
 * 12 vozes, ondas quadrada 50%/25%, triangular e serra escolhidas pelo programa GM, bateria (canal 10) por ruido + seno com queda.
 * Volume = velocidade x CC7 x CC11. Ignora pitch bend/pan/sustain. Os .mid do build javame-m3g (bgm_NN.mid) servem direto. */
#ifndef MIDI_DEC_H
#define MIDI_DEC_H
#include <stdlib.h>
#include <string.h>

#ifndef MIDI_RATE
#define MIDI_RATE 22050
#endif
#define MIDI_VOICES 12
typedef struct { uint64_t at; uint8_t st, d1, d2; uint32_t tempo; } MidEv;      /* at: instante em 1/65536 de amostra, calculado na carga */
typedef struct { uint32_t ph, inc; int env, envStep, relStep; int vol; uint8_t ch, note, wave, on, drum; uint32_t age; uint32_t lfsr; } MidVoice;
typedef struct {
  Decoder d; MidEv *ev; int n, pos; uint64_t now;                         /* now: amostras renderizadas * 65536 */
  uint8_t prog[16], cvol[16], expr[16]; MidVoice v[MIDI_VOICES]; uint32_t age;
} MidiDec;
static uint32_t g_midiInc[128];                                           /* incremento de fase por nota em MIDI_RATE */
static int g_midiTab;

static uint32_t mid_be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static int mid_cmp(const void *a, const void *b) {
  const MidEv *x = a, *y = b; if (x->at != y->at) return x->at < y->at ? -1 : 1;
  return (int)(x - y) < 0 ? -1 : 1;
}
/* Le a variavel de comprimento (VLQ). */
static uint32_t mid_vlq(const uint8_t *b, long n, long *p) { uint32_t v = 0; for (int i = 0; i < 4 && *p < n; i++) { uint8_t c = b[(*p)++]; v = v << 7 | (c & 0x7F); if (!(c & 0x80)) break; } return v; }

static void mid_reset(MidiDec *m) {
  m->pos = 0; m->now = 0; memset(m->v, 0, sizeof m->v);
  for (int c = 0; c < 16; c++) { m->prog[c] = 0; m->cvol[c] = 100; m->expr[c] = 127; }
}
static int mid_wave(int prog) {            /* programa GM -> forma de onda */
  if (prog >= 32 && prog < 40) return 2;                  /* baixos: triangular */
  if (prog >= 24 && prog < 32) return 1;                  /* violao/guitarra: pulso 25% */
  if (prog >= 80 && prog < 88) return 1;                  /* leads */
  if (prog >= 40 && prog < 56) return 3;                  /* cordas: serra */
  if (prog >= 56 && prog < 80) return 3;                  /* metais/palhetas/flautas */
  if (prog >= 16 && prog < 24) return 0;                  /* orgaos */
  return 0;
}
static void mid_note_on(MidiDec *m, int ch, int note, int vel) {
  MidVoice *w = NULL;
  for (int i = 0; i < MIDI_VOICES; i++) if (!m->v[i].on) { w = &m->v[i]; break; }
  if (!w) { w = &m->v[0]; for (int i = 1; i < MIDI_VOICES; i++) if (m->v[i].age < w->age) w = &m->v[i]; }   /* rouba a mais antiga */
  memset(w, 0, sizeof *w);
  w->on = 1; w->ch = (uint8_t)ch; w->note = (uint8_t)note; w->age = ++m->age; w->lfsr = 0xACE1u + (uint32_t)note * 7919u;
  w->drum = ch == 9; w->wave = (uint8_t)mid_wave(m->prog[ch]);
  w->inc = g_midiInc[note & 127];
  w->vol = vel * 2;                                       /* 0..254 */
  w->env = 0; w->envStep = 65536 / 48;                    /* ataque ~2 ms */
  if (w->drum) { w->relStep = 65536 / (MIDI_RATE / 12); w->inc = g_midiInc[(note < 40 ? 28 : 60) & 127]; }
  else w->relStep = 0;
}
static void mid_note_off(MidiDec *m, int ch, int note) {
  for (int i = 0; i < MIDI_VOICES; i++) { MidVoice *w = &m->v[i]; if (w->on && w->ch == ch && w->note == note && !w->drum && w->relStep == 0) w->relStep = 65536 / (MIDI_RATE / 25); }
}
static void mid_event(MidiDec *m, const MidEv *e) {
  int ch = e->st & 15, t = e->st & 0xF0;
  if (e->st == 0xFF) return;                              /* tempo ja foi aplicado na carga (instantes em amostras) */
  if (t == 0x90 && e->d2) mid_note_on(m, ch, e->d1, e->d2);
  else if (t == 0x80 || t == 0x90) mid_note_off(m, ch, e->d1);
  else if (t == 0xC0) m->prog[ch] = e->d1;
  else if (t == 0xB0) { if (e->d1 == 7) m->cvol[ch] = e->d2; else if (e->d1 == 11) m->expr[ch] = e->d2; else if (e->d1 == 123 || e->d1 == 120) for (int i = 0; i < MIDI_VOICES; i++) if (m->v[i].ch == ch && m->v[i].on && !m->v[i].drum) m->v[i].relStep = 65536 / 200; }
}
static int mid_render(MidiDec *m, int16_t *out, int frames) {
  for (int f = 0; f < frames; f++) {
    int mix = 0;
    for (int i = 0; i < MIDI_VOICES; i++) {
      MidVoice *w = &m->v[i]; if (!w->on) continue;
      if (w->envStep && w->relStep == 0) { w->env += w->envStep; if (w->env >= 65536) { w->env = 65536; w->envStep = 0; } }
      if (w->relStep) { w->env -= w->relStep; if (w->env <= 0) { w->on = 0; continue; } }
      else if (!w->drum && w->wave != 2 && w->env > 40000 && !w->envStep) w->env -= 1;   /* leve queda no sustain */
      int s;
      w->ph += w->inc;
      if (w->drum) { w->lfsr = (w->lfsr >> 1) ^ (-(w->lfsr & 1u) & 0xB400u); s = (w->note < 40 || (w->ph >> 31)) ? (int)(w->lfsr & 0xFF) - 128 : ((int)(w->lfsr & 0xFF) - 128) / 2; }
      else switch (w->wave) {
        case 0: s = (w->ph >> 31) ? 100 : -100; break;
        case 1: s = (w->ph >> 30) ? -100 : 100; break;
        case 2: { int x = (int)(w->ph >> 24); s = (x < 128 ? x : 255 - x) * 2 - 128; break; }
        default: s = (int)(w->ph >> 24) - 128; s = s * 3 / 4; break;
      }
      int amp = (w->vol * m->cvol[w->ch] >> 7) * m->expr[w->ch] >> 7;     /* 0..254 */
      mix += (s * amp >> 8) * (w->env >> 8) >> 8;
    }
    mix *= 60; if (mix > 32767) mix = 32767; else if (mix < -32768) mix = -32768;
    out[f * 2] = out[f * 2 + 1] = (int16_t)mix;
  }
  return frames;
}
static int mid_read(Decoder *d, int16_t *out, int frames) {
  MidiDec *m = (MidiDec *)d; int done = 0;
  while (done < frames) {
    while (m->pos < m->n && m->ev[m->pos].at <= m->now) mid_event(m, &m->ev[m->pos++]);
    if (m->pos >= m->n) {                                  /* fim: deixa as notas soltarem e termina */
      bool any = false; for (int i = 0; i < MIDI_VOICES; i++) if (m->v[i].on && m->v[i].relStep) any = true;
      if (!any) break;
    }
    uint64_t next = m->pos < m->n ? m->ev[m->pos].at : m->now + ((uint64_t)(frames - done) << 16);
    int run = (int)((next - m->now + 65535) >> 16); if (run < 1) run = 1; if (run > frames - done) run = frames - done;
    mid_render(m, out + done * 2, run); done += run; m->now += (uint64_t)run << 16;
  }
  return done;
}
static bool mid_seek(Decoder *d, int64_t frame) { MidiDec *m = (MidiDec *)d; if (frame != 0) return false; mid_reset(m); return true; }
static void mid_close(Decoder *d) { MidiDec *m = (MidiDec *)d; if (m) { free(m->ev); free(m); } }

static Decoder *midi_open(Sec src) {
  long len = src.len; if (len < 14 || len > (1 << 20)) return NULL;
  uint8_t *b = malloc((size_t)len); if (!b) return NULL;
  Sec s = src; s.pos = 0; if (sec_read(b, (size_t)len, &s) < (size_t)len || memcmp(b, "MThd", 4)) { free(b); return NULL; }
  int ntrk = b[10] << 8 | b[11], div = b[12] << 8 | b[13];
  if (div <= 0 || (div & 0x8000)) { free(b); return NULL; }
  if (!g_midiTab) { for (int n = 0; n < 128; n++) { double f = 440.0 * pow(2.0, (n - 69) / 12.0); g_midiInc[n] = (uint32_t)(f * 4294967296.0 / MIDI_RATE); } g_midiTab = 1; }
  int cap = 1024, n = 0; MidEv *ev = malloc(sizeof *ev * (size_t)cap);
  if (!ev) { free(b); return NULL; }
  /* 1a passagem: eventos com instante em ticks (precisao de 64 bits); tempos so entram na 2a, depois de ordenar */
  typedef struct { uint64_t tick; uint8_t st, d1, d2; uint32_t tempo; } Raw;
  Raw *raw = malloc(sizeof *raw * (size_t)cap); if (!raw) { free(ev); free(b); return NULL; }
  int rcap = cap, rn = 0; long p = 14;
  for (int t = 0; t < ntrk && p + 8 <= len; t++) {
    if (memcmp(b + p, "MTrk", 4)) break;
    long tl = (long)mid_be32(b + p + 4), q = p + 8, end = q + tl; if (end > len) end = len; p = end;
    uint64_t tick = 0; uint8_t run = 0;
    while (q < end) {
      tick += mid_vlq(b, end, &q); if (q >= end) break;
      uint8_t st = b[q]; if (st & 0x80) q++; else st = run;
      Raw r; r.tick = tick; r.st = st; r.d1 = r.d2 = 0; r.tempo = 0; bool keep = false;
      if (st == 0xFF) {
        uint8_t ty = b[q++]; uint32_t l = mid_vlq(b, end, &q);
        if (ty == 0x51 && l >= 3) { r.tempo = (uint32_t)b[q] << 16 | b[q + 1] << 8 | b[q + 2]; keep = true; }
        q += l;
      } else if (st == 0xF0 || st == 0xF7) { uint32_t l = mid_vlq(b, end, &q); q += l; }
      else {
        run = st; int t0 = st & 0xF0;
        r.d1 = b[q++]; if (t0 != 0xC0 && t0 != 0xD0) r.d2 = b[q++];
        keep = t0 == 0x80 || t0 == 0x90 || t0 == 0xB0 || t0 == 0xC0;
      }
      if (!keep) continue;
      if (rn == rcap) { rcap *= 2; Raw *nr = realloc(raw, sizeof *raw * (size_t)rcap); if (!nr) break; raw = nr; }
      raw[rn++] = r;
    }
  }
  free(b);
  /* ordena por tick (estavel) e converte para amostras aplicando a mudanca de andamento */
  for (int i = 1; i < rn; i++) { Raw k = raw[i]; int j = i - 1; while (j >= 0 && raw[j].tick > k.tick) { raw[j + 1] = raw[j]; j--; } raw[j + 1] = k; }   /* insercao: ja quase ordenado por faixa */
  if (rn > cap) { MidEv *ne = realloc(ev, sizeof *ev * (size_t)rn); if (!ne) { free(ev); free(raw); return NULL; } ev = ne; }
  uint32_t tempo = 500000; uint64_t lastTick = 0, at = 0;
  for (int i = 0; i < rn; i++) {
    uint64_t dt = raw[i].tick - lastTick; lastTick = raw[i].tick;
    at += dt * ((uint64_t)MIDI_RATE * tempo * 65536ull / (1000000ull * (uint64_t)div));      /* 1/65536 de amostra */
    if (raw[i].tempo) { tempo = raw[i].tempo; continue; }
    ev[n].at = at; ev[n].st = raw[i].st; ev[n].d1 = raw[i].d1; ev[n].d2 = raw[i].d2; ev[n].tempo = 0; n++;
  }
  free(raw);
  MidiDec *m = calloc(1, sizeof *m); if (!m) { free(ev); return NULL; }
  m->d.read = mid_read; m->d.seek = mid_seek; m->d.close = mid_close; m->d.rate = MIDI_RATE;
  m->d.total = n ? (int64_t)(ev[n - 1].at >> 16) + MIDI_RATE / 2 : 0;
  m->ev = ev; m->n = n; mid_reset(m);
  (void)mid_cmp;
  return &m->d;
}
#endif
