#include "ui_internal.h"
static int imax(int a, int b) { return a > b ? a : b; }

/* ======================= hit test / foco ======================= */
View *view_hit(View *v, float x, float y) {
  if (v->vis != View_VISIBLE) return NULL;
  float lx = x - (float)v->left - v->tx, ly = y - (float)v->top - v->ty, w = (float)(v->right - v->left), h = (float)(v->bottom - v->top);
  if (v->sx != 1.f || v->sy != 1.f || v->roy != 0.f) { float ry = cosf(v->roy * 0.017453292f); if (fabsf(ry) < 0.02f) return NULL; float px = v->pivSet ? v->pivx : w / 2, py = v->pivSet ? v->pivy : h / 2; lx = px + (lx - px) / (v->sx * ry); ly = py + (ly - py) / v->sy; }
  if (lx < 0 || ly < 0 || lx >= w || ly >= h) return NULL;
  float cx = lx, cy = ly; if (v->kind == VK_SCROLL || v->kind == VK_LIST) { cx += (float)v->scrollX; cy += (float)v->scrollY; }
  for (int i = v->nkids - 1; i >= 0; i--) { View *r = view_hit(v->kids[i], cx, cy); if (r) return r; }
  if (v->kind == VK_LIST) for (int i = v->list->nrows - 1; i >= 0; i--) { View *r = view_hit(v->list->rows[i], cx, cy);
    for (View *c = r; c; c = c == v->list->rows[i] ? NULL : c->parent) if (c->clickable || c->onTouch) return c; }   /* linha so com textos: o toque e da lista (onItemClick) */
  return v;
}
bool view_focusable(const View *v) { return v->vis == View_VISIBLE && v->enabled && (v->focusable || v->clickable || v->kind == VK_LIST || v->kind == VK_EDIT || v->kind == VK_SEEK); }
static bool interactive(const View *v) { return v->clickable || v->onTouch || v->kind == VK_SEEK || v->kind == VK_EDIT || v->kind == VK_LIST; }

typedef struct Dialog Dialog;
struct Dialog {
  UiRoot *root; View *content; bool showing, cancelable, outside, autoFree, pendingShow; void (*onDismiss)(Dialog *, void *); void *dismissUser; int x, y; OnDialogKeyCb onKey; void *keyUser;
  struct { DialogClickCb cb; void *user; int which; Dialog *d; } btn[4]; ArrayAdapter *items; View *msgView;
  Window win; bool dim;      /* win.flags: 8 NOT_FOCUSABLE (teclas passam ao jogo), 16 NOT_TOUCH_MODAL (toque fora da UI passa), 1024 FULLSCREEN; dim: escurece o fundo (AlertDialog/Progress) */
};
struct UiRoot {
  int w, h; Bitmap *bmp; Canvas *cv; View *content; Dialog *dlg[8]; int ndlg; View *focus; bool showFocus, forced, wasToast; int drawnGen; float cx, cy; bool cursor;
  struct { View *target, *scroller; float dx, dy, lx, ly; bool dragging, consumed, active; } t;
};
static bool in_tree(const View *root, const View *v) { for (; v; v = v->parent) if (v == root) return true; return false; }
static View *scope_root(UiRoot *r) { return r->ndlg ? r->dlg[r->ndlg - 1]->content : r->content; }
static void collect(View *v, View **out, int *n, int max) {
  if (!v || v->vis != View_VISIBLE || *n >= max) return;
  if (view_focusable(v) && v->kind != VK_PLAIN) out[(*n)++] = v;
  for (int i = 0; i < v->nkids; i++) collect(v->kids[i], out, n, max);
}
static View *find_scroller(View *v) {
  if (!v || v->vis != View_VISIBLE) return NULL;
  if ((v->kind == VK_SCROLL && !v->horizontal) || v->kind == VK_LIST) return v;
  for (int i = 0; i < v->nkids; i++) { View *s = find_scroller(v->kids[i]); if (s) return s; }
  return NULL;
}
/* Roda do mouse / gatilho: rola a primeira lista vertical do dialogo (ou tela) do topo. dy > 0 = para baixo. */
bool UiRoot_scrollWheel(UiRoot *r, int dy) {
  if (!r) return false; View *s = find_scroller(scope_root(r)); if (!s) return false;
  scroll_by(s, 0, dy); return true;
}
static void set_focus(UiRoot *r, View *v) {
  if (r->focus == v) return; if (r->focus) r->focus->focused = false; r->focus = v; if (v) { v->focused = true; for (View *p = v->parent; p; p = p->parent) if (p->kind == VK_SCROLL || p->kind == VK_LIST) scroll_ensure_visible(p, v); } ui_dirty();
}
static bool move_focus(UiRoot *r, int dir) {                      /* dir: 0 cima 1 baixo 2 esq 3 dir */
  View *scope = scope_root(r); if (!scope) return false; View *cand[128]; int n = 0; collect(scope, cand, &n, 128); if (!n) return false;
  View *cur = (r->focus && in_tree(scope, r->focus)) ? r->focus : NULL; if (!cur) { set_focus(r, cand[0]); return true; }
  float cx, cy; view_abs_pos(cur, &cx, &cy); cx += (float)(cur->right - cur->left) / 2; cy += (float)(cur->bottom - cur->top) / 2;
  View *best = NULL; float bs = 1e30f;
  for (int i = 0; i < n; i++) {
    View *c = cand[i]; if (c == cur) continue; float x, y; view_abs_pos(c, &x, &y); x += (float)(c->right - c->left) / 2; y += (float)(c->bottom - c->top) / 2;
    float dx = x - cx, dy = y - cy, prim = dir == 0 ? -dy : dir == 1 ? dy : dir == 2 ? -dx : dx, perp = (dir < 2) ? fabsf(dx) : fabsf(dy);
    if (prim <= 0.5f) continue; float sc = prim + 2.f * perp; if (sc < bs) { bs = sc; best = c; }
  }
  if (!best) return false; set_focus(r, best); return true;
}

/* ======================= UiRoot ======================= */
/* O codigo traduzido passa Context/Activity no lugar da raiz (Dialog_new(ctx)): so raizes criadas aqui valem; qualquer outro valor usa a raiz padrao. */
static UiRoot *g_roots[4];
/* Trocar o conteudo de um dialogo aberto (menu de modos -> Events) libera o botao que tinha o foco/toque: sem isto a tecla seguinte
 * percorria memoria liberada (in_tree) e o jogo travava ou caia. */
void ui_root_forget(const View *v) {
  for (int i = 0; i < 4; i++) { UiRoot *r = g_roots[i]; if (!r) continue;
    if (r->focus == v) r->focus = NULL;
    if (r->t.target == v || r->t.scroller == v) memset(&r->t, 0, sizeof r->t); }
}
static UiRoot *root_or_default(UiRoot *r) { for (int i = 0; i < 4; i++) if (r && g_roots[i] == r) return r; return UiOverlay_root(); }
UiRoot *UiRoot_new(int w, int h) {
  UiRoot *r = calloc(1, sizeof *r); if (!r) return NULL; for (int i = 0; i < 4; i++) if (!g_roots[i]) { g_roots[i] = r; break; } r->w = w; r->h = h; r->bmp = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888); r->cv = Canvas_new(r->bmp);
  if (!r->bmp || !r->cv) { UiRoot_free(r); return NULL; } r->forced = true; return r;
}
void UiRoot_free(UiRoot *r) { if (!r) return; for (int i = 0; i < 4; i++) if (g_roots[i] == r) g_roots[i] = NULL; View_free(r->content); Canvas_free(r->cv); Bitmap_destroy(r->bmp); free(r); }
void UiRoot_setContentView(UiRoot *r, View *c) { if (r->content && r->content != c) View_free(r->content); r->content = c; r->focus = NULL; if (c) { c->parent = NULL; if (c->lp.width == 0 && c->lp.height == 0) c->lp = LayoutParams_make(LP_MATCH_PARENT, LP_MATCH_PARENT); } ui_relayout(); }
View *UiRoot_getContentView(UiRoot *r) { return r->content; }
void UiRoot_setCursor(UiRoot *r, float x, float y, bool vis) { if (r->cx != x || r->cy != y || r->cursor != vis) { r->cx = x; r->cy = y; r->cursor = vis; ui_dirty(); } }
void UiRoot_forceRedraw(UiRoot *r) { r->forced = true; }
const Bitmap *UiRoot_getBitmap(const UiRoot *r) { return r->bmp; }

static void layout_all(UiRoot *r) {
  if (r->content) { view_measure(r->content, spec_make(MS_EXACT, r->w), spec_make(MS_EXACT, r->h)); view_layout(r->content, 0, 0, r->w, r->h); }
  int m = (int)(16 * ui_density());
  for (int i = 0; i < r->ndlg; i++) {
    Dialog *d = r->dlg[i]; View *c = d->content; if (!c) continue;
    if (d->win.flags & 1024) {                                  /* FLAG_FULLSCREEN (Overlay/Story): ocupa a tela toda */
      view_measure(c, spec_make(MS_EXACT, r->w), spec_make(MS_EXACT, r->h)); d->x = d->y = 0; view_layout(c, 0, 0, r->w, r->h); continue;
    }
    view_measure(c, spec_make(MS_ATMOST, r->w - 2 * m), spec_make(MS_ATMOST, r->h - 2 * m));
    d->x = (r->w - c->mw) / 2; d->y = (r->h - c->mh) / 2; view_layout(c, d->x, d->y, d->x + c->mw, d->y + c->mh);
  }
}
/* Toque que a UI deixa passar para o jogo: o dialogo do topo e NOT_TOUCH_MODAL (16) e o ponto nao cai em nada clicavel. */
bool UiRoot_touchPasses(const UiRoot *r, float x, float y) {
  if (!r || r->ndlg == 0) return false;
  Dialog *d = r->dlg[r->ndlg - 1]; if (!(d->win.flags & 16) || !d->content) return false;
  if (x < d->content->left || y < d->content->top || x >= d->content->right || y >= d->content->bottom) return true;
  View *hit = view_hit(d->content, x, y); while (hit && !interactive(hit)) hit = hit->parent;
  return hit == NULL;
}
bool UiRoot_keysPass(const UiRoot *r) { return r && r->ndlg > 0 && (r->dlg[r->ndlg - 1]->win.flags & 8); }
void UiRoot_resize(UiRoot *r, int w, int h) {
  if (!r || (r->w == w && r->h == h) || w <= 0 || h <= 0) return;
  Bitmap *nb = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888); Canvas *nc = nb ? Canvas_new(nb) : NULL;
  if (!nb || !nc) { if (nc) Canvas_free(nc); if (nb) Bitmap_destroy(nb); return; }
  Canvas_free(r->cv); Bitmap_destroy(r->bmp); r->bmp = nb; r->cv = nc; r->w = w; r->h = h; r->forced = true; ui_relayout();
}
int UiRoot_dialogCount(const UiRoot *r) { return r ? r->ndlg : 0; }
bool UiRoot_isActive(const UiRoot *r) { return r && (r->ndlg > 0 || r->content != NULL || Toast_current() != NULL); }
bool UiRoot_update(UiRoot *r) {
  bool toast = Toast_current() != NULL;
  if (!r->forced && r->drawnGen == g_ui_gen && !g_ui_layout_dirty && toast == r->wasToast) return false;
  if (g_ui_layout_dirty || r->forced) { layout_all(r); g_ui_layout_dirty = false; }
  Bitmap_eraseColor(r->bmp, 0);
  if (r->content) view_draw(r->content, r->cv, 1.f, r->showFocus);
  for (int i = 0; i < r->ndlg; i++) {
    if (r->dlg[i]->dim) { Paint p; Paint_init(&p, 0); Paint_setColor(&p, 0x99000000u); Canvas_drawRect(r->cv, 0, 0, (float)r->w, (float)r->h, &p); }
    view_draw(r->dlg[i]->content, r->cv, 1.f, r->showFocus);
  }
  if (toast) {
    Paint t; Paint_init(&t, Paint_ANTI_ALIAS_FLAG); Paint_setTextSize(&t, ui_sp(14)); const char *s = Toast_current(); float w = Paint_measureText(&t, s) + 24, h = text_line_height(&t) + 12;
    float x = ((float)r->w - w) / 2, y = (float)r->h - h - 24; Paint b; Paint_init(&b, 0); Paint_setColor(&b, 0xCC222222u); RectF rr = { x, y, x + w, y + h }; Canvas_drawRoundRect(r->cv, &rr, h / 2, h / 2, &b);
    Paint_setColor(&t, Color_WHITE); Paint_FontMetrics fm; Paint_getFontMetrics(&t, &fm); Canvas_drawText(r->cv, s, x + 12, y + 6 - fm.ascent, &t);
  }
  if (r->cursor) {
    Path *pa = Path_new(); Path_moveTo(pa, r->cx, r->cy); Path_lineTo(pa, r->cx + 10, r->cy + 14); Path_lineTo(pa, r->cx + 4, r->cy + 14); Path_lineTo(pa, r->cx, r->cy + 20); Path_close(pa);
    Paint cp; Paint_init(&cp, 0); Paint_setColor(&cp, Color_WHITE); Canvas_drawPath(r->cv, pa, &cp); Paint_setStyle(&cp, Paint_Style_STROKE); Paint_setColor(&cp, Color_BLACK); Paint_setStrokeWidth(&cp, 1); Canvas_drawPath(r->cv, pa, &cp); Path_free(pa);
  }
  r->drawnGen = g_ui_gen; r->forced = false; r->wasToast = toast; return true;
}

/* ======================= toque ======================= */
static void local_event(const View *v, const MotionEvent *e, MotionEvent *o) { float ax, ay; view_abs_pos(v, &ax, &ay); *o = *e; o->x[0] = e->x[0] - ax; o->y[0] = e->y[0] - ay; }
static void seek_from_touch(View *s, float x, float y) {
  float ax, ay; view_abs_pos(s, &ax, &ay); (void)y; int p = seek_value_from_x(s, x - ax); if (p != s->sprog) { s->sprog = p; ui_dirty(); if (s->onSeek) s->onSeek(s, p, true, s->seekUser); }
}
void Dialog_dismiss(Dialog *d);
bool UiRoot_dispatchTouch(UiRoot *r, const MotionEvent *e) {
  float x = e->x[0], y = e->y[0]; int act = e->action; float slop = 8.f * fmaxf(1.f, ui_density());
  if (act == MotionEvent_ACTION_DOWN) {
    r->showFocus = false; View *scope = scope_root(r); if (!scope) return false;
    if (r->ndlg) { Dialog *d = r->dlg[r->ndlg - 1]; View *c = d->content; if (x < c->left || y < c->top || x >= c->right || y >= c->bottom) { if (d->cancelable && d->outside) Dialog_dismiss(d); return true; } }
    View *hit = view_hit(scope, x, y); if (!hit) return false;
    View *target = hit; while (target && !interactive(target)) target = target->parent;
    View *scr = NULL; for (View *p = hit; p; p = p->parent) if (p->kind == VK_SCROLL || p->kind == VK_LIST) { scr = p; break; }
    if (target && target->kind == VK_LIST && scr == target) {}                            /* lista e alvo e rolavel */
    memset(&r->t, 0, sizeof r->t); r->t.target = target; r->t.scroller = scr; r->t.dx = r->t.lx = x; r->t.dy = r->t.ly = y; r->t.active = true;
    if (target && target->onTouch) { MotionEvent le; local_event(target, e, &le); if (target->onTouch(target, &le, target->touchUser)) { r->t.consumed = true; return true; } }
    if (target && target->enabled) { if (target->kind != VK_LIST) { target->pressed = true; ui_dirty(); } if (view_focusable(target) && target->kind != VK_PLAIN) set_focus(r, target); if (target->kind == VK_SEEK) seek_from_touch(target, x, y); }
    return true;
  }
  if (!r->t.active) return false;
  View *t = r->t.target;
  if (act == MotionEvent_ACTION_MOVE) {
    if (r->t.consumed) { MotionEvent le; local_event(t, e, &le); t->onTouch(t, &le, t->touchUser); return true; }
    if (!r->t.dragging && r->t.scroller && t != r->t.scroller + 0 * 0 && (fabsf(x - r->t.dx) > slop || fabsf(y - r->t.dy) > slop)) {
      if (!(t && t->kind == VK_SEEK)) { r->t.dragging = true; if (t) { t->pressed = false; ui_dirty(); } }
    } else if (!r->t.dragging && r->t.scroller == t && t && (fabsf(x - r->t.dx) > slop || fabsf(y - r->t.dy) > slop)) { r->t.dragging = true; }
    if (r->t.dragging && r->t.scroller) { View *s = r->t.scroller; bool horiz = s->kind == VK_SCROLL && s->horizontal; scroll_by(s, horiz ? (int)(r->t.lx - x) : 0, horiz ? 0 : (int)(r->t.ly - y)); }
    else if (t && t->kind == VK_SEEK) seek_from_touch(t, x, y);
    r->t.lx = x; r->t.ly = y; return true;
  }
  if (act == MotionEvent_ACTION_UP || act == MotionEvent_ACTION_CANCEL) {
    bool consumed = r->t.consumed, dragging = r->t.dragging; r->t.active = false;
    if (consumed) { MotionEvent le; local_event(t, e, &le); t->onTouch(t, &le, t->touchUser); return true; }
    if (t && t->pressed) t->pressed = false; ui_dirty();
    if (t && act == MotionEvent_ACTION_UP && !dragging && t->enabled && t->kind != VK_SEEK) {
      if (t->kind == VK_LIST) { float ax, ay; view_abs_pos(t, &ax, &ay); list_click_at(t, x - ax, y - ay); } else View_performClick(t);
    }
    return true;
  }
  return false;
}

/* ======================= teclas ======================= */
bool UiRoot_dispatchKey(UiRoot *r, const KeyEvent *e) {
  int k = e->keyCode; View *scope = scope_root(r); if (!scope) return false;
  View *f = (r->focus && in_tree(scope, r->focus)) ? r->focus : NULL;
  if (f && f->onKey && f->onKey(f, k, e, f->keyUser)) return true;
  bool act = k == KeyEvent_KEYCODE_BUTTON_A || k == KeyEvent_KEYCODE_DPAD_CENTER || k == KeyEvent_KEYCODE_ENTER;
  if (e->action == KeyEvent_ACTION_DOWN) {
    if (k >= KeyEvent_KEYCODE_DPAD_UP && k <= KeyEvent_KEYCODE_DPAD_RIGHT) {
      r->showFocus = true; int dir = k == KeyEvent_KEYCODE_DPAD_UP ? 0 : k == KeyEvent_KEYCODE_DPAD_DOWN ? 1 : k == KeyEvent_KEYCODE_DPAD_LEFT ? 2 : 3;
      if (f && f->kind == VK_LIST && dir < 2) {
        int n = f->list->hasAd ? f->list->ad.getCount(f->list->ad.user) : 0, s = f->list->selected, ns = s < 0 ? 0 : s + (dir == 0 ? -1 : 1);
        if (ns >= 0 && ns < n) { ListView_setSelection(f, ns); return true; }
        return move_focus(r, dir) || true;
      }
      if (f && f->kind == VK_SEEK && dir >= 2) { int step = imax(1, f->smax / 20); int p = f->sprog + (dir == 3 ? step : -step); p = p < 0 ? 0 : p > f->smax ? f->smax : p; if (p != f->sprog) { f->sprog = p; ui_dirty(); if (f->onSeek) f->onSeek(f, p, true, f->seekUser); } return true; }
      move_focus(r, dir); ui_dirty(); return true;
    }
    if (act) { r->showFocus = true; if (!f) { move_focus(r, 1); return true; } if (f->kind != VK_LIST && f->enabled) { f->pressed = true; ui_dirty(); } return true; }
    if (k == KeyEvent_KEYCODE_BUTTON_B || k == KeyEvent_KEYCODE_BACK || k == KeyEvent_KEYCODE_ESCAPE) { if (r->ndlg) { Dialog *d = r->dlg[r->ndlg - 1]; if (d->onKey) { KeyEvent kd = { KeyEvent_ACTION_DOWN, KeyEvent_KEYCODE_BACK, 0 }, ku = { KeyEvent_ACTION_UP, KeyEvent_KEYCODE_BACK, 0 }; bool c1 = d->onKey(d, KeyEvent_KEYCODE_BACK, &kd, d->keyUser), c2 = d->onKey(d, KeyEvent_KEYCODE_BACK, &ku, d->keyUser); if (c1 || c2) return true; } if (d->cancelable) Dialog_dismiss(d); return true; } return false; }
    return false;
  }
  if (e->action == KeyEvent_ACTION_UP && act && f && f->enabled) {
    if (f->kind == VK_LIST) list_click_row(f, f->list->selected);
    else if (f->pressed) { f->pressed = false; ui_dirty(); if (f->kind != VK_SEEK) View_performClick(f); }
    return true;
  }
  return false;
}

/* ======================= Dialog / AlertDialog ======================= */
Dialog *Dialog_new(UiRoot *r) { Dialog *d = calloc(1, sizeof *d); if (d) { d->root = root_or_default(r); d->cancelable = true; d->outside = true; } return d; }
Window *Dialog_getWindow(Dialog *d) { return d ? &d->win : NULL; }
void Dialog_show(Dialog *d);
void Dialog_setContentView(Dialog *d, View *c) { if (d->content && d->content != c) View_free(d->content); d->content = c; if (c) c->parent = NULL; ui_relayout(); if (c && d->pendingShow) { d->pendingShow = false; Dialog_show(d); } }   /* Java: show() e depois setContentView() */
void Dialog_setOnKeyListener(Dialog *d, OnDialogKeyCb cb, void *user) { if (d) { d->onKey = cb; d->keyUser = user; } }
void Dialog_setCancelable(Dialog *d, bool c) { d->cancelable = c; } void Dialog_setCanceledOnTouchOutside(Dialog *d, bool c) { d->outside = c; }
void Dialog_setOnDismissListener(Dialog *d, void (*cb)(Dialog *, void *), void *u) { d->onDismiss = cb; d->dismissUser = u; }
bool Dialog_isShowing(const Dialog *d) { return d->showing; }
void Dialog_show(Dialog *d) {
  UiRoot *r = d->root; if (!d->content) { d->pendingShow = true; return; }
  if (d->showing || r->ndlg >= 8) return;
  r->dlg[r->ndlg++] = d; d->showing = true; ui_relayout(); layout_all(r); g_ui_layout_dirty = false; View *c[16]; int n = 0; collect(d->content, c, &n, 16); r->showFocus = false; set_focus(r, n ? c[0] : NULL);
}
static void free_deferred(void *p) { Dialog_free(p); }
void Dialog_dismiss(Dialog *d) {
  UiRoot *r = d->root; if (!d->showing) return; int i = 0; while (i < r->ndlg && r->dlg[i] != d) i++;
  if (i < r->ndlg) { memmove(&r->dlg[i], &r->dlg[i + 1], (size_t)(r->ndlg - i - 1) * sizeof *r->dlg); r->ndlg--; }
  d->showing = false; if (r->focus && in_tree(d->content, r->focus)) r->focus = NULL; ui_relayout();
  if (r->ndlg == 0 && !r->focus) { /* foco volta ao conteudo ao primeiro D-pad */ }
  if (d->onDismiss) d->onDismiss(d, d->dismissUser);
  if (d->autoFree) { Handler *h = Handler_new(Looper_getMainLooper()); Handler_post(h, free_deferred, d); }
}
void UiRoot_dismissAll(UiRoot *r) { while (r && r->ndlg) Dialog_dismiss(r->dlg[r->ndlg - 1]); }
void Dialog_free(Dialog *d) { if (!d) return; if (d->showing) { d->autoFree = false; Dialog_dismiss(d); } View_free(d->content); ArrayAdapter_free(d->items); free(d); }

struct AlertDialogBuilder {
  UiRoot *root; char *title, *msg; struct { char *text; DialogClickCb cb; void *user; } b[3]; const char **items; int nitems; DialogClickCb itemCb; void *itemUser; View *view; bool cancelable;
};
AlertDialogBuilder *AlertDialogBuilder_new(UiRoot *r) { AlertDialogBuilder *b = calloc(1, sizeof *b); if (b) { b->root = root_or_default(r); b->cancelable = true; } return b; }
void AlertDialogBuilder_setTitle(AlertDialogBuilder *b, const char *s) { free(b->title); b->title = strdup(s); }
void AlertDialogBuilder_setMessage(AlertDialogBuilder *b, const char *s) { free(b->msg); b->msg = strdup(s); }
static void set_btn(AlertDialogBuilder *b, int i, const char *s, DialogClickCb cb, void *u) { free(b->b[i].text); b->b[i].text = strdup(s); b->b[i].cb = cb; b->b[i].user = u; }
void AlertDialogBuilder_setPositiveButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *u) { set_btn(b, 0, s, cb, u); }
void AlertDialogBuilder_setNegativeButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *u) { set_btn(b, 1, s, cb, u); }
void AlertDialogBuilder_setNeutralButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *u) { set_btn(b, 2, s, cb, u); }
void AlertDialogBuilder_setItems(AlertDialogBuilder *b, const char *const *items, int n, DialogClickCb cb, void *u) { b->items = (const char **)items; b->nitems = n; b->itemCb = cb; b->itemUser = u; }
void AlertDialogBuilder_setView(AlertDialogBuilder *b, View *v) { b->view = v; }
void AlertDialogBuilder_setCancelable(AlertDialogBuilder *b, bool c) { b->cancelable = c; }
static void btn_click(View *v, void *u) { Dialog *d = u; int w = (int)(intptr_t)View_getTag(v); int idx = w == -1 ? 0 : w == -2 ? 1 : 2; if (d->btn[idx].cb) d->btn[idx].cb(d, w, d->btn[idx].user); Dialog_dismiss(d); }
static void item_click(View *l, View *row, int pos, void *u) { (void)l; (void)row; Dialog *d = u; if (d->btn[3].cb) d->btn[3].cb(d, pos, d->btn[3].user); Dialog_dismiss(d); }
static Drawable *panel_bg(void) { Drawable *g = GradientDrawable_new(); GradientDrawable_setColor(g, 0xFF303030u); GradientDrawable_setCornerRadius(g, 8 * ui_density()); GradientDrawable_setStroke(g, 1, 0xFF555555u); return g; }
Dialog *AlertDialogBuilder_create(AlertDialogBuilder *b) {
  Dialog *d = Dialog_new(b->root); float dn = ui_density(); int pad = (int)(16 * dn);
  View *col = LinearLayout_new(LinearLayout_VERTICAL); View_setPadding(col, pad, pad, pad, pad / 2 + 4); View_setBackground(col, panel_bg()); col->lp = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT);
  LayoutParams lp = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&lp, 0, 0, 0, (int)(8 * dn));
  if (b->title) { View *t = TextView_new(b->title); TextView_setTextSize(t, 18); TextView_setTextColor(t, Color_WHITE); ViewGroup_addView(col, t, &lp); }
  if (b->msg) { View *m = TextView_new(b->msg); TextView_setTextSize(m, 14); TextView_setTextColor(m, 0xFFDDDDDDu); ViewGroup_addView(col, m, &lp); }
  if (b->view) ViewGroup_addView(col, b->view, &lp);
  if (b->nitems > 0) {
    d->items = ArrayAdapter_new(); for (int i = 0; i < b->nitems; i++) ArrayAdapter_add(d->items, b->items[i]);
    View *l = ListView_new(); ListView_setAdapter(l, &(ListAdapter){ 0 }); ListAdapter la = ArrayAdapter_asListAdapter(d->items); ListView_setAdapter(l, &la); ListView_setDivider(l, 0xFF555555u, 1);
    d->btn[3].cb = b->itemCb; d->btn[3].user = b->itemUser; ListView_setOnItemClickListener(l, item_click, d);
    LayoutParams ll = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT); ViewGroup_addView(col, l, &ll);
  }
  if (b->b[0].text || b->b[1].text || b->b[2].text) {
    View *row = LinearLayout_new(LinearLayout_HORIZONTAL); LinearLayout_setGravity(row, Gravity_RIGHT | Gravity_TOP); LayoutParams rl = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT);
    static const int order[3] = { 2, 1, 0 }; static const int which[3] = { -1, -2, -3 };
    for (int k = 0; k < 3; k++) {
      int i = order[k]; if (!b->b[i].text) continue; View *bt = Button_new(b->b[i].text); View_setTag(bt, (void *)(intptr_t)which[i]);
      d->btn[i].cb = b->b[i].cb; d->btn[i].user = b->b[i].user; d->btn[i].which = which[i]; d->btn[i].d = d;
      View_setOnClickListener(bt, btn_click, d); LayoutParams bl = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&bl, (int)(6 * dn), 0, 0, 0); ViewGroup_addView(row, bt, &bl);
    }
    ViewGroup_addView(col, row, &rl);
  }
  Dialog_setContentView(d, col); d->cancelable = b->cancelable; d->autoFree = true; d->dim = true;
  free(b->title); free(b->msg); for (int i = 0; i < 3; i++) free(b->b[i].text); free(b); return d;
}
Dialog *AlertDialogBuilder_show(AlertDialogBuilder *b) { Dialog *d = AlertDialogBuilder_create(b); Dialog_show(d); return d; }
Dialog *ProgressDialog_show(UiRoot *r, const char *title, const char *message) {
  Dialog *d = Dialog_new(r); float dn = ui_density(); int pad = (int)(16 * dn); View *col = LinearLayout_new(LinearLayout_VERTICAL); View_setPadding(col, pad, pad, pad, pad); View_setBackground(col, panel_bg());
  if (title && *title) { View *t = TextView_new(title); TextView_setTextSize(t, 18); TextView_setTextColor(t, Color_WHITE); LayoutParams l = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&l, 0, 0, 0, (int)(8 * dn)); ViewGroup_addView(col, t, &l); }
  View *m = TextView_new(message ? message : ""); TextView_setTextSize(m, 14); TextView_setTextColor(m, 0xFFDDDDDDu); ViewGroup_addView(col, m, NULL); d->msgView = m;
  Dialog_setContentView(d, col); d->cancelable = false; d->autoFree = true; d->dim = true; Dialog_show(d); return d;
}
/* Codigo traduzido faz `new ProgressDialog(ctx); setMessage(..); show()`: sem conteudo o Dialog nunca aparecia. Monta o painel na primeira mensagem. */
void ProgressDialog_setMessage(Dialog *d, const char *msg) {
  if (!d) return;
  if (!d->msgView && !d->content) {
    float dn = ui_density(); int pad = (int)(16 * dn); View *col = LinearLayout_new(LinearLayout_VERTICAL); View_setPadding(col, pad, pad, pad, pad); View_setBackground(col, panel_bg());
    col->lp = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT);
    View *m = TextView_new(msg ? msg : ""); TextView_setTextSize(m, 14); TextView_setTextColor(m, 0xFFDDDDDDu); ViewGroup_addView(col, m, NULL); d->msgView = m;
    Dialog_setContentView(d, col); return;
  }
  if (d->msgView) TextView_setText(d->msgView, msg);
}

/* ======================= View.animate() ======================= */
struct ViewAnim { View *v; ValueAnimator *va; int mask; float to[8], from[8]; int64_t dur, delay; Interpolator ip; Task end; void *endUser; bool done; };
enum { P_ALPHA, P_TX, P_TY, P_SX, P_SY, P_ROT, P_X, P_Y };
ViewAnim *View_animate(View *v) { View_clearAnimation(v); ViewAnim *a = calloc(1, sizeof *a); if (!a) return NULL; a->v = v; a->dur = 300; a->ip = AccelerateDecelerateInterpolator_new(); v->vanim = a; return a; }
static ViewAnim *setp(ViewAnim *a, int p, float v) { a->mask |= 1 << p; a->to[p] = v; return a; }
ViewAnim *ViewAnim_alpha(ViewAnim *a, float v) { return setp(a, P_ALPHA, v); } ViewAnim *ViewAnim_translationX(ViewAnim *a, float v) { return setp(a, P_TX, v); }
ViewAnim *ViewAnim_translationY(ViewAnim *a, float v) { return setp(a, P_TY, v); } ViewAnim *ViewAnim_scaleX(ViewAnim *a, float v) { return setp(a, P_SX, v); }
ViewAnim *ViewAnim_scaleY(ViewAnim *a, float v) { return setp(a, P_SY, v); } ViewAnim *ViewAnim_rotation(ViewAnim *a, float v) { return setp(a, P_ROT, v); }
ViewAnim *ViewAnim_x(ViewAnim *a, float v) { return setp(a, P_X, v); } ViewAnim *ViewAnim_y(ViewAnim *a, float v) { return setp(a, P_Y, v); }
ViewAnim *ViewAnim_setDuration(ViewAnim *a, int64_t ms) { a->dur = ms; return a; } ViewAnim *ViewAnim_setStartDelay(ViewAnim *a, int64_t ms) { a->delay = ms; return a; }
ViewAnim *ViewAnim_setInterpolator(ViewAnim *a, Interpolator i) { a->ip = i; return a; } ViewAnim *ViewAnim_withEndAction(ViewAnim *a, Task fn, void *u) { a->end = fn; a->endUser = u; return a; }
static void va_update(ValueAnimator *va, void *u) {
  ViewAnim *a = u; View *v = a->v; float f = ValueAnimator_getAnimatedValueFloat(va);
  for (int p = 0; p < 8; p++) if (a->mask & (1 << p)) {
    float val = a->from[p] + (a->to[p] - a->from[p]) * f;
    switch (p) { case P_ALPHA: v->alpha = val; break; case P_TX: v->tx = val; break; case P_TY: v->ty = val; break; case P_SX: v->sx = val; break; case P_SY: v->sy = val; break; case P_ROT: v->rot = val; break; default: break; }
  }
  ui_dirty();
}
static void free_va(void *p) { ViewAnim *a = p; ValueAnimator_free(a->va); free(a); }
static void anim_end(ValueAnimator *va, void *u) {
  (void)va; ViewAnim *a = u; if (a->done) return; a->done = true; if (a->v->vanim == a) a->v->vanim = NULL;
  Task e = a->end; void *eu = a->endUser; Handler *h = Handler_new(Looper_getMainLooper()); Handler_post(h, free_va, a); if (e) e(eu);
}
static void va_cancel(ValueAnimator *va, void *u) { (void)va; ViewAnim *a = u; a->end = NULL; }
void ViewAnim_startAt(ViewAnim *a, int64_t now) {
  View *v = a->v; a->from[P_ALPHA] = v->alpha; a->from[P_TX] = v->tx; a->from[P_TY] = v->ty; a->from[P_SX] = v->sx; a->from[P_SY] = v->sy; a->from[P_ROT] = v->rot;
  if (a->mask & (1 << P_X)) { a->mask = (a->mask & ~(1 << P_X)) | (1 << P_TX); a->to[P_TX] = a->to[P_X] - (float)v->left; }
  if (a->mask & (1 << P_Y)) { a->mask = (a->mask & ~(1 << P_Y)) | (1 << P_TY); a->to[P_TY] = a->to[P_Y] - (float)v->top; }
  a->va = ValueAnimator_ofFloat(0, 1); ValueAnimator_setDuration(a->va, a->dur); ValueAnimator_setStartDelay(a->va, a->delay); ValueAnimator_setInterpolator(a->va, a->ip);
  ValueAnimator_addUpdateListener(a->va, va_update, a); AnimatorListener l = { NULL, anim_end, va_cancel, NULL }; ValueAnimator_addListener(a->va, &l, a); ValueAnimator_startAt(a->va, now);
}
void ViewAnim_start(ViewAnim *a) { ViewAnim_startAt(a, SystemClock_uptimeMillis()); }
void View_clearAnimation(View *v) {
  ViewAnim *a = v->vanim; if (!a) return; v->vanim = NULL;
  if (a->va) { a->end = NULL; a->done = true; ValueAnimator_cancel(a->va); ValueAnimator_free(a->va); }
  free(a);
}
