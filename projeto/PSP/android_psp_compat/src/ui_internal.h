#ifndef UI_INTERNAL_H
#define UI_INTERNAL_H
#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef enum { VK_PLAIN, VK_LINEAR, VK_FRAME, VK_RELATIVE, VK_SCROLL, VK_TEXT, VK_BUTTON, VK_IMAGE, VK_SEEK, VK_EDIT, VK_LIST, VK_CUSTOM } UKind;
enum { MS_UNSPEC = 0, MS_EXACT = 1, MS_ATMOST = 2 };
typedef struct { int mode, size; } Spec;

struct Drawable {
  int kind;                                  /* 0 gradient, 1 bitmap, 2 statelist, 3 slice */ int cap[4]; float scale;
  ColorInt color; bool hasColor; ColorInt cols[8]; int ncols, orient; float radius; int strokeW; ColorInt strokeC;
  Bitmap *bmp; struct { int mask; Drawable *d; } st[8]; int nst;
};

struct ListState { ListAdapter ad; bool hasAd; int choice; bool *checked; int nchecked; int selected; OnItemClickCb onItem; void *itemUser;
                   View **rows; int nrows; ColorInt divColor; int divH; };

struct View {
  UKind kind; View *parent, **kids; int nkids, kcap; LayoutParams lp;
  int id, vis; void *tag; bool clickable, focusable, enabled, pressed, focused, horizontal;
  int pl, pt, pr, pb; Drawable *bg; ColorInt bgColor; bool hasBgColor;
  float alpha, sx, sy, tx, ty, rot, roy, pivx, pivy; bool pivSet;
  int left, top, right, bottom, mw, mh;
  OnClickCb onClick; void *clickUser; OnViewTouchCb onTouch; void *touchUser; OnViewKeyCb onKey; void *keyUser;
  /* linear */ int orient, lgravity;
  /* texto */ char *text, *hint; ColorInt textColor; float textSize; int tgravity, minW, minH, maxW, inputType; Typeface *tf;
              float shR, shDx, shDy; ColorInt shC; bool singleLine, hasShadow; float outPx; ColorInt outC; Bitmap *compound; int compPad;
  /* imagem */ Bitmap *bmp; int scaleType; bool adjust;
  /* seek */ int smax, sprog; OnSeekBarChangeCb onSeek; void *seekUser;
  /* scroll */ int scrollX, scrollY; ValueAnimator *scrollAnim;
  struct ListState *list;
  ValueAnimator *anim; struct ViewAnim *vanim;
  /* custom (View de classe traduzida) */ void *cobj; UiCustomDraw cdraw;
};

extern int g_ui_gen;                         /* incrementa a cada mudanca visual */
extern bool g_ui_layout_dirty;
static inline void ui_dirty(void) { g_ui_gen++; }
static inline void ui_relayout(void) { g_ui_gen++; g_ui_layout_dirty = true; }

float ui_density(void);
float ui_sp(float sp);
Spec  spec_make(int mode, int size);
void  view_measure(View *v, Spec w, Spec h);
void  view_layout(View *v, int l, int t, int r, int b);
void  view_draw(View *v, Canvas *c, float alpha, bool showFocus);
void  ui_root_forget(const View *v);                        /* View_free: nenhuma raiz pode continuar apontando para v */
void  view_abs_pos(const View *v, float *x, float *y);
View *view_hit(View *v, float x, float y);                 /* x,y nas coords do PAI de v */
void  list_free_rows(View *v);
void  list_measure(View *v, Spec w, Spec h);
void  list_layout(View *v);
void  list_draw_extra(View *v, Canvas *c, float alpha);
bool  list_click_at(View *v, float lx, float ly);
bool  list_click_row(View *v, int pos);          /* coords locais do list */
void  text_paint(const View *v, Paint *p, float alpha);
float text_line_height(const Paint *p);
int   text_wrap(const Paint *p, const char *s, float maxW, int *starts, int *lens, int maxLines);
void  view_content_size(View *v, Spec w, Spec h, int *cw, int *ch);
void  view_draw_content(View *v, Canvas *c, float alpha);
bool  view_focusable(const View *v);
void  view_edit_activate(View *v);
int   seek_value_from_x(const View *v, float x);
void  scroll_by(View *v, int dx, int dy);
void  scroll_ensure_visible(View *scroll, const View *child);
#endif
