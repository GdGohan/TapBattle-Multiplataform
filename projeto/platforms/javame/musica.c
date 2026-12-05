/* Transcreve uma musica .ogg para um .mid pequeno: baixo, melodia, acordes e bateria. E uma aproximacao, nao a partitura.
   Uso: musica entrada.ogg saida.mid */
#include "stb_vorbis.c"
#include <math.h>
#include <string.h>
#undef L
#undef C
#undef R
#define R 22050
#define HOP 256
#define N0 24                  /* notas MIDI analisadas: N0 .. N0 + NN - 1 */
#define NN 85
#define MAXS 8192
static float *x; static int n;
static float A[MAXS][NN], C12[MAXS][12], dr[MAXS][3];
static int bass[MAXS], mel[MAXS], cho[MAXS], T;

static void fft(float *a, float *b, int m) {
  for (int i = 1, j = 0; i < m; i++) { int k = m >> 1; for (; j & k; k >>= 1) j ^= k; j ^= k; if (i < j) { float t = a[i]; a[i] = a[j]; a[j] = t; t = b[i]; b[i] = b[j]; b[j] = t; } }
  for (int l = 2; l <= m; l <<= 1) for (int k = 0; k < l / 2; k++) {
    float c = cosf(-2 * (float)M_PI * k / l), s = sinf(-2 * (float)M_PI * k / l);
    for (int i = k; i < m; i += l) { int j = i + l / 2; float u = a[j] * c - b[j] * s, v = a[j] * s + b[j] * c; a[j] = a[i] - u; b[j] = b[i] - v; a[i] += u; b[i] += v; }
  }
}
static int cmpf(const void *a, const void *b) { float d = *(float *)a - *(float *)b; return d < 0 ? -1 : d > 0; }
static float pct(const float *v, int k, float p) { float *t = malloc(k * sizeof *t); memcpy(t, v, k * sizeof *t); qsort(t, k, sizeof *t, cmpf); float r = t[(int)(p * (k - 1))]; free(t); return r; }

/* melhor caminho de notas: pontos por passo menos o custo de trocar de nota */
static void path(float (*s)[NN], int lo, int hi, float change, float leap, int *out) {
  static float best[NN], nb[NN]; static unsigned char from[MAXS][NN];
  for (int m = lo; m <= hi; m++) best[m] = s[0][m];
  for (int t = 1; t < T; t++) {
    for (int m = lo; m <= hi; m++) {
      float b = -1e9f; int f = m;
      for (int k = lo; k <= hi; k++) { float v = best[k] - (k == m ? 0 : change + leap * abs(k - m)); if (v > b) { b = v; f = k; } }
      nb[m] = b + s[t][m]; from[t][m] = (unsigned char)f;
    }
    memcpy(best, nb, sizeof best);
  }
  int m = lo; for (int k = lo; k <= hi; k++) if (best[k] > best[m]) m = k;
  for (int t = T - 1; t >= 0; t--) { out[t] = m; m = from[t][m]; }
}

/* ---- MIDI ---- */
static struct ev { int t, o; unsigned char b[3]; int len; } *ev; static int ne;
static void put(int t, int o, int a, int b, int c, int len) { ev = realloc(ev, (ne + 1) * sizeof *ev); ev[ne].t = t; ev[ne].o = o; ev[ne].b[0] = a; ev[ne].b[1] = b; ev[ne].b[2] = c; ev[ne++].len = len; }
static void note(int ch, int t, int len, int key, int vel) { put(t * 24, 1, 0x90 | ch, key, vel, 3); put((t + len) * 24 - 2, 0, 0x90 | ch, key, 0, 3); }
static int cmpe(const void *a, const void *b) { const struct ev *p = a, *q = b; return p->t != q->t ? p->t - q->t : p->o != q->o ? p->o - q->o : (int)(p - q); }
static void be(FILE *f, unsigned v, int k) { while (k--) fputc(v >> 8 * k & 255, f); }

int main(int argc, char **v) {
  short *o; int ch, r, total = stb_vorbis_decode_filename(v[1], &ch, &r, &o); if (total <= 0) return 1;
  n = (int)((long long)total * R / r); x = calloc(n + 16384, sizeof *x);
  for (int i = 0; i < n; i++) {
    int a = (int)((long long)i * r / R), b = (int)((long long)(i + 1) * r / R); float s = 0; if (b <= a) b = a + 1;
    for (int j = a; j < b; j++) for (int c = 0; c < ch; c++) s += o[j * ch + c]; x[i] = s / ((b - a) * ch * 32768.f);
  }
  /* 1. batidas: quanto o som cresce a cada 11 ms, em grave, medio e agudo */
  int F = n / HOP; float (*fx)[3] = calloc(F + 4, sizeof *fx), *env = calloc(F + 4, sizeof *env); static float re[1024], im[1024], old[512];
  for (int f = 0; f < F; f++) {
    for (int i = 0; i < 1024; i++) { int p = f * HOP + i - 512; re[i] = (p < 0 ? 0 : x[p]) * (.5f - .5f * cosf(2 * (float)M_PI * i / 1024)); im[i] = 0; }
    fft(re, im, 1024);
    for (int k = 1; k < 512; k++) { float m = logf(1 + 20 * sqrtf(re[k] * re[k] + im[k] * im[k])), d = m - old[k]; old[k] = m; if (d > 0) fx[f][k < 6 ? 0 : k < 200 ? 1 : 2] += d / (k < 6 ? 5 : k < 200 ? 194 : 312); }
    env[f] = fx[f][0] * .4f + fx[f][1] + fx[f][2];
  }
  /* 2. compasso: periodo da semicolcheia e inicio que melhor caem nas batidas */
  float bp = 9, bo = 0, bs = -1, mean = 0; for (int f = 0; f < F; f++) mean += env[f] / F;
  for (float p = 7.3f; p < 14.7f; p += .0008f) for (float q = 0; q < p * 4; q += 1) {
    float s = 0; int k = 0; for (float t = q; t < F - 1; t += p, k++) s += env[(int)(t + .5f)] * (k % 4 == 0 ? 1.6f : k % 2 == 0 ? 1.f : .4f);
    s /= k; if (s > bs) { bs = s; bp = p; bo = q; }
  }
  while (bo >= bp * 4) bo -= bp * 4;
  T = (int)((F - bo) / bp) - 1; if (T > MAXS) T = MAXS;
  fprintf(stderr, "%d s, %.1f batidas por minuto, %.2f semicolcheias, acerto %.2f\n", n / R, 60.f * R / (bp * HOP * 4), F / bp, bs / mean);
  /* 3. forca de cada nota em cada passo */
  for (int m = 0; m < NN; m++) {
    int L = m + N0 < 52 ? 8192 : m + N0 < 70 ? 4096 : 2048; double w = 2 * M_PI * 440 * pow(2, (m + N0 - 69) / 12.) / R, c = 2 * cos(w);
    float *h = malloc(L * sizeof *h); for (int i = 0; i < L; i++) h[i] = .5f - .5f * cosf(2 * (float)M_PI * i / L);
    for (int t = 0; t < T; t++) {
      int p = (int)((bo + (t + .5f) * bp) * HOP) - L / 2; double a = 0, b = 0;
      for (int i = 0; i < L; i++) { double z = (p + i < 0 || p + i >= n ? 0 : x[p + i] * h[i]) + c * a - b; b = a; a = z; }
      A[t][m] = logf(1 + 400 * sqrtf((float)fabs(a * a + b * b - c * a * b)) / L * 4);
    }
    free(h);
  }
  static float W[MAXS][NN], sb[MAXS][NN], sm[MAXS][NN];
  double key[12] = { 0 };
  for (int t = 0; t < T; t++) for (int m = 0; m < NN; m++) {        /* so o que passa dos vizinhos */
    float s = 0; int k = 0; for (int j = m - 4; j <= m + 4; j++) if (j >= 0 && j < NN) { s += A[t][j]; k++; }
    W[t][m] = A[t][m] > s / k ? A[t][m] - s / k : 0; key[(m + N0) % 12] += W[t][m]; if (m + N0 >= 45 && m + N0 < 84) C12[t][(m + N0) % 12] += W[t][m];
  }
  /* 4. tom: notas fora da escala perdem pontos */
  int root = 0; double kb = -1; for (int k = 0; k < 12; k++) { static const int sc[7] = { 0, 2, 4, 5, 7, 9, 11 }; double s = 0; for (int i = 0; i < 7; i++) s += key[(k + sc[i]) % 12]; if (s > kb) { kb = s; root = k; } }
  double all = 0; for (int k = 0; k < 12; k++) all += key[k];
  fprintf(stderr, "escala maior de %d (%.0f%% do som)\n", root, 100 * kb / all);
  #define IN(m) (0xAB5 >> (((m) + N0 - root + 24) % 12) & 1)
  #define G(t, m) ((m) < NN ? W[t][m] : 0)
  for (int t = 0; t < T; t++) for (int m = 0; m < NN; m++) {
    sb[t][m] = G(t, m) + .8f * G(t, m + 12) + .5f * G(t, m + 19) + .3f * G(t, m + 24) - (IN(m) ? 0 : .4f);
  }
  path(sb, 28 - N0, 50 - N0, .9f, .02f, bass);
  for (int t = 0; t < T; t++) for (int m = 0; m < NN; m++) {
    float s = G(t, m) + .5f * G(t, m + 12) + .3f * G(t, m + 19) + .2f * G(t, m + 24) - .5f * (m >= 12 ? G(t, m - 12) : 0) - (IN(m) ? 0 : .4f);
    int d = m - bass[t]; if (d == 12 || d == 19 || d == 24 || d == 28) s -= .3f;
    sm[t][m] = s + .006f * m;                                        /* a melodia costuma ser a voz de cima */
  }
  path(sm, 60 - N0, 86 - N0, .8f, .03f, mel);
  /* 5. acordes: um por tempo (4 passos), maior, menor ou quinta */
  static float sc[MAXS][NN]; int T4 = T, beats = T / 4;
  for (int b = 0; b < beats; b++) for (int k = 0; k < 24; k++) {
    float s = 0; for (int t = b * 4; t < b * 4 + 4; t++) { float *c = C12[t]; int q = k % 12, e = (q + (k < 12 ? 4 : 3)) % 12; s += c[q] + c[(q + 7) % 12] + .8f * c[e] + ((bass[t] + N0) % 12 == q ? .8f : 0) - (IN(e + 12 - N0 % 12) && IN(q + 12 - N0 % 12) ? 0 : .6f); }
    sc[b][k] = s;
  }
  T = beats; path(sc, 0, 23, 2.5f, 0, cho); T = T4;
  /* 6. bateria: batida forte em cada faixa */
  static float tmp[MAXS]; float th[3][2];
  for (int b = 0; b < 3; b++) {
    for (int t = 0; t < T; t++) { int f = (int)(bo + t * bp + .5f); for (int j = f - 2; j <= f + 2; j++) if (j >= 0 && j < F && fx[j][b] > dr[t][b]) dr[t][b] = fx[j][b]; tmp[t] = dr[t][b]; }
    th[b][0] = pct(tmp, T, .55f); th[b][1] = pct(tmp, T, .8f);
  }
  for (int t = 0; t < T; t++) tmp[t] = sm[t][mel[t]]; float quiet = pct(tmp, T, .12f);
  static float tb[MAXS]; for (int t = 0; t < T; t++) tb[t] = sb[t][bass[t]]; float quietb = pct(tb, T, .06f);
  static const unsigned char prog[3] = { 81, 33, 29 }, vol[3] = { 92, 110, 62 };   /* melodia, baixo, acordes */
  for (int c = 0; c < 3; c++) { put(0, 0, 0xC0 | c, prog[c], 0, 2); put(0, 0, 0xB0 | c, 7, vol[c], 3); }
  #define SOLO(c, seq, shift, cond, again, vel) for (int t = 0; t < T; ) { if (!(cond)) { t++; continue; } int s = t++; while (t < T && seq[t] == seq[s] && (cond) && !(again)) t++; note(c, s, t - s, seq[s] + N0 + shift, vel); }
  SOLO(0, mel, 0, tmp[t] > quiet, dr[t][1] > th[1][1] && t % 2 == 0, 100)
  SOLO(1, bass, 0, tb[t] > quietb, dr[t][1] + dr[t][0] > th[1][0] + th[0][0] && t % 2 == 0, 105)
  for (int b = 0; b < beats; ) { int s = b++, q = cho[s] % 12; while (b < beats && cho[b] == cho[s] && b % 2) b++; q += q < 4 ? 60 : 48; note(2, s * 4, (b - s) * 4, q, 80); note(2, s * 4, (b - s) * 4, q + 7, 75); note(2, s * 4, (b - s) * 4, q + (cho[s] < 12 ? 4 : 3), 65); }
  for (int t = 0; t < T; t++) {
    if (t % 2 == 0 && dr[t][0] > th[0][1]) note(9, t, 1, 36, 110);
    if (dr[t][2] > th[2][1] && dr[t][1] > th[1][1]) note(9, t, 1, 38, 105); else if (t % 2 == 0 && dr[t][2] > th[2][0]) note(9, t, 1, 42, 70);
  }
  qsort(ev, ne, sizeof *ev, cmpe);
  FILE *f = fopen(v[2], "wb"); fwrite("MThd", 1, 4, f); be(f, 6, 4); be(f, 0, 2); be(f, 1, 2); be(f, 96, 2); fwrite("MTrk", 1, 4, f); long at = ftell(f); be(f, 0, 4);
  be(f, 0x00FF5103, 4); be(f, (unsigned)(bp * HOP * 4 / R * 1e6f + .5f), 3);
  int now = 0, run = -1;
  for (int i = 0; i < ne; i++) {
    int d = ev[i].t - now; now = ev[i].t; if (d >= 16384) fputc(128 | d >> 14, f); if (d >= 128) fputc(128 | (d >> 7 & 127), f); fputc(d & 127, f);
    fwrite(ev[i].b + (ev[i].b[0] == run), 1, ev[i].len - (ev[i].b[0] == run), f); run = ev[i].b[0];
  }
  { int d = (int)(F / bp + .5f) * 24 - now; if (d < 0) d = 0;   /* o laco dura o mesmo que a musica original */
    if (d >= 128) fputc(128 | (d >> 7 & 127), f); fputc(d & 127, f); }
  be(f, 0xFF2F00, 3); long end = ftell(f); fseek(f, at, 0); be(f, end - at - 4, 4); fclose(f);
  fprintf(stderr, "%d eventos, %ld bytes\n", ne, end);
  return 0;
}
