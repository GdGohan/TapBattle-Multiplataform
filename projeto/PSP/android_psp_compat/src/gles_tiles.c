#include "gles_tiles.h"
#include <stdlib.h>
#include <string.h>

static int pow2i(int v) { int p = 8; while (p < v) p <<= 1; return p; }

static uint32_t to_abgr(const uint8_t *p, int bpp) {       /* mesma convencao de GLTex_prepare */
  uint8_t r, g, b, a;
  if (bpp == 4) { r = p[0]; g = p[1]; b = p[2]; a = p[3]; }
  else if (bpp == 3) { r = p[0]; g = p[1]; b = p[2]; a = 255; }
  else { r = g = b = 255; a = p[0]; }
  return (uint32_t)a << 24 | (uint32_t)b << 16 | (uint32_t)g << 8 | r;
}

static int axis_count(int n) { return n <= TILE_MAX ? 1 : (n + TILE_OWN - 1) / TILE_OWN; }

/* regiao dona [o0,o1) e regiao armazenada [s0,s1) do tile i de um eixo com 'cnt' tiles */
static void axis_range(int n, int cnt, int i, int *o0, int *o1, int *s0, int *s1) {
  *o0 = cnt == 1 ? 0 : i * TILE_OWN;
  *o1 = cnt == 1 ? n : (*o0 + TILE_OWN < n ? *o0 + TILE_OWN : n);
  *s0 = i > 0 ? *o0 - 1 : *o0;
  *s1 = i < cnt - 1 ? *o1 + 1 : *o1;
}

bool TileGrid_build(TileGrid *g, const void *pixels, int w, int h, GLenum fmt) {
  memset(g, 0, sizeof *g);
  int bpp = fmt == GL_RGBA ? 4 : fmt == GL_RGB ? 3 : fmt == GL_ALPHA ? 1 : 0;
  if (!bpp || w <= 0 || h <= 0) return false;
  int nx = axis_count(w), ny = axis_count(h);
  if (nx * ny > TILE_MAX_N) return false;
  g->w = w; g->h = h; g->nx = nx; g->ny = ny;
  for (int iy = 0; iy < ny; iy++) for (int ix = 0; ix < nx; ix++) {
    TexTile *t = &g->tiles[iy * nx + ix];
    int ox0, ox1, sx0, sx1, oy0, oy1, sy0, sy1;
    axis_range(w, nx, ix, &ox0, &ox1, &sx0, &sx1);
    axis_range(h, ny, iy, &oy0, &oy1, &sy0, &sy1);
    int sw = sx1 - sx0, sh = sy1 - sy0, pw = pow2i(sw), ph = pow2i(sh);
    uint32_t *d = calloc((size_t)pw * ph, 4);
    if (!d) { TileGrid_free(g); return false; }
    if (pixels)
      for (int y = sy0; y < sy1; y++) for (int x = sx0; x < sx1; x++) {
        const uint8_t *p = (const uint8_t *)pixels + ((size_t)y * w + x) * bpp;
        d[(size_t)(y - sy0) * pw + (x - sx0)] = to_abgr(p, bpp);
      }
    t->x0 = ox0; t->x1 = ox1; t->y0 = oy0; t->y1 = oy1; t->sx = sx0; t->sy = sy0;
    t->img.data = d; t->img.w = sw; t->img.h = sh; t->img.pw = pw; t->img.ph = ph;
    t->h = NULL;
  }
  return true;
}

void TileGrid_free(TileGrid *g) {
  for (int i = 0; i < g->nx * g->ny; i++) free(g->tiles[i].img.data);
  memset(g, 0, sizeof *g);
}

/* ---------- recorte ---------- */
typedef struct { GLVertex v[16]; int n; } Poly;

static GLVertex lerpv(const GLVertex *a, const GLVertex *b, float t) {
  GLVertex r;
  r.u = a->u + (b->u - a->u) * t; r.v = a->v + (b->v - a->v) * t;
  r.x = a->x + (b->x - a->x) * t; r.y = a->y + (b->y - a->y) * t; r.z = a->z + (b->z - a->z) * t;
  const uint8_t *ca = (const uint8_t *)&a->color, *cb = (const uint8_t *)&b->color;
  uint8_t *cr = (uint8_t *)&r.color;
  for (int k = 0; k < 4; k++) cr[k] = (uint8_t)(ca[k] + (cb[k] - ca[k]) * t + 0.5f);
  return r;
}

static float coord(const GLVertex *v, int axis) { return axis == 0 ? v->u : axis == 1 ? v->v : axis == 2 ? v->x : v->y; }

/* mantem os pontos com sign*(coord - c) >= 0 */
static void clip_plane(const Poly *in, Poly *out, int axis, int sign, float c) {
  out->n = 0;
  for (int i = 0; i < in->n; i++) {
    const GLVertex *a = &in->v[i], *b = &in->v[(i + 1) % in->n];
    float da = sign * (coord(a, axis) - c), db = sign * (coord(b, axis) - c);
    if (da >= 0) out->v[out->n++] = *a;
    if ((da >= 0) != (db >= 0)) { float t = da / (da - db); out->v[out->n++] = lerpv(a, b, t); }
  }
}

void TileGrid_draw(const TileGrid *g, const GLVertex *tris, int ntri,
                   GLVertex *scratch, int cap, TileFlush flush, void *user) {
  if (cap < 3) return;
  for (int ti = 0; ti < g->nx * g->ny; ti++) {
    const TexTile *t = &g->tiles[ti];
    int cnt = 0;
    for (int k = 0; k < ntri; k++) {
      Poly p, q;
      p.n = 3;
      for (int j = 0; j < 3; j++) {                   /* UV normalizado -> texels */
        p.v[j] = tris[k * 3 + j];
        p.v[j].u *= g->w; p.v[j].v *= g->h;
      }
      clip_plane(&p, &q, 0, +1, (float)t->x0);
      clip_plane(&q, &p, 0, -1, (float)t->x1);
      clip_plane(&p, &q, 1, +1, (float)t->y0);
      clip_plane(&q, &p, 1, -1, (float)t->y1);
      if (p.n < 3) continue;
      for (int j = 1; j + 1 < p.n; j++) {             /* leque de triangulos do poligono */
        if (cnt + 3 > cap) { flush(user, t, scratch, cnt); cnt = 0; }
        const GLVertex *src[3] = { &p.v[0], &p.v[j], &p.v[j + 1] };
        for (int m = 0; m < 3; m++) {
          GLVertex *o = &scratch[cnt + m];
          *o = *src[m];
          o->u = (o->u - t->sx) / (float)t->img.pw;    /* texels -> UV local do tile */
          o->v = (o->v - t->sy) / (float)t->img.ph;
        }
        cnt += 3;
      }
    }
    if (cnt > 0) flush(user, t, scratch, cnt);
  }
}

int TileGrid_expand(GLenum mode, const GLVertex *s, int n, GLVertex *d) {
  int o = 0;
  if (mode == GL_TRIANGLES) { for (int i = 0; i + 2 < n; i += 3) for (int m = 0; m < 3; m++) d[o++] = s[i + m]; }
  else if (mode == GL_TRIANGLE_STRIP) {
    for (int i = 0; i + 2 < n; i++) {
      if (i & 1) { d[o++] = s[i + 1]; d[o++] = s[i]; d[o++] = s[i + 2]; }
      else       { d[o++] = s[i];     d[o++] = s[i + 1]; d[o++] = s[i + 2]; }
    }
  } else if (mode == GL_TRIANGLE_FAN) {
    for (int i = 1; i + 1 < n; i++) { d[o++] = s[0]; d[o++] = s[i]; d[o++] = s[i + 1]; }
  }
  return o;
}

/* Recorte de 1 triangulo contra o retangulo de tela [x0,x1]x[y0,y1] (coordenadas x/y ja projetadas).
 * u, v e cor sao interpolados linearmente. Escreve ate 15 vertices (5 triangulos) em 'out'; retorna o numero de vertices (0 se fora). */
int TileClip_triangle(const GLVertex t[3], float x0, float y0, float x1, float y1, GLVertex out[15]) {
  Poly p, q;
  p.n = 3; p.v[0] = t[0]; p.v[1] = t[1]; p.v[2] = t[2];
  clip_plane(&p, &q, 2, +1, x0); if (q.n < 3) return 0; p = q;
  clip_plane(&p, &q, 2, -1, x1); if (q.n < 3) return 0; p = q;
  clip_plane(&p, &q, 3, +1, y0); if (q.n < 3) return 0; p = q;
  clip_plane(&p, &q, 3, -1, y1); if (q.n < 3) return 0; p = q;
  int o = 0;
  for (int j = 1; j + 1 < p.n; j++) { out[o++] = p.v[0]; out[o++] = p.v[j]; out[o++] = p.v[j + 1]; }
  return o;
}

