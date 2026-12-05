#include "ui_internal.h"

int g_ui_gen = 1; bool g_ui_layout_dirty = true;
float ui_density(void) { DisplayMetrics dm; Context_getDisplayMetrics(NULL, &dm); return dm.density; }
float ui_sp(float sp) { DisplayMetrics dm; Context_getDisplayMetrics(NULL, &dm); return TypedValue_applyDimension(TypedValue_COMPLEX_UNIT_SP, sp, &dm); }
Spec spec_make(int m, int s) { Spec r = { m, s }; return r; }
static int imax(int a, int b) { return a > b ? a : b; } static int imin(int a, int b) { return a < b ? a : b; }

/* ======================= LayoutParams ======================= */
LayoutParams LayoutParams_make(int w, int h) { LayoutParams lp; memset(&lp, 0, sizeof lp); lp.width = w; lp.height = h; lp.gravity = -1; lp.below = lp.above = lp.rightOf = lp.leftOf = -1; return lp; }
void LayoutParams_setMargins(LayoutParams *lp, int l, int t, int r, int b) { lp->ml = l; lp->mt = t; lp->mr = r; lp->mb = b; }
void LayoutParams_addRule(LayoutParams *lp, int rule, int anchor) {
  lp->rules |= (uint32_t)rule;
  if (rule == RelativeLayout_BELOW) lp->below = anchor; else if (rule == RelativeLayout_ABOVE) lp->above = anchor;
  else if (rule == RelativeLayout_RIGHT_OF) lp->rightOf = anchor; else if (rule == RelativeLayout_LEFT_OF) lp->leftOf = anchor;
}

/* ======================= Drawables ======================= */
static Drawable *dnew(int kind) { Drawable *d = calloc(1, sizeof *d); if (d) d->kind = kind; return d; }
Drawable *GradientDrawable_new(void) { return dnew(0); }
void GradientDrawable_setColor(Drawable *d, ColorInt c) { d->color = c; d->hasColor = true; d->ncols = 0; ui_dirty(); }
void GradientDrawable_setColors(Drawable *d, int o, const ColorInt *c, int n) { d->orient = o; d->ncols = n > 8 ? 8 : n; memcpy(d->cols, c, (size_t)d->ncols * sizeof *c); d->hasColor = false; ui_dirty(); }
void GradientDrawable_setCornerRadius(Drawable *d, float r) { d->radius = r; ui_dirty(); }
void GradientDrawable_setCornerRadii(Drawable *d, const float r[8]) { float m = 0; for (int i = 0; i < 8; i++) if (r[i] > m) m = r[i]; d->radius = m; ui_dirty(); }
void GradientDrawable_setStroke(Drawable *d, int w, ColorInt c) { d->strokeW = w; d->strokeC = c; ui_dirty(); }
Drawable *BitmapDrawable_new(Bitmap *b) { Drawable *d = dnew(1); if (d) d->bmp = b; return d; }
Drawable *SliceDrawable_new(Bitmap *b, const int caps[4], float scale) { Drawable *d = dnew(3); if (d) { d->bmp = b; d->scale = scale; if (caps) memcpy(d->cap, caps, sizeof d->cap); } return d; }
Drawable *GradientDrawable_vertical(ColorInt top, ColorInt bottom) { Drawable *d = dnew(0); ColorInt c[2] = { top, bottom }; if (d) GradientDrawable_setColors(d, GradientDrawable_TOP_BOTTOM, c, 2); return d; }
Drawable *StateListDrawable_new(void) { return dnew(2); }
void StateListDrawable_addState(Drawable *d, int mask, Drawable *c) { if (d->nst < 8) { d->st[d->nst].mask = mask; d->st[d->nst].d = c; d->nst++; } }
void Drawable_free(Drawable *d) { if (!d) return; for (int i = 0; i < d->nst; i++) Drawable_free(d->st[i].d); free(d); }
int Drawable_getIntrinsicWidth(const Drawable *d) { return d && d->kind == 1 && d->bmp ? d->bmp->width : -1; }
int Drawable_getIntrinsicHeight(const Drawable *d) { return d && d->kind == 1 && d->bmp ? d->bmp->height : -1; }
static ColorInt mula(ColorInt c, float a) { return (c & 0x00FFFFFFu) | ((uint32_t)(Color_alpha(c) * (a < 0 ? 0 : a > 1 ? 1 : a) + .5f) << 24); }
void Drawable_draw(const Drawable *d, Canvas *c, float l, float t, float r, float b, int state, float alpha) {
  if (!d || r <= l || b <= t) return;
  if (d->kind == 2) {
    for (int i = 0; i < d->nst; i++) if ((d->st[i].mask & state) == d->st[i].mask) { Drawable_draw(d->st[i].d, c, l, t, r, b, state, alpha); return; }
    return;
  }
  if (d->kind == 1) { if (!d->bmp || d->bmp->recycled) return; Paint p; Paint_init(&p, Paint_FILTER_BITMAP_FLAG); Paint_setAlpha(&p, (int)(255 * alpha)); RectF dst = { l, t, r, b }; Canvas_drawBitmapRect(c, d->bmp, NULL, &dst, &p); return; }
  if (d->kind == 3) {                                       /* placa do menu: 3x3 pedacos */
    if (!d->bmp || d->bmp->recycled) return;
    int W = d->bmp->width, H = d->bmp->height; bool fix = d->scale > 0; float w = r - l, h = b - t, s = fix ? d->scale : h / (float)H;
    float cl = d->cap[0] * s, cr = d->cap[2] * s, ct = fix ? d->cap[1] * s : 0, cb = fix ? d->cap[3] * s : 0;
    if (cl + cr > w) { float k = w / (cl + cr); cl *= k; cr *= k; }
    if (ct + cb > h) { float k = h / (ct + cb); ct *= k; cb *= k; }
    int sx[4] = { 0, d->cap[0], W - d->cap[2], W }, sy[4] = { 0, fix ? d->cap[1] : 0, fix ? H - d->cap[3] : H, H };
    float dx[4] = { l, floorf(l + cl + .5f), floorf(r - cr + .5f), r }, dy[4] = { t, floorf(t + ct + .5f), floorf(b - cb + .5f), b };
    Paint p; Paint_init(&p, Paint_FILTER_BITMAP_FLAG); Paint_setAlpha(&p, (int)(255 * alpha));
    for (int y = 0; y < 3; y++) for (int x = 0; x < 3; x++) {
      if (sx[x + 1] <= sx[x] || sy[y + 1] <= sy[y] || dx[x + 1] <= dx[x] || dy[y + 1] <= dy[y]) continue;
      Rect src = { sx[x], sy[y], sx[x + 1], sy[y + 1] }; RectF dst = { dx[x], dy[y], dx[x + 1], dy[y + 1] };
      Canvas_drawBitmapRect(c, d->bmp, &src, &dst, &p);
    }
    return;
  }
  Paint p; Paint_init(&p, 0); RectF rr = { l, t, r, b }; Shader *sh = NULL;
  if (d->ncols >= 2) {
    float x0 = l, y0 = t, x1 = l, y1 = b;
    if (d->orient == GradientDrawable_LEFT_RIGHT) { x1 = r; y1 = t; } else if (d->orient == GradientDrawable_RIGHT_LEFT) { x0 = r; x1 = l; y1 = t; } else if (d->orient == GradientDrawable_BOTTOM_TOP) { y0 = b; y1 = t; }
    ColorInt cs[8]; for (int i = 0; i < d->ncols; i++) cs[i] = mula(d->cols[i], alpha);
    sh = LinearGradient_new(x0, y0, x1, y1, cs, NULL, d->ncols); Paint_setShader(&p, sh); Paint_setColor(&p, Color_WHITE);
  } else if (d->hasColor) Paint_setColor(&p, mula(d->color, alpha)); else { if (!d->strokeW) return; goto stroke; }
  if (d->radius > 0) Canvas_drawRoundRect(c, &rr, d->radius, d->radius, &p); else Canvas_drawRect(c, l, t, r, b, &p);
  if (sh) Shader_free(sh);
stroke:
  if (d->strokeW > 0) {
    Paint s; Paint_init(&s, 0); Paint_setStyle(&s, Paint_Style_STROKE); Paint_setStrokeWidth(&s, (float)d->strokeW); Paint_setStrokeJoin(&s, Paint_Join_ROUND); Paint_setColor(&s, mula(d->strokeC, alpha));
    float h = d->strokeW * .5f; RectF in = { l + h, t + h, r - h, b - h };
    if (d->radius > 0) Canvas_drawRoundRect(c, &in, d->radius, d->radius, &s); else Canvas_drawRect(c, in.left, in.top, in.right, in.bottom, &s);
  }
}

/* ======================= criacao ======================= */
static int g_next_id = 0x7f000000;
int View_generateViewId(void) { return ++g_next_id; }
static void custom_forget(View *v);
static View *vnew(UKind k) {
  View *v = calloc(1, sizeof *v); if (!v) return NULL; v->kind = k; v->lp = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); v->id = -1; v->enabled = true; v->alpha = 1.f; v->sx = v->sy = 1.f;
  v->textColor = Color_BLACK; v->textSize = ui_sp(14); v->tgravity = Gravity_TOP | Gravity_LEFT; v->maxW = -1; v->smax = 100; v->lgravity = Gravity_TOP | Gravity_LEFT; return v;
}
View *View_new(void) { return vnew(VK_PLAIN); }
View *LinearLayout_new(int o) { View *v = vnew(VK_LINEAR); if (v) v->orient = o; return v; }
View *FrameLayout_new(void) { return vnew(VK_FRAME); }
View *RelativeLayout_new(void) { return vnew(VK_RELATIVE); }
View *ScrollView_new(bool h) { View *v = vnew(VK_SCROLL); if (v) v->horizontal = h; return v; }
View *TextView_new(const char *s) { View *v = vnew(VK_TEXT); if (v) v->text = strdup(s ? s : ""); return v; }
View *Button_new(const char *s) {
  View *v = vnew(VK_BUTTON); if (!v) return NULL; v->text = strdup(s ? s : ""); v->clickable = true; v->focusable = true; v->tgravity = Gravity_CENTER; v->textColor = Color_BLACK;
  float d = ui_density(); v->pl = v->pr = (int)(12 * d); v->pt = v->pb = (int)(6 * d); return v;
}
View *ImageView_new(void) { return vnew(VK_IMAGE); }
View *ImageButton_new(void) { View *v = vnew(VK_IMAGE); if (v) { v->clickable = true; v->focusable = true; } return v; }
View *SeekBar_new(void) { View *v = vnew(VK_SEEK); if (v) { v->clickable = true; v->focusable = true; } return v; }
View *EditText_new(void) {
  View *v = vnew(VK_EDIT); if (!v) return NULL; v->text = strdup(""); v->clickable = true; v->focusable = true; v->inputType = InputType_TYPE_CLASS_TEXT;
  float d = ui_density(); v->pl = v->pr = (int)(6 * d); v->pt = v->pb = (int)(4 * d); return v;
}
View *ListView_new(void) { View *v = vnew(VK_LIST); if (v) { v->list = calloc(1, sizeof *v->list); v->list->selected = -1; v->clickable = true; v->focusable = true; v->list->divH = 0; } return v; }
void View_free(View *v) {
  if (!v) return; ui_root_forget(v); for (int i = 0; i < v->nkids; i++) View_free(v->kids[i]);
  if (v->list) { list_free_rows(v); free(v->list->checked); free(v->list); }
  if (v->anim) ValueAnimator_free(v->anim); if (v->scrollAnim) ValueAnimator_free(v->scrollAnim);
  View_clearAnimation(v);
  if (v->kind == VK_CUSTOM) custom_forget(v);
  Drawable_free(v->bg); free(v->kids); free(v->text); free(v->hint); free(v); ui_relayout();
}

/* ======================= views customizadas (classes traduzidas) ======================= */
static struct { void *obj; View *host; } *g_cust; static int g_ncust, g_ccap;
View *ui_custom_register(void *obj, UiCustomDraw draw) {
  if (!obj) return NULL;
  View *v = vnew(VK_CUSTOM); if (!v) return NULL; v->cobj = obj; v->cdraw = draw;
  if (g_ncust == g_ccap) { g_ccap = g_ccap ? g_ccap * 2 : 16; g_cust = realloc(g_cust, (size_t)g_ccap * sizeof *g_cust); }
  g_cust[g_ncust].obj = obj; g_cust[g_ncust].host = v; g_ncust++; return v;
}
View *ui_custom_host(void *p) {
  for (int i = g_ncust - 1; i >= 0; i--) if (g_cust[i].obj == p) return g_cust[i].host;
  return (View *)p;
}
static void custom_forget(View *v) { for (int i = 0; i < g_ncust; i++) if (g_cust[i].host == v) { g_cust[i] = g_cust[--g_ncust]; return; } }

/* ======================= arvore ======================= */
void ViewGroup_addView(View *p, View *c, const LayoutParams *lp) {
  p = ui_custom_host(p); c = ui_custom_host(c);
  if (!p || !c) return; if (c->parent) ViewGroup_removeView(c->parent, c);
  if (p->nkids == p->kcap) { p->kcap = p->kcap ? p->kcap * 2 : 4; p->kids = realloc(p->kids, (size_t)p->kcap * sizeof *p->kids); }
  p->kids[p->nkids++] = c; c->parent = p; if (lp) c->lp = *lp; ui_relayout();
}
void ViewGroup_removeView(View *p, View *c) {
  p = ui_custom_host(p); c = ui_custom_host(c); if (!p || !c) return;
  for (int i = 0; i < p->nkids; i++) if (p->kids[i] == c) { memmove(&p->kids[i], &p->kids[i + 1], (size_t)(p->nkids - i - 1) * sizeof *p->kids); p->nkids--; c->parent = NULL; ui_relayout(); return; }
}
void ViewGroup_removeAllViews(View *p) { for (int i = 0; i < p->nkids; i++) View_free(p->kids[i]); p->nkids = 0; ui_relayout(); }
int ViewGroup_getChildCount(const View *p) { return p->nkids; }
View *ViewGroup_getChildAt(const View *p, int i) { return i >= 0 && i < p->nkids ? p->kids[i] : NULL; }
View *View_getParent(const View *v) { return v->parent; }
View *View_findViewById(View *r, int id) { if (r->id == id) return r; for (int i = 0; i < r->nkids; i++) { View *f = View_findViewById(r->kids[i], id); if (f) return f; } return NULL; }

/* ======================= setters / getters ======================= */
void View_setId(View *v, int id) { v->id = id; } int View_getId(const View *v) { return v->id; }
void View_setTag(View *v, void *t) { v->tag = t; } void *View_getTag(const View *v) { return v->tag; }
void View_setVisibility(View *v, int vis) { if (v->vis != vis) { v->vis = vis; ui_relayout(); } } int View_getVisibility(const View *v) { return v->vis; }
void View_setLayoutParams(View *v, const LayoutParams *lp) { v->lp = *lp; ui_relayout(); } LayoutParams *View_getLayoutParams(View *v) { return &v->lp; }
void View_setPadding(View *v, int l, int t, int r, int b) { v->pl = l; v->pt = t; v->pr = r; v->pb = b; ui_relayout(); }
void View_setBackgroundColor(View *v, ColorInt c) { Drawable_free(v->bg); v->bg = NULL; v->bgColor = c; v->hasBgColor = true; ui_dirty(); }
void View_setBackground(View *v, Drawable *d) { if (v->bg != d) Drawable_free(v->bg); v->bg = d; v->hasBgColor = false; ui_dirty(); }
void View_setAlpha(View *v, float a) { v->alpha = a < 0 ? 0 : a > 1 ? 1 : a; ui_dirty(); } float View_getAlpha(const View *v) { return v->alpha; }
void View_setScaleX(View *v, float s) { v->sx = s; ui_dirty(); } void View_setScaleY(View *v, float s) { v->sy = s; ui_dirty(); }
void View_setPivotX(View *v, float p) { v->pivx = p; v->pivSet = true; ui_dirty(); } void View_setPivotY(View *v, float p) { v->pivy = p; v->pivSet = true; ui_dirty(); }
void View_setTranslationX(View *v, float t) { v->tx = t; ui_dirty(); } void View_setTranslationY(View *v, float t) { v->ty = t; ui_dirty(); }
void View_setRotation(View *v, float d) { v->rot = d; ui_dirty(); }
void View_setRotationY(View *v, float d) { v->roy = d; ui_dirty(); } float View_getRotationY(const View *v) { return v->roy; }
void View_setX(View *v, float x) { v->tx = x - (float)v->left; ui_dirty(); } void View_setY(View *v, float y) { v->ty = y - (float)v->top; ui_dirty(); }
float View_getX(const View *v) { return (float)v->left + v->tx; } float View_getY(const View *v) { return (float)v->top + v->ty; }
void View_setEnabled(View *v, bool e) { v->enabled = e; ui_dirty(); } bool View_isEnabled(const View *v) { return v->enabled; }
void View_setClickable(View *v, bool c) { v->clickable = c; } void View_setFocusable(View *v, bool f) { v->focusable = f; }
int View_getLeft(const View *v) { return v->left; } int View_getTop(const View *v) { return v->top; } int View_getRight(const View *v) { return v->right; } int View_getBottom(const View *v) { return v->bottom; }
int View_getWidth(const View *v, ...) { v = ui_custom_host((void *)v); return v->right - v->left; } int View_getHeight(const View *v, ...) { v = ui_custom_host((void *)v); return v->bottom - v->top; }
int View_getMeasuredWidth(const View *v, ...) { return v->mw; } int View_getMeasuredHeight(const View *v, ...) { return v->mh; }
void View_invalidate(View *v) { (void)v; ui_dirty(); }
void View_post(View *v, Task fn, void *u) { (void)v; Handler *h = Handler_new(Looper_getMainLooper()); Handler_post(h, fn, u); /* handler vaza 1 struct por chamada: aceitavel */ }
void View_postDelayed(View *v, Task fn, void *u, int ms) { (void)v; Handler *h = Handler_new(Looper_getMainLooper()); Handler_postDelayed(h, fn, u, ms); }
void View_setOnClickListener(View *v, OnClickCb cb, void *u) { v->onClick = cb; v->clickUser = u; v->clickable = cb != NULL || v->kind == VK_BUTTON; }
void View_setOnTouchListener(View *v, OnViewTouchCb cb, void *u) { v->onTouch = cb; v->touchUser = u; }
void View_setOnKeyListener(View *v, OnViewKeyCb cb, void *u) { v->onKey = cb; v->keyUser = u; }
bool View_performClick(View *v) { if (v->kind == VK_EDIT) { view_edit_activate(v); return true; } if (v->onClick) { v->onClick(v, v->clickUser); return true; } return false; }
void View_getLocationInWindow(const View *v, int o[2]) { float x, y; view_abs_pos(v, &x, &y); o[0] = (int)(x + .5f); o[1] = (int)(y + .5f); }
void view_abs_pos(const View *v, float *x, float *y) {
  float ax = 0, ay = 0;
  for (const View *c = v; c; c = c->parent) { ax += (float)c->left + c->tx; ay += (float)c->top + c->ty; if (c->parent && (c->parent->kind == VK_SCROLL || c->parent->kind == VK_LIST)) { ax -= (float)c->parent->scrollX; ay -= (float)c->parent->scrollY; } }
  *x = ax; *y = ay;
}
void LinearLayout_setOrientation(View *v, int o) { v->orient = o; ui_relayout(); } void LinearLayout_setGravity(View *v, int g) { v->lgravity = g; ui_relayout(); }
int ScrollView_getScrollX(const View *v) { return v->scrollX; } int ScrollView_getScrollY(const View *v) { return v->scrollY; }

/* ======================= medicao ======================= */
static int resolve(Spec s, int desired) { return s.mode == MS_EXACT ? s.size : s.mode == MS_ATMOST ? imin(desired, s.size) : desired; }
static Spec child_spec(Spec p, int used, int dim) {                  /* used = padding + margens no eixo */
  int avail = imax(0, p.size - used);
  if (dim >= 0) return spec_make(MS_EXACT, dim);
  if (dim == LP_MATCH_PARENT) return p.mode == MS_UNSPEC ? spec_make(MS_UNSPEC, 0) : spec_make(MS_EXACT, avail);
  return p.mode == MS_UNSPEC ? spec_make(MS_UNSPEC, 0) : spec_make(MS_ATMOST, avail);
}
static bool gone(const View *c) { return c->vis == View_GONE; }

float text_line_height(const Paint *p) { Paint_FontMetrics fm; return Paint_getFontMetrics(p, &fm); }
void text_paint(const View *v, Paint *p, float alpha) {
  Paint_init(p, Paint_ANTI_ALIAS_FLAG); Paint_setTextSize(p, v->textSize); if (v->tf) Paint_setTypeface(p, v->tf);
  ColorInt c = v->textColor; if (!v->enabled) c = mula(c, 0.5f); Paint_setColor(p, mula(c, alpha));
}
int text_wrap(const Paint *p, const char *s, float maxW, int *st, int *ln, int maxL) {
  int n = 0; const char *cur = s; size_t total = strlen(s);
  while (n < maxL) {
    const char *nl = strchr(cur, '\n'); size_t seg = nl ? (size_t)(nl - cur) : strlen(cur); size_t pos = 0;
    if (seg == 0) { st[n] = (int)(cur - s); ln[n] = 0; n++; }
    while (pos < seg && n < maxL) {
      size_t end = pos, lastSp = (size_t)-1; char buf[512];
      while (end < seg) {
        size_t nxt = end + 1; while (nxt < seg && ((unsigned char)cur[nxt] & 0xC0) == 0x80) nxt++;        /* nao corta UTF-8 */
        size_t len = nxt - pos; if (len >= sizeof buf) break; memcpy(buf, cur + pos, len); buf[len] = 0;
        if (maxW > 0 && Paint_measureText(p, buf) > maxW && end > pos) break;
        if (cur[end] == ' ') lastSp = end; end = nxt;
      }
      if (end < seg && lastSp != (size_t)-1 && lastSp > pos) { st[n] = (int)(cur - s + pos); ln[n] = (int)(lastSp - pos); n++; pos = lastSp + 1; }
      else { st[n] = (int)(cur - s + pos); ln[n] = (int)(end - pos); n++; pos = end; }
    }
    if (!nl) break; cur = nl + 1; if (cur - s >= (long)total && n < maxL) { st[n] = (int)total; ln[n] = 0; n++; break; }
  }
  return n ? n : (st[0] = 0, ln[0] = 0, 1);
}

void view_content_size(View *v, Spec ws, Spec hs, int *cw, int *ch) {
  *cw = *ch = 0;
  switch (v->kind) {
    case VK_TEXT: case VK_BUTTON: case VK_EDIT: {
      Paint p; text_paint(v, &p, 1.f); const char *s = (v->text && *v->text) ? v->text : (v->kind == VK_EDIT && v->hint ? v->hint : "");
      float lh = text_line_height(&p); int extra = v->compound ? v->compound->width + v->compPad : 0;
      float maxw = (ws.mode != MS_UNSPEC && !v->singleLine) ? (float)(ws.size - v->pl - v->pr - extra) : 0; if (v->maxW > 0 && (maxw <= 0 || maxw > v->maxW)) maxw = (float)v->maxW;
      int st[32], ln[32], n = v->singleLine ? 1 : text_wrap(&p, s, maxw, st, ln, 32); float wmax = 0;
      if (v->singleLine) wmax = Paint_measureText(&p, s);
      else for (int i = 0; i < n; i++) { char b[512]; int l = ln[i] < 511 ? ln[i] : 511; memcpy(b, s + st[i], (size_t)l); b[l] = 0; float w = Paint_measureText(&p, b); if (w > wmax) wmax = w; }
      *cw = (int)ceilf(wmax) + extra; *ch = (int)ceilf(lh * (float)n); if (v->compound && v->compound->height > *ch) *ch = v->compound->height;
      if (v->kind == VK_EDIT && *cw < (int)(120 * ui_density())) *cw = (int)(120 * ui_density());
      *cw = imax(*cw, v->minW - v->pl - v->pr); *ch = imax(*ch, v->minH - v->pt - v->pb);   /* o minimo do Android ja inclui o padding */ break;
    }
    case VK_IMAGE:
      if (v->bmp) { *cw = v->bmp->width; *ch = v->bmp->height;
        if (v->adjust && v->bmp->width > 0 && v->bmp->height > 0) {
          if (ws.mode != MS_UNSPEC && *cw > ws.size - v->pl - v->pr) { *ch = *ch * (ws.size - v->pl - v->pr) / *cw; *cw = ws.size - v->pl - v->pr; }
          if (hs.mode != MS_UNSPEC && *ch > hs.size - v->pt - v->pb) { *cw = *cw * (hs.size - v->pt - v->pb) / *ch; *ch = hs.size - v->pt - v->pb; }
        } }
      break;
    case VK_SEEK: *cw = (int)(160 * ui_density()); *ch = (int)(24 * ui_density()); break;
    default: break;
  }
}

static void measure_linear(View *v, Spec ws, Spec hs) {
  bool vert = v->orient == LinearLayout_VERTICAL; int usedMain = 0, maxCross = 0; float totalW = 0;
  int padMain = vert ? v->pt + v->pb : v->pl + v->pr, padCross = vert ? v->pl + v->pr : v->pt + v->pb;
  Spec mainSpec = vert ? hs : ws, crossSpec = vert ? ws : hs;
  for (int pass = 0; pass < 2; pass++) {
    if (pass == 1) {
      int rem = (mainSpec.mode == MS_UNSPEC) ? 0 : mainSpec.size - padMain - usedMain;
      if (totalW <= 0 || mainSpec.mode == MS_UNSPEC || rem <= 0) { if (totalW <= 0 || mainSpec.mode == MS_UNSPEC) break; }
      for (int i = 0; i < v->nkids; i++) {
        View *c = v->kids[i]; if (gone(c) || c->lp.weight <= 0) continue;
        int mm = vert ? c->lp.mt + c->lp.mb : c->lp.ml + c->lp.mr, cm = vert ? c->lp.ml + c->lp.mr : c->lp.mt + c->lp.mb;
        int base = vert ? c->mh : c->mw; int share = (int)((float)rem * c->lp.weight / totalW); int size = imax(0, base + share);
        (void)mm; Spec cs = child_spec(crossSpec, padCross + cm, vert ? c->lp.width : c->lp.height);
        Spec ms = spec_make(MS_EXACT, size); if (vert) view_measure(c, cs, ms); else view_measure(c, ms, cs);
        usedMain += (size - base); if ((vert ? c->mw : c->mh) + cm > maxCross) maxCross = (vert ? c->mw : c->mh) + cm;
      }
      break;
    }
    for (int i = 0; i < v->nkids; i++) {
      View *c = v->kids[i]; if (gone(c)) continue;
      int mm = vert ? c->lp.mt + c->lp.mb : c->lp.ml + c->lp.mr, cm = vert ? c->lp.ml + c->lp.mr : c->lp.mt + c->lp.mb;
      int mdim = vert ? c->lp.height : c->lp.width; bool wt = c->lp.weight > 0; if (wt) totalW += c->lp.weight;
      Spec rest = mainSpec; if (rest.mode != MS_UNSPEC) rest.size = imax(0, mainSpec.size - padMain - usedMain); else rest.size = 0;
      Spec ms = (wt && mdim == 0) ? spec_make(MS_EXACT, 0) : child_spec(rest, mm, mdim == LP_MATCH_PARENT && wt ? LP_WRAP_CONTENT : mdim);
      Spec cs = child_spec(crossSpec, padCross + cm, vert ? c->lp.width : c->lp.height);
      if (vert) view_measure(c, cs, ms); else view_measure(c, ms, cs);
      usedMain += (vert ? c->mh : c->mw) + mm; int cr = (vert ? c->mw : c->mh) + cm; if (cr > maxCross) maxCross = cr;
    }
  }
  int mainSize = resolve(mainSpec, usedMain + padMain), crossSize = resolve(crossSpec, maxCross + padCross);
  v->mw = vert ? crossSize : mainSize; v->mh = vert ? mainSize : crossSize;
}
static void measure_frame(View *v, Spec ws, Spec hs) {
  int maxW = 0, maxH = 0;
  for (int i = 0; i < v->nkids; i++) {
    View *c = v->kids[i]; if (gone(c)) continue;
    Spec cw = child_spec(ws, v->pl + v->pr + c->lp.ml + c->lp.mr, c->lp.width), ch = child_spec(hs, v->pt + v->pb + c->lp.mt + c->lp.mb, c->lp.height);
    view_measure(c, cw, ch); maxW = imax(maxW, c->mw + c->lp.ml + c->lp.mr); maxH = imax(maxH, c->mh + c->lp.mt + c->lp.mb);
  }
  v->mw = resolve(ws, maxW + v->pl + v->pr); v->mh = resolve(hs, maxH + v->pt + v->pb);
}
static View *find_by_id(View *parent, int id) { if (id < 0) return NULL; for (int i = 0; i < parent->nkids; i++) if (parent->kids[i]->id == id) return parent->kids[i]; return NULL; }
/* posiciona filhos do Relative; W,H = tamanho do pai. 'finalPass': aplica regras dependentes do pai */
static void rel_place(View *v, int W, int H, bool finalPass, int *extR, int *extB) {
  for (int i = 0; i < v->nkids; i++) {
    View *c = v->kids[i]; if (gone(c)) continue; LayoutParams *lp = &c->lp; int x = v->pl + lp->ml, y = v->pt + lp->mt;
    View *a;
    if ((a = find_by_id(v, lp->below))) y = a->bottom + a->lp.mb + lp->mt; if ((a = find_by_id(v, lp->above))) y = a->top - a->lp.mt - lp->mb - c->mh;
    if ((a = find_by_id(v, lp->rightOf))) x = a->right + a->lp.mr + lp->ml; if ((a = find_by_id(v, lp->leftOf))) x = a->left - a->lp.ml - lp->mr - c->mw;
    if (finalPass) {
      if (lp->rules & RelativeLayout_ALIGN_PARENT_RIGHT) x = W - v->pr - lp->mr - c->mw; if (lp->rules & RelativeLayout_ALIGN_PARENT_BOTTOM) y = H - v->pb - lp->mb - c->mh;
      if (lp->rules & RelativeLayout_CENTER_HORIZONTAL) x = (W - c->mw) / 2; if (lp->rules & RelativeLayout_CENTER_VERTICAL) y = (H - c->mh) / 2;
    }
    c->left = x; c->top = y; c->right = x + c->mw; c->bottom = y + c->mh;
    if (extR) *extR = imax(*extR, c->right + lp->mr + v->pr); if (extB) *extB = imax(*extB, c->bottom + lp->mb + v->pb);
  }
}
static void measure_relative(View *v, Spec ws, Spec hs) {
  for (int i = 0; i < v->nkids; i++) {
    View *c = v->kids[i]; if (gone(c)) continue;
    view_measure(c, child_spec(ws, v->pl + v->pr + c->lp.ml + c->lp.mr, c->lp.width), child_spec(hs, v->pt + v->pb + c->lp.mt + c->lp.mb, c->lp.height));
  }
  int eR = v->pl + v->pr, eB = v->pt + v->pb; rel_place(v, 0, 0, false, &eR, &eB);
  v->mw = resolve(ws, eR); v->mh = resolve(hs, eB);
}
static void measure_scroll(View *v, Spec ws, Spec hs) {
  int cw = 0, ch = 0;
  for (int i = 0; i < v->nkids; i++) {
    View *c = v->kids[i]; if (gone(c)) continue;
    Spec sw = v->horizontal ? spec_make(MS_UNSPEC, 0) : child_spec(ws, v->pl + v->pr + c->lp.ml + c->lp.mr, c->lp.width);
    Spec sh = v->horizontal ? child_spec(hs, v->pt + v->pb + c->lp.mt + c->lp.mb, c->lp.height) : spec_make(MS_UNSPEC, 0);
    if (v->horizontal && c->lp.width == LP_MATCH_PARENT) sw = spec_make(MS_UNSPEC, 0);
    view_measure(c, sw, sh); cw = imax(cw, c->mw + c->lp.ml + c->lp.mr); ch = imax(ch, c->mh + c->lp.mt + c->lp.mb);
  }
  v->mw = resolve(ws, cw + v->pl + v->pr); v->mh = resolve(hs, ch + v->pt + v->pb);
}
void view_measure(View *v, Spec ws, Spec hs) {
  if (gone(v)) { v->mw = v->mh = 0; return; }
  switch (v->kind) {
    case VK_LINEAR: measure_linear(v, ws, hs); break;
    case VK_FRAME: measure_frame(v, ws, hs); break;
    case VK_RELATIVE: measure_relative(v, ws, hs); break;
    case VK_SCROLL: measure_scroll(v, ws, hs); break;
    case VK_LIST: list_measure(v, ws, hs); break;
    default: { int cw, ch; view_content_size(v, ws, hs, &cw, &ch); v->mw = resolve(ws, cw + v->pl + v->pr); v->mh = resolve(hs, ch + v->pt + v->pb); }
  }
}

/* ======================= layout ======================= */
static void place_gravity(int g, int availL, int availT, int availW, int availH, int cw, int ch, int *x, int *y) {
  int hg = g & 7, vg = g & 0x70; *x = availL; *y = availT;
  if (hg == Gravity_RIGHT) *x = availL + availW - cw; else if (hg == Gravity_CENTER_HORIZONTAL) *x = availL + (availW - cw) / 2;
  if (vg == Gravity_BOTTOM) *y = availT + availH - ch; else if (vg == Gravity_CENTER_VERTICAL) *y = availT + (availH - ch) / 2;
}
static void layout_children(View *v) {
  int W = v->right - v->left, H = v->bottom - v->top;
  switch (v->kind) {
    case VK_LINEAR: {
      bool vert = v->orient == LinearLayout_VERTICAL; int used = 0;
      for (int i = 0; i < v->nkids; i++) { View *c = v->kids[i]; if (gone(c)) continue; used += (vert ? c->mh + c->lp.mt + c->lp.mb : c->mw + c->lp.ml + c->lp.mr); }
      int innerW = W - v->pl - v->pr, innerH = H - v->pt - v->pb, pos;
      int g = v->lgravity; int mainG = vert ? (g & 0x70) : (g & 7);
      int free_ = (vert ? innerH : innerW) - used; pos = vert ? v->pt : v->pl;
      if (vert) { if (mainG == Gravity_BOTTOM) pos += free_; else if (mainG == Gravity_CENTER_VERTICAL) pos += free_ / 2; }
      else { if (mainG == Gravity_RIGHT) pos += free_; else if (mainG == Gravity_CENTER_HORIZONTAL) pos += free_ / 2; }
      for (int i = 0; i < v->nkids; i++) {
        View *c = v->kids[i]; if (gone(c)) continue; int cg = c->lp.gravity >= 0 ? c->lp.gravity : g, x, y;
        if (vert) { pos += c->lp.mt; place_gravity(cg, v->pl + c->lp.ml, pos, innerW - c->lp.ml - c->lp.mr, c->mh, c->mw, c->mh, &x, &y); y = pos; pos += c->mh + c->lp.mb; }
        else { pos += c->lp.ml; place_gravity(cg, pos, v->pt + c->lp.mt, c->mw, innerH - c->lp.mt - c->lp.mb, c->mw, c->mh, &x, &y); x = pos; pos += c->mw + c->lp.mr; }
        c->left = x; c->top = y; c->right = x + c->mw; c->bottom = y + c->mh;
      }
      break;
    }
    case VK_FRAME:
      for (int i = 0; i < v->nkids; i++) {
        View *c = v->kids[i]; if (gone(c)) continue; int x, y, g = c->lp.gravity >= 0 ? c->lp.gravity : (Gravity_TOP | Gravity_LEFT);
        place_gravity(g, v->pl + c->lp.ml, v->pt + c->lp.mt, W - v->pl - v->pr - c->lp.ml - c->lp.mr, H - v->pt - v->pb - c->lp.mt - c->lp.mb, c->mw, c->mh, &x, &y);
        c->left = x; c->top = y; c->right = x + c->mw; c->bottom = y + c->mh;
      }
      break;
    case VK_RELATIVE: rel_place(v, W, H, true, NULL, NULL); break;
    case VK_SCROLL:
      for (int i = 0; i < v->nkids; i++) { View *c = v->kids[i]; if (gone(c)) continue; c->left = v->pl + c->lp.ml; c->top = v->pt + c->lp.mt; c->right = c->left + c->mw; c->bottom = c->top + c->mh; }
      { int cw = 0, ch = 0; for (int i = 0; i < v->nkids; i++) { cw = imax(cw, v->kids[i]->right + v->pr); ch = imax(ch, v->kids[i]->bottom + v->pb); }
        v->scrollX = imax(0, imin(v->scrollX, cw - W)); v->scrollY = imax(0, imin(v->scrollY, ch - H)); }
      break;
    case VK_LIST: list_layout(v); break;
    default: break;
  }
  for (int i = 0; i < v->nkids; i++) if (!gone(v->kids[i])) { View *c = v->kids[i]; if (v->kind != VK_LIST) view_layout(c, c->left, c->top, c->right, c->bottom); }
}
void view_layout(View *v, int l, int t, int r, int b) { v->left = l; v->top = t; v->right = r; v->bottom = b; layout_children(v); }

/* ---------- VideoView ----------
 * PSP: toca o PMF equivalente ("Story/x.mp4" -> "Story/x.pmf", ver video_core.c vc_resolve) pelo player de sceMpeg, desenhado
 *      como overlay do GU por cima de tudo (tela cheia).
 * Demais plataformas: mp4 pelo FFmpeg (video_ffmpeg.c, -DTCB_FFMPEG), blit no framebuffer do rasterizador.
 * Sem decodificador/arquivo: avisa onError (ou onCompletion, se nao houver tratador) no proximo quadro, para o fluxo seguir.
 * O laco do jogo chama VideoView_tick() uma vez por quadro (tcb_video.c). */
#include "video_player.h"
typedef struct { View *v; char *path; VideoPlayer *vp; MediaPlayer_Listener done, prepared; void *dUser, *pUser; MediaPlayer_ErrorListener err; void *eUser; bool playing, failed; } VvState;
static VvState g_vv[16];
static VvState *vv_of(View *v, bool create) {
  for (int i = 0; i < 16; i++) if (g_vv[i].v == v) return &g_vv[i];
  if (create) for (int i = 0; i < 16; i++) if (!g_vv[i].v) { memset(&g_vv[i], 0, sizeof g_vv[i]); g_vv[i].v = v; return &g_vv[i]; }
  return NULL;
}
static void vv_close(VvState *s) { if (s->vp) { VideoPlayer_close(s->vp); s->vp = NULL; } s->playing = false; s->failed = false; }
View *VideoView_new(void) { View *v = ImageView_new(); if (v) vv_of(v, true); return v; }
void VideoView_setVideoPath(View *v, const char *path) {
  VvState *s = vv_of(v, true); if (!s) return;
  vv_close(s); free(s->path); s->path = path ? strdup(path) : NULL;
  if (s->prepared) s->prepared(NULL, s->pUser);
}
void VideoView_start(View *v) {
  VvState *s = vv_of(v, true); if (!s || s->playing) return;
  vv_close(s);
  s->vp = s->path ? VideoPlayer_openGame(s->path) : NULL;
  s->failed = (s->vp == NULL); s->playing = true;
}
void VideoView_pause(View *v) { VvState *s = vv_of(v, false); if (s) vv_close(s); }
void VideoView_stopPlayback(View *v) { VideoView_pause(v); }
void VideoView_seekTo(View *v, int ms) { (void)v; (void)ms; }
bool VideoView_isPlaying(const View *v) { VvState *s = vv_of((View *)v, false); return s && s->playing; }
void VideoView_setOnCompletionListener(View *v, MediaPlayer_Listener l, void *user) { VvState *s = vv_of(v, true); if (s) { s->done = l; s->dUser = user; } }
void VideoView_setOnErrorListener(View *v, MediaPlayer_ErrorListener l, void *user) { VvState *s = vv_of(v, true); if (s) { s->err = l; s->eUser = user; } }
void VideoView_setOnPreparedListener(View *v, MediaPlayer_Listener l, void *user) { VvState *s = vv_of(v, true); if (s) { s->prepared = l; s->pUser = user; } }

/* Uma vez por quadro: avanca os videos, trata fim/erro (os listeners podem iniciar outro video). */
void VideoView_tick(uint32_t nowMs) {
  for (int i = 0; i < 16; i++) {
    VvState *s = &g_vv[i]; if (!s->v || !s->playing) continue;
    if (s->failed) {
      vv_close(s);
      bool handled = s->err ? s->err(NULL, 1 /* MEDIA_ERROR_UNKNOWN */, 0, s->eUser) : false;
      if (!handled && s->done) s->done(NULL, s->dUser);
      continue;
    }
    VideoPlayer_update(s->vp, nowMs);
    if (VideoPlayer_done(s->vp)) { vv_close(s); if (s->done) s->done(NULL, s->dUser); }
  }
}
int VideoView_players(const VideoPlayer **out, int max) {
  int n = 0; for (int i = 0; i < 16 && n < max; i++) if (g_vv[i].v && g_vv[i].playing && g_vv[i].vp) out[n++] = g_vv[i].vp;
  return n;
}
