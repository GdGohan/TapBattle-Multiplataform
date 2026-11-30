#include "video_core.h"
#include <string.h>
#include <stdio.h>
#include <strings.h>

int vc_pmf_check(const uint8_t *d, size_t len) {
  if (!d || len < VC_PACK_SIZE || memcmp(d, "PSMF", 4) != 0) return VC_ERR_MAGIC;
  if (len % VC_PACK_SIZE) return VC_ERR_SIZE;
  for (size_t off = VC_PACK_SIZE; off < len; off += VC_PACK_SIZE)
    if (d[off] != 0 || d[off + 1] != 0 || d[off + 2] != 1 || d[off + 3] != 0xBA) return VC_ERR_PACK;
  return (int)(len / VC_PACK_SIZE) - 1;
}

int vc_stem(const char *path, char *out, size_t cap) {
  if (!path || !out || !cap) return VC_ERR_ARG;
  size_t n = strlen(path);
  const char *dot = strrchr(path, '.'), *slash = strrchr(path, '/');
  if (!dot || (slash && dot < slash)) dot = path + n;
  size_t len = (size_t)(dot - path);
  if (len + 1 > cap) return VC_ERR_CAP;
  memcpy(out, path, len); out[len] = 0;
  return VC_OK;
}

static bool join(char *dst, size_t cap, const char *stem, const char *ext) {
  int k = snprintf(dst, cap, "%s%s", stem, ext);
  return k > 0 && (size_t)k < cap;
}
static bool has_ext(const char *p, const char *ext) {
  size_t n = strlen(p), m = strlen(ext);
  return n >= m && strcasecmp(p + n - m, ext) == 0;
}

int vc_resolve(const char *gamePath, const VcFs *fs, VcFiles *out) {
  if (!gamePath || !fs || !out || !fs->exists) return VC_ERR_ARG;
  memset(out, 0, sizeof *out);
  char stem[256];
  if (vc_stem(gamePath, stem, sizeof stem) != VC_OK) return VC_ERR_ARG;

  /* 1 e 2: o proprio caminho e PMF (pela extensao ou pelo conteudo) */
  if (fs->exists(fs->ctx, gamePath)) {
    uint8_t h[4] = {0};
    bool isPmf = has_ext(gamePath, ".pmf") || (fs->head && fs->head(fs->ctx, gamePath, h) && !memcmp(h, "PSMF", 4));
    if (isPmf) snprintf(out->pmf, sizeof out->pmf, "%s", gamePath);
  }
  /* 3: troca direta mp4/webm -> pmf */
  if (!out->pmf[0]) {
    char cand[256];
    if (join(cand, sizeof cand, stem, ".pmf") && fs->exists(fs->ctx, cand)) snprintf(out->pmf, sizeof out->pmf, "%s", cand);
  }
  if (!out->pmf[0]) return VC_ERR_NOTFOUND;

  /* o stem do PMF escolhido define a mascara e o audio */
  char pstem[256];
  if (vc_stem(out->pmf, pstem, sizeof pstem) != VC_OK) return VC_ERR_ARG;
  char cand[256];
  if (join(cand, sizeof cand, pstem, ".mask") && fs->exists(fs->ctx, cand)) snprintf(out->mask, sizeof out->mask, "%s", cand);
  if (join(cand, sizeof cand, pstem, ".ogg") && fs->exists(fs->ctx, cand)) snprintf(out->ogg, sizeof out->ogg, "%s", cand);
  return VC_OK;
}

static bool st_exists(void *ctx, const char *p) { (void)ctx; FILE *f = fopen(p, "rb"); if (!f) return false; fclose(f); return true; }
static bool st_head(void *ctx, const char *p, uint8_t o[4]) {
  (void)ctx; FILE *f = fopen(p, "rb"); if (!f) return false;
  bool ok = fread(o, 1, 4, f) == 4; fclose(f); return ok;
}
VcFs vc_fs_stdio(void) { VcFs f = { NULL, st_exists, st_head }; return f; }

int vc_mask_spans(const uint8_t *m, int w, int h, uint8_t thr, VcSpan *out, int cap) {
  if (!m || !out || w <= 0 || h <= 0) return VC_ERR_ARG;
  int n = 0;
  for (int y = 0; y < h; y++) {
    int x = 0;
    while (x < w) {
      if (m[(size_t)y * w + x] < thr) { x++; continue; }
      int x0 = x;
      while (x < w && m[(size_t)y * w + x] >= thr) x++;
      if (n >= cap) return VC_ERR_CAP;
      out[n].y = (int16_t)y; out[n].x0 = (int16_t)x0; out[n].x1 = (int16_t)x; n++;
    }
  }
  return n;
}

int vc_fullscreen_spans(VcSpan *out, int cap) {
  if (!out || cap < VC_H) return VC_ERR_CAP;
  for (int y = 0; y < VC_H; y++) { out[y].y = (int16_t)y; out[y].x0 = 0; out[y].x1 = VC_W; }
  return VC_H;
}

uint32_t vc_frame_at(uint32_t ms, uint32_t fpsNum, uint32_t fpsDen) {
  if (!fpsDen) return 0;
  return (uint32_t)((uint64_t)ms * fpsNum / ((uint64_t)fpsDen * 1000));
}

size_t vc_read_packs(FILE *f, uint64_t *pos, uint64_t total, uint8_t *dst, size_t n) {
  if (!f || !pos || !dst) return 0;
  size_t got = 0;
  while (got < n && *pos + VC_PACK_SIZE <= total) {
    if (fseek(f, (long)*pos, SEEK_SET) != 0) break;
    if (fread(dst + got * VC_PACK_SIZE, 1, VC_PACK_SIZE, f) != VC_PACK_SIZE) break;
    *pos += VC_PACK_SIZE; got++;
  }
  return got;
}
