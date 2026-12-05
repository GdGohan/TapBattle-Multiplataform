#include "ui_internal.h"
static int imax(int a, int b) { return a > b ? a : b; } static int imin(int a, int b) { return a < b ? a : b; }
static ColorInt mula(ColorInt c, float a) { return (c & 0x00FFFFFFu) | ((uint32_t)(Color_alpha(c) * (a < 0 ? 0 : a > 1 ? 1 : a) + .5f) << 24); }

/* ======================= setters de widgets ======================= */
void TextView_setText(View *v, const char *s) { free(v->text); v->text = strdup(s ? s : ""); ui_relayout(); }
const char *TextView_getText(const View *v) { return v->text ? v->text : ""; }
void TextView_setTextColor(View *v, ColorInt c) { v->textColor = c; ui_dirty(); }
void TextView_setTextSize(View *v, float sp) { v->textSize = ui_sp(sp); ui_relayout(); }
void TextView_setTextSizeUnit(View *v, int u, float s) { DisplayMetrics dm; Context_getDisplayMetrics(NULL, &dm); v->textSize = TypedValue_applyDimension(u, s, &dm); ui_relayout(); }
void TextView_setGravity(View *v, int g) { v->tgravity = g; ui_dirty(); }
void TextView_setTypeface(View *v, Typeface *t) { v->tf = t; ui_relayout(); }
void TextView_setShadowLayer(View *v, float r, float dx, float dy, ColorInt c) { v->hasShadow = r > 0 || dx != 0 || dy != 0; v->shR = r; v->shDx = dx; v->shDy = dy; v->shC = c; ui_dirty(); }
void TextView_setOutline(View *v, float px, ColorInt c) { v->outPx = px; v->outC = c; ui_dirty(); }
void TextView_setSingleLine(View *v, bool s) { v->singleLine = s; ui_relayout(); }
void TextView_setMinWidth(View *v, int w) { v->minW = w; ui_relayout(); } void TextView_setMinHeight(View *v, int h) { v->minH = h; ui_relayout(); }
void TextView_setMaxWidth(View *v, int w) { v->maxW = w; ui_relayout(); }
void TextView_setCompoundDrawable(View *v, Bitmap *l, int pad) { v->compound = l; v->compPad = pad; ui_relayout(); }
void EditText_setHint(View *v, const char *s) { free(v->hint); v->hint = strdup(s ? s : ""); ui_dirty(); }
void EditText_setInputType(View *v, int t) { v->inputType = t; }
void ImageView_setImageBitmap(View *v, Bitmap *b) { v->bmp = b; ui_relayout(); }
void ImageView_setImageDrawable(View *v, Drawable *d) {
  if (d && d->kind == 1) { v->bmp = d->bmp; Drawable_free(d); View_setBackground(v, NULL); } else { v->bmp = NULL; View_setBackground(v, d); }
  ui_relayout();
}
void ImageView_setScaleType(View *v, int t) { v->scaleType = t; ui_dirty(); }
void ImageView_setAdjustViewBounds(View *v, bool a) { v->adjust = a; ui_relayout(); }
void SeekBar_setMax(View *v, int m) { v->smax = m < 1 ? 1 : m; if (v->sprog > v->smax) v->sprog = v->smax; ui_dirty(); }
void SeekBar_setProgress(View *v, int p) { p = p < 0 ? 0 : p > v->smax ? v->smax : p; if (p == v->sprog) return; v->sprog = p; ui_dirty(); if (v->onSeek) v->onSeek(v, p, false, v->seekUser); }
int  SeekBar_getProgress(const View *v) { return v->sprog; }
void SeekBar_setOnSeekBarChangeListener(View *v, OnSeekBarChangeCb cb, void *u) { v->onSeek = cb; v->seekUser = u; }
int seek_value_from_x(const View *v, float x) {
  float r = 8 * ui_density(), w = (float)(v->right - v->left) - 2 * r; if (w <= 0) return v->sprog;
  float f = (x - r) / w; f = f < 0 ? 0 : f > 1 ? 1 : f; return (int)(f * (float)v->smax + .5f);
}
void view_edit_activate(View *v) {
  char out[256]; if (ap_plat_osk(v->hint ? v->hint : "", v->text ? v->text : "", out, sizeof out, v->inputType == InputType_TYPE_CLASS_NUMBER)) TextView_setText(v, out);
}

/* ======================= scroll ======================= */
static void set_scroll_x(void *t, float v) { View *s = t; s->scrollX = (int)v; ui_dirty(); }
static void set_scroll_y(void *t, float v) { View *s = t; s->scrollY = (int)v; ui_dirty(); }
static int content_extent(const View *v, bool horiz) {
  int e = 0;
  if (v->kind == VK_LIST) { return v->list && v->list->nrows ? v->list->rows[v->list->nrows - 1]->bottom + (v->list->divH) : 0; }
  for (int i = 0; i < v->nkids; i++) { const View *c = v->kids[i]; if (c->vis == View_GONE) continue; e = imax(e, horiz ? c->right + v->pr : c->bottom + v->pb); }
  return e;
}
void scroll_by(View *v, int dx, int dy) {
  int W = v->right - v->left, H = v->bottom - v->top;
  int maxX = imax(0, content_extent(v, true) - W), maxY = imax(0, content_extent(v, false) - H);
  if (v->kind == VK_LIST) maxX = 0;
  int nx = imax(0, imin(maxX, v->scrollX + dx)), ny = imax(0, imin(maxY, v->scrollY + dy));
  if (nx != v->scrollX || ny != v->scrollY) { v->scrollX = nx; v->scrollY = ny; ui_dirty(); }
}
void ScrollView_smoothScrollTo(View *v, int x, int y) {
  if (v->scrollAnim) { ValueAnimator_free(v->scrollAnim); v->scrollAnim = NULL; }
  bool horiz = v->kind == VK_SCROLL && v->horizontal; int from = horiz ? v->scrollX : v->scrollY, to = horiz ? x : y;
  int W = v->right - v->left, H = v->bottom - v->top; int maxv = imax(0, content_extent(v, horiz) - (horiz ? W : H)); to = imax(0, imin(maxv, to));
  if (from == to) return;
  v->scrollAnim = ObjectAnimator_ofFloat(v, horiz ? set_scroll_x : set_scroll_y, (float)from, (float)to);
  ValueAnimator_setDuration(v->scrollAnim, 250); ValueAnimator_setInterpolator(v->scrollAnim, DecelerateInterpolator_new(1.f)); ValueAnimator_start(v->scrollAnim);
}
void scroll_ensure_visible(View *s, const View *child) {
  float cx, cy, sx, sy; view_abs_pos(child, &cx, &cy); view_abs_pos(s, &sx, &sy);
  float top = cy - sy, bottom = top + (float)(child->bottom - child->top), left = cx - sx, right = left + (float)(child->right - child->left);
  int W = s->right - s->left, H = s->bottom - s->top, dx = 0, dy = 0;
  if (top < 0) dy = (int)top; else if (bottom > (float)H) dy = (int)(bottom - (float)H);
  if (left < 0) dx = (int)left; else if (right > (float)W) dx = (int)(right - (float)W);
  if (s->kind == VK_SCROLL && s->horizontal) dy = 0; else if (s->kind == VK_SCROLL) dx = 0;
  if (dx || dy) scroll_by(s, dx, dy);
}

/* ======================= ListView ======================= */
void list_free_rows(View *v) { struct ListState *L = v->list; for (int i = 0; i < L->nrows; i++) View_free(L->rows[i]); free(L->rows); L->rows = NULL; L->nrows = 0; }
void ListView_setAdapter(View *v, const ListAdapter *a) { v->list->ad = *a; v->list->hasAd = true; list_free_rows(v); free(v->list->checked); v->list->checked = NULL; v->list->nchecked = 0; ui_relayout(); }
void ListView_notifyDataSetChanged(View *v) { list_free_rows(v); ui_relayout(); }
void ListView_setOnItemClickListener(View *v, OnItemClickCb cb, void *u) { v->list->onItem = cb; v->list->itemUser = u; }
void ListView_setChoiceMode(View *v, int m) { v->list->choice = m; }
void ListView_setDivider(View *v, ColorInt c, int h) { v->list->divColor = c; v->list->divH = h; ui_relayout(); }
bool ListView_isItemChecked(const View *v, int p) { return p >= 0 && p < v->list->nchecked && v->list->checked[p]; }
void ListView_setItemChecked(View *v, int p, bool c) {
  struct ListState *L = v->list; if (p < 0) return;
  if (p >= L->nchecked) { L->checked = realloc(L->checked, (size_t)(p + 1) * sizeof(bool)); for (int i = L->nchecked; i <= p; i++) L->checked[i] = false; L->nchecked = p + 1; }
  if (c && L->choice == ListView_CHOICE_MODE_SINGLE) for (int i = 0; i < L->nchecked; i++) L->checked[i] = false;
  L->checked[p] = c; ui_dirty();
}
void ListView_setSelection(View *v, int p) {
  struct ListState *L = v->list; int n = L->hasAd ? L->ad.getCount(L->ad.user) : 0; if (p < 0 || p >= n) return; L->selected = p; ui_dirty();
  if (p < L->nrows) { View *r = L->rows[p]; int H = v->bottom - v->top; if (r->top < v->scrollY) scroll_by(v, 0, r->top - v->scrollY); else if (r->bottom > v->scrollY + H) scroll_by(v, 0, r->bottom - v->scrollY - H); }
}
void ListView_smoothScrollToPosition(View *v, int p) { struct ListState *L = v->list; if (p >= 0 && p < L->nrows) ScrollView_smoothScrollTo(v, 0, L->rows[p]->top); }
static void build_rows(View *v) {
  struct ListState *L = v->list; if (L->rows || !L->hasAd) return; int n = L->ad.getCount(L->ad.user); if (n <= 0) return;
  L->rows = calloc((size_t)n, sizeof *L->rows); L->nrows = n;
  for (int i = 0; i < n; i++) {
    View *r = L->ad.getView ? L->ad.getView(L->ad.user, i, NULL) : NULL;
    if (!r) { r = TextView_new(L->ad.getItemText ? L->ad.getItemText(L->ad.user, i) : ""); float d = ui_density(); View_setPadding(r, (int)(12 * d), (int)(10 * d), (int)(12 * d), (int)(10 * d)); TextView_setTextSize(r, 16); TextView_setTextColor(r, Color_WHITE); }
    r->parent = v; L->rows[i] = r;
  }
}
void list_measure(View *v, Spec ws, Spec hs) {
  struct ListState *L = v->list; build_rows(v); int W = ws.mode == MS_UNSPEC ? 200 : ws.size, total = 0;
  for (int i = 0; i < L->nrows; i++) { View *r = L->rows[i]; view_measure(r, spec_make(MS_EXACT, W - v->pl - v->pr), spec_make(MS_UNSPEC, 0)); total += r->mh + L->divH; }
  v->mw = ws.mode == MS_UNSPEC ? W : (ws.mode == MS_EXACT ? ws.size : imin(W, ws.size));
  v->mh = hs.mode == MS_EXACT ? hs.size : hs.mode == MS_ATMOST ? imin(total + v->pt + v->pb, hs.size) : total + v->pt + v->pb;
}
void list_layout(View *v) {
  struct ListState *L = v->list; int y = v->pt;
  for (int i = 0; i < L->nrows; i++) { View *r = L->rows[i]; view_layout(r, v->pl, y, v->pl + r->mw, y + r->mh); y += r->mh + L->divH; }
  scroll_by(v, 0, 0);
}
static int row_at(View *v, float ly) {
  struct ListState *L = v->list; float y = ly + (float)v->scrollY; for (int i = 0; i < L->nrows; i++) if (y >= (float)L->rows[i]->top && y < (float)(L->rows[i]->bottom + L->divH)) return i; return -1;
}
bool list_click_row(View *v, int p) {
  struct ListState *L = v->list; if (p < 0 || p >= L->nrows) return false;
  if (L->choice == ListView_CHOICE_MODE_MULTIPLE) ListView_setItemChecked(v, p, !ListView_isItemChecked(v, p)); else if (L->choice == ListView_CHOICE_MODE_SINGLE) ListView_setItemChecked(v, p, true);
  L->selected = p; ui_dirty(); if (L->onItem) L->onItem(v, L->rows[p], p, L->itemUser); return true;
}
bool list_click_at(View *v, float lx, float ly) { (void)lx; return list_click_row(v, row_at(v, ly)); }
void list_draw_extra(View *v, Canvas *c, float alpha) {
  struct ListState *L = v->list; int H = v->bottom - v->top, W = v->right - v->left; Canvas_save(c); Canvas_clipRect(c, 0, 0, (float)W, (float)H); Canvas_translate(c, 0, (float)-v->scrollY);
  for (int i = 0; i < L->nrows; i++) {
    View *r = L->rows[i]; if (r->bottom < v->scrollY || r->top > v->scrollY + H) continue;
    Paint p; Paint_init(&p, 0);
    if (ListView_isItemChecked(v, i)) { Paint_setColor(&p, mula(0x6633B5E5u, alpha)); Canvas_drawRect(c, (float)r->left, (float)r->top, (float)r->right, (float)r->bottom, &p); }
    view_draw(r, c, alpha, false);
    if (i == L->selected && v->focused) { Paint s; Paint_init(&s, 0); Paint_setStyle(&s, Paint_Style_STROKE); Paint_setStrokeWidth(&s, 2); Paint_setColor(&s, mula(0xFFFFD34Du, alpha)); Canvas_drawRect(c, (float)r->left + 1, (float)r->top + 1, (float)r->right - 1, (float)r->bottom - 1, &s); }
    if (L->divH > 0) { Paint d; Paint_init(&d, 0); Paint_setColor(&d, mula(L->divColor, alpha)); Canvas_drawRect(c, (float)r->left, (float)r->bottom, (float)r->right, (float)(r->bottom + L->divH), &d); }
  }
  Canvas_restore(c);
}
struct ArrayAdapter { char **s; int n, cap; };
ArrayAdapter *ArrayAdapter_new(void) { return calloc(1, sizeof(ArrayAdapter)); }
void ArrayAdapter_add(ArrayAdapter *a, const char *s) { if (a->n == a->cap) { a->cap = a->cap ? a->cap * 2 : 8; a->s = realloc(a->s, (size_t)a->cap * sizeof *a->s); } a->s[a->n++] = strdup(s ? s : ""); }
void ArrayAdapter_clear(ArrayAdapter *a) { for (int i = 0; i < a->n; i++) free(a->s[i]); a->n = 0; }
int ArrayAdapter_getCount(const ArrayAdapter *a) { return a->n; }
const char *ArrayAdapter_getItem(const ArrayAdapter *a, int p) { return p >= 0 && p < a->n ? a->s[p] : NULL; }
static int aa_count(void *u) { return ArrayAdapter_getCount(u); } static const char *aa_text(void *u, int p) { return ArrayAdapter_getItem(u, p); }
ListAdapter ArrayAdapter_asListAdapter(ArrayAdapter *a) { ListAdapter l = { aa_count, aa_text, NULL, a }; return l; }
void ArrayAdapter_free(ArrayAdapter *a) { if (!a) return; ArrayAdapter_clear(a); free(a->s); free(a); }

/* ======================= desenho ======================= */
static void draw_text_block(View *v, Canvas *c, float alpha, int w, int h) {
  Paint p; text_paint(v, &p, alpha); bool showHint = v->kind == VK_EDIT && (!v->text || !*v->text) && v->hint;
  const char *s = showHint ? v->hint : (v->text ? v->text : ""); if (showHint) Paint_setColor(&p, mula(0xFF888888u, alpha));
  int extra = v->compound ? v->compound->width + v->compPad : 0; int cl = v->pl + extra, cw = w - v->pl - v->pr - extra, ch = h - v->pt - v->pb;
  Paint_FontMetrics fm; float lh = Paint_getFontMetrics(&p, &fm); int st[32], ln[32]; int n = v->singleLine ? 1 : text_wrap(&p, s, (float)cw, st, ln, 32);
  if (v->singleLine) { st[0] = 0; ln[0] = (int)strlen(s); }
  float total = lh * (float)n, y0 = (float)v->pt; int vg = v->tgravity & 0x70, hg = v->tgravity & 7;
  if (vg == Gravity_CENTER_VERTICAL) y0 += ((float)ch - total) / 2; else if (vg == Gravity_BOTTOM) y0 += (float)ch - total;
  if (v->compound) { Paint bp; Paint_init(&bp, Paint_FILTER_BITMAP_FLAG); Paint_setAlpha(&bp, (int)(255 * alpha)); Canvas_drawBitmap(c, v->compound, (float)v->pl, (float)v->pt + ((float)ch - (float)v->compound->height) / 2, &bp); }
  for (int i = 0; i < n; i++) {
    char b[512]; int l = ln[i] < 511 ? ln[i] : 511; memcpy(b, s + st[i], (size_t)l); b[l] = 0; float lw = Paint_measureText(&p, b), x = (float)cl;
    if (hg == Gravity_CENTER_HORIZONTAL) x += ((float)cw - lw) / 2; else if (hg == Gravity_RIGHT) x += (float)cw - lw;
    float base = y0 + lh * (float)i - fm.ascent;
    if (v->hasShadow) { Paint sp = p; Paint_setColor(&sp, mula(v->shC, alpha)); Canvas_drawText(c, b, x + v->shDx, base + v->shDy, &sp); }
    if (v->outPx > 0) { Paint op = p; float o = v->outPx; Paint_setColor(&op, mula(v->outC, alpha)); for (int k = 0; k < 8; k++) { static const float ox[8] = { -1, 1, 0, 0, -.7f, .7f, -.7f, .7f }, oy[8] = { 0, 0, -1, 1, -.7f, -.7f, .7f, .7f }; Canvas_drawText(c, b, x + ox[k] * o, base + oy[k] * o, &op); } }
    Canvas_drawText(c, b, x, base, &p);
  }
}
void view_draw_content(View *v, Canvas *c, float alpha) {
  int w = v->right - v->left, h = v->bottom - v->top;
  switch (v->kind) {
    case VK_TEXT: case VK_BUTTON: draw_text_block(v, c, alpha, w, h); break;
    case VK_EDIT: {
      draw_text_block(v, c, alpha, w, h); Paint u; Paint_init(&u, 0); Paint_setColor(&u, mula(v->focused ? 0xFF33B5E5u : 0xFF888888u, alpha)); Canvas_drawRect(c, 0, (float)h - 2, (float)w, (float)h, &u); break;
    }
    case VK_IMAGE: {
      if (!v->bmp || v->bmp->recycled) break; int bw = v->bmp->width, bh = v->bmp->height; float cl = (float)v->pl, ct = (float)v->pt, cw = (float)(w - v->pl - v->pr), chh = (float)(h - v->pt - v->pb);
      Paint p; Paint_init(&p, Paint_FILTER_BITMAP_FLAG); Paint_setAlpha(&p, (int)(255 * alpha)); RectF d = { cl, ct, cl + cw, ct + chh }; Rect src = { 0, 0, bw, bh };
      if (v->scaleType == ImageView_FIT_CENTER) { float s = fminf(cw / (float)bw, chh / (float)bh), dw = (float)bw * s, dh = (float)bh * s; d.left = cl + (cw - dw) / 2; d.top = ct + (chh - dh) / 2; d.right = d.left + dw; d.bottom = d.top + dh; }
      else if (v->scaleType == ImageView_CENTER_CROP) { float s = fmaxf(cw / (float)bw, chh / (float)bh), vw = cw / s, vh = chh / s; src.left = (int)(((float)bw - vw) / 2); src.top = (int)(((float)bh - vh) / 2); src.right = src.left + (int)vw; src.bottom = src.top + (int)vh; }
      else if (v->scaleType == ImageView_CENTER) { d.left = cl + (cw - (float)bw) / 2; d.top = ct + (chh - (float)bh) / 2; d.right = d.left + (float)bw; d.bottom = d.top + (float)bh; }
      Canvas_drawBitmapRect(c, v->bmp, &src, &d, &p); break;
    }
    case VK_SEEK: {
      float d = ui_density(), r = 8 * d, y = (float)h / 2, tw = (float)w - 2 * r, f = (float)v->sprog / (float)v->smax; Paint p; Paint_init(&p, 0);
      Paint_setColor(&p, mula(0xFF888888u, alpha)); Canvas_drawRect(c, r, y - 2 * d, r + tw, y + 2 * d, &p);
      Paint_setColor(&p, mula(0xFF33B5E5u, alpha)); Canvas_drawRect(c, r, y - 2 * d, r + tw * f, y + 2 * d, &p); Canvas_drawCircle(c, r + tw * f, y, r, &p); break;
    }
    case VK_CUSTOM: if (v->cdraw) v->cdraw(v->cobj, c); break;
    default: break;
  }
}
void view_draw(View *v, Canvas *c, float alpha, bool showFocus) {
  if (v->vis != View_VISIBLE) return; float a = alpha * v->alpha; if (a <= 0.001f) return;
  int w = v->right - v->left, h = v->bottom - v->top;
  Canvas_save(c); Canvas_translate(c, (float)v->left + v->tx, (float)v->top + v->ty);
  if (v->sx != 1.f || v->sy != 1.f || v->rot != 0.f || v->roy != 0.f) {
    float ry = cosf(v->roy * 0.017453292f); if (fabsf(ry) < 0.02f) { Canvas_restore(c); return; }          /* de lado: some */
    float px = v->pivSet ? v->pivx : (float)w / 2, py = v->pivSet ? v->pivy : (float)h / 2; Canvas_translate(c, px, py); Canvas_rotate(c, v->rot); Canvas_scale(c, v->sx * ry, v->sy); Canvas_translate(c, -px, -py); }
  int state = (v->pressed ? State_PRESSED : 0) | (!v->enabled ? State_DISABLED : 0) | (v->focused ? State_FOCUSED : 0);
  if (v->bg) Drawable_draw(v->bg, c, 0, 0, (float)w, (float)h, state, a);
  else if (v->hasBgColor) { Paint p; Paint_init(&p, 0); Paint_setColor(&p, mula(v->bgColor, a)); Canvas_drawRect(c, 0, 0, (float)w, (float)h, &p); }
  else if (v->kind == VK_BUTTON) { Paint p; Paint_init(&p, 0); Paint_setColor(&p, mula(!v->enabled ? 0xFF777777u : v->pressed ? 0xFFAAAAAAu : 0xFFDDDDDDu, a)); RectF r = { 0, 0, (float)w, (float)h }; Canvas_drawRoundRect(c, &r, 4 * ui_density(), 4 * ui_density(), &p); }
  view_draw_content(v, c, a);
  if (v->kind == VK_LIST) list_draw_extra(v, c, a);
  if (v->nkids) {
    Canvas_save(c); Canvas_clipRect(c, 0, 0, (float)w, (float)h); if (v->kind == VK_SCROLL) Canvas_translate(c, (float)-v->scrollX, (float)-v->scrollY);
    for (int i = 0; i < v->nkids; i++) view_draw(v->kids[i], c, a, showFocus);
    Canvas_restore(c);
  }
  if (showFocus && v->focused && v->kind != VK_LIST) { Paint s; Paint_init(&s, 0); Paint_setStyle(&s, Paint_Style_STROKE); Paint_setStrokeWidth(&s, 2); Paint_setColor(&s, mula(0xFFFFD34Du, a)); Canvas_drawRect(c, 1, 1, (float)w - 1, (float)h - 1, &s); }
  Canvas_restore(c);
}
