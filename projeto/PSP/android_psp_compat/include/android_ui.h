#ifndef ANDROID_UI_H
#define ANDROID_UI_H
/* Mini-toolkit de UI (android.view/widget/app) para o PSP: View, LinearLayout, FrameLayout, RelativeLayout,
 * ScrollView, TextView, Button, ImageView, SeekBar, EditText, ListView(+Adapter), Dialog/AlertDialog/ProgressDialog,
 * Drawables e View.animate(). Tudo e desenhado por software num Bitmap (UiRoot) e so e redesenhado quando algo mudou.
 * A posse e da arvore: addView() transfere o filho ao pai; View_free() libera a subarvore. */

typedef struct View View;
typedef struct Drawable Drawable;

/* ---------- constantes (valores do Android) ---------- */
#define LP_MATCH_PARENT (-1)   /* j2c: LayoutParams.MATCH_PARENT int */
#define LP_WRAP_CONTENT (-2)   /* j2c: LayoutParams.WRAP_CONTENT int */
enum { View_VISIBLE = 0, View_INVISIBLE = 4, View_GONE = 8 };
enum { Gravity_LEFT = 3, Gravity_RIGHT = 5, Gravity_CENTER_HORIZONTAL = 1, Gravity_TOP = 0x30, Gravity_BOTTOM = 0x50,
       Gravity_CENTER_VERTICAL = 0x10, Gravity_CENTER = 0x11, Gravity_START = 3, Gravity_END = 5 };
enum { LinearLayout_HORIZONTAL = 0, LinearLayout_VERTICAL = 1 };
enum { ImageView_FIT_XY, ImageView_FIT_CENTER, ImageView_CENTER_CROP, ImageView_CENTER };
enum { RelativeLayout_ALIGN_PARENT_LEFT = 1, RelativeLayout_ALIGN_PARENT_TOP = 2, RelativeLayout_ALIGN_PARENT_RIGHT = 4,
       RelativeLayout_ALIGN_PARENT_BOTTOM = 8, RelativeLayout_CENTER_HORIZONTAL = 16, RelativeLayout_CENTER_VERTICAL = 32,
       RelativeLayout_CENTER_IN_PARENT = 48,
       /* regras com ancora (id): */ RelativeLayout_BELOW = 0x100, RelativeLayout_ABOVE = 0x200, RelativeLayout_RIGHT_OF = 0x400, RelativeLayout_LEFT_OF = 0x800 };
enum { InputType_TYPE_CLASS_TEXT = 1, InputType_TYPE_CLASS_NUMBER = 2 };
enum { ListView_CHOICE_MODE_NONE = 0, ListView_CHOICE_MODE_SINGLE = 1, ListView_CHOICE_MODE_MULTIPLE = 2 };
enum { GradientDrawable_TOP_BOTTOM, GradientDrawable_LEFT_RIGHT, GradientDrawable_BOTTOM_TOP, GradientDrawable_RIGHT_LEFT };
enum { State_PRESSED = 1, State_DISABLED = 2, State_FOCUSED = 4 };       /* StateListDrawable: mascara; 0 = padrao */

/* ---------- LayoutParams ---------- */
typedef struct { int width, height, ml, mt, mr, mb, gravity; float weight; uint32_t rules; int below, above, rightOf, leftOf; int layoutInDisplayCutoutMode, flags; } LayoutParams;   /* tambem serve de WindowManager.LayoutParams */
LayoutParams LayoutParams_make(int w, int h);                   /* new LayoutParams(w,h) */
/* new LayoutParams(w,h[,gravity|weight]) como objeto Java (ponteiro; o j2c.py usa estes). Vazam como os demais objetos sem GC. */
#include <stdlib.h>
static inline LayoutParams *LayoutParams_newA(int w, int h) { LayoutParams *p = (LayoutParams *)calloc(1, sizeof *p); if (p) *p = LayoutParams_make(w, h); return p; }
static inline LayoutParams *LayoutParams_newG(int w, int h, int g) { LayoutParams *p = LayoutParams_newA(w, h); if (p) p->gravity = g; return p; }
static inline LayoutParams *LayoutParams_newW(int w, int h, float wt) { LayoutParams *p = LayoutParams_newA(w, h); if (p) p->weight = wt; return p; }
void LayoutParams_setMargins(LayoutParams *lp, int l, int t, int r, int b);
void LayoutParams_addRule(LayoutParams *lp, int rule, int anchorId);   /* anchorId ignorado nas regras ALIGN/CENTER */

/* ---------- Drawables ---------- */
Drawable *GradientDrawable_new(void);
void GradientDrawable_setColor(Drawable *d, ColorInt c);
void GradientDrawable_setColors(Drawable *d, int orientation, const ColorInt *colors, int n);   /* GradientDrawable(Orientation, int[]) */
void GradientDrawable_setCornerRadius(Drawable *d, float r);
void GradientDrawable_setCornerRadii(Drawable *d, const float radii[8]);   /* aproximado: usa o maior raio */
void GradientDrawable_setStroke(Drawable *d, int width, ColorInt c);
Drawable *BitmapDrawable_new(Bitmap *b);                         /* nao toma posse do bitmap */
static inline Drawable *BitmapDrawable_newResources(void *resources, Bitmap *b) { (void)resources; return BitmapDrawable_new(b); }
Drawable *SliceDrawable_new(Bitmap *b, const int caps[4], float scale);   /* pontas fixas (esq, topo, dir, base), miolo estica; scale 0 = pela altura. Nao toma posse */
Drawable *GradientDrawable_vertical(ColorInt top, ColorInt bottom);
Drawable *StateListDrawable_new(void);
void StateListDrawable_addState(Drawable *d, int stateMask, Drawable *child);   /* toma posse do filho */
void  Drawable_free(Drawable *d);
void  Drawable_draw(const Drawable *d, Canvas *c, float l, float t, float r, float b, int state, float alpha);
int  Drawable_getIntrinsicWidth(const Drawable *d);
int  Drawable_getIntrinsicHeight(const Drawable *d);
static inline void Drawable_drawSimple(const Drawable *d, Canvas *c) {
    Drawable_draw(d, c, 0, 0, (float)Drawable_getIntrinsicWidth(d), (float)Drawable_getIntrinsicHeight(d), 0, 1.0f);
}

/* ---------- criacao ---------- */
View *View_new(void);
View *LinearLayout_new(int orientation);
View *FrameLayout_new(void);
View *RelativeLayout_new(void);
View *ScrollView_new(bool horizontal);                           /* ScrollView / HorizontalScrollView */
View *TextView_new(const char *text);
View *Button_new(const char *text);
View *ImageView_new(void);
View *ImageButton_new(void);                                     /* ImageView clicavel/focavel */
View *SeekBar_new(void);
View *EditText_new(void);
View *ListView_new(void);
void  View_free(View *v);
int   View_generateViewId(void);

/* ---------- arvore ---------- */
void  ViewGroup_addView(View *parent, View *child, const LayoutParams *lp);   /* lp NULL = WRAP/WRAP */
/* View customizada de uma classe traduzida (extends View, desenha no onDraw): o objeto do j2c nao e um View desta camada.
 * ui_custom_register cria o View hospedeiro (desenha chamando draw(obj, canvas)); as funcoes de arvore/tamanho aceitam o
 * proprio objeto no lugar do View e trocam pelo hospedeiro (ui_custom_host). */
typedef void (*UiCustomDraw)(void *obj, struct Canvas *c);
View *ui_custom_register(void *obj, UiCustomDraw draw);
View *ui_custom_host(void *objOrView);
void  ViewGroup_removeView(View *parent, View *child);                         /* devolve a posse ao chamador (nao libera) */
void  ViewGroup_removeAllViews(View *parent);                                  /* libera os filhos */
int   ViewGroup_getChildCount(const View *parent);
View *ViewGroup_getChildAt(const View *parent, int i);
View *View_getParent(const View *v);
View *View_findViewById(View *root, int id);

/* ---------- View ---------- */
void  View_setId(View *v, int id);   int View_getId(const View *v);
void  View_setTag(View *v, void *tag); void *View_getTag(const View *v);
void  View_setVisibility(View *v, int vis);  int View_getVisibility(const View *v);
void  View_setLayoutParams(View *v, const LayoutParams *lp);  LayoutParams *View_getLayoutParams(View *v);
void  View_setPadding(View *v, int l, int t, int r, int b);
void  View_setBackgroundColor(View *v, ColorInt c);
void  View_setBackground(View *v, Drawable *d);                  /* toma posse */
void  View_setAlpha(View *v, float a);       float View_getAlpha(const View *v);
void  View_setScaleX(View *v, float s); void View_setScaleY(View *v, float s);
void  View_setPivotX(View *v, float p); void View_setPivotY(View *v, float p);
void  View_setTranslationX(View *v, float t); void View_setTranslationY(View *v, float t);
void  View_setRotation(View *v, float deg);
void  View_setRotationY(View *v, float deg);                     /* APROXIMADO: escala horizontal por cos(deg) (sem perspectiva); >90 espelha */
float View_getRotationY(const View *v);
void  View_setX(View *v, float x); void View_setY(View *v, float y);
float View_getX(const View *v); float View_getY(const View *v);
void  View_setEnabled(View *v, bool e);  bool View_isEnabled(const View *v);
void  View_setClickable(View *v, bool c); void View_setFocusable(View *v, bool f);
bool  View_requestFocus(View *v);
int   View_getLeft(const View *v), View_getTop(const View *v), View_getRight(const View *v), View_getBottom(const View *v);
int   View_getWidth(const View *v, ...);
int   View_getHeight(const View *v, ...);
static inline int View_getWidthWithUnused(const View *v, void *unused) { (void)unused; return View_getWidth(v); }
int   View_getMeasuredWidth(const View *v, ...), View_getMeasuredHeight(const View *v, ...);
void  View_getLocationInWindow(const View *v, int out[2]);
void  View_invalidate(View *v);
void  View_post(View *v, Task fn, void *user);                   /* roda na thread principal */
void  View_postDelayed(View *v, Task fn, void *user, int ms);
typedef void (*OnClickCb)(View *v, void *user);
typedef bool (*OnViewTouchCb)(View *v, const MotionEvent *e, void *user);    /* true = consumiu */
typedef bool (*OnViewKeyCb)(View *v, int keyCode, const KeyEvent *e, void *user);
void  View_setOnClickListener(View *v, OnClickCb cb, void *user);
void  View_setOnTouchListener(View *v, OnViewTouchCb cb, void *user);
void  View_setOnKeyListener(View *v, OnViewKeyCb cb, void *user);
bool  View_performClick(View *v);

/* ---------- layouts ---------- */
void  LinearLayout_setOrientation(View *v, int o);
void  LinearLayout_setGravity(View *v, int g);
void  ScrollView_smoothScrollTo(View *v, int x, int y);
int   ScrollView_getScrollX(const View *v); int ScrollView_getScrollY(const View *v);

/* ---------- TextView / Button / EditText ---------- */
void  TextView_setText(View *v, const char *s);  const char *TextView_getText(const View *v);
void  TextView_setTextColor(View *v, ColorInt c);
void  TextView_setTextSize(View *v, float sp);                   /* unidade SP (usa DisplayMetrics) */
void  TextView_setTextSizeUnit(View *v, int unit, float size);   /* COMPLEX_UNIT_* */
void  TextView_setGravity(View *v, int g);
void  TextView_setTypeface(View *v, Typeface *t);
void  TextView_setShadowLayer(View *v, float radius, float dx, float dy, ColorInt c);
void  TextView_setOutline(View *v, float px, ColorInt c);       /* contorno em volta das letras (0 = sem) */
void  TextView_setSingleLine(View *v, bool s);
void  TextView_setMinWidth(View *v, int w); void TextView_setMinHeight(View *v, int h); void TextView_setMaxWidth(View *v, int w);
void  TextView_setCompoundDrawable(View *v, Bitmap *left, int padding);      /* setCompoundDrawablesWithIntrinsicBounds(left,..) */
void  EditText_setHint(View *v, const char *s);
void  EditText_setInputType(View *v, int t);
/* EditText abre o teclado do PSP (OSK, modal). No host usa ap_plat_osk_test_text(). */

/* ---------- ImageView ---------- */
void  ImageView_setImageBitmap(View *v, Bitmap *b);              /* nao toma posse */
void  ImageView_setImageDrawable(View *v, Drawable *d);          /* toma posse (do Drawable, nao do bitmap) */
void  ImageView_setScaleType(View *v, int t);
void  ImageView_setAdjustViewBounds(View *v, bool a);

/* ---------- SeekBar ---------- */
typedef void (*OnSeekBarChangeCb)(View *seekBar, int progress, bool fromUser, void *user);
void  SeekBar_setMax(View *v, int max); void SeekBar_setProgress(View *v, int p); int SeekBar_getProgress(const View *v);
void  SeekBar_setOnSeekBarChangeListener(View *v, OnSeekBarChangeCb cb, void *user);

/* ---------- ListView / adapters ---------- */
typedef struct {
  int   (*getCount)(void *user);
  const char *(*getItemText)(void *user, int pos);                 /* ArrayAdapter<String> */
  View *(*getView)(void *user, int pos, View *convertView);        /* BaseAdapter; NULL = linha de texto padrao */
  void *user;
} ListAdapter;
typedef void (*OnItemClickCb)(View *list, View *row, int pos, void *user);
void  ListView_setAdapter(View *v, const ListAdapter *a);
void  ListView_notifyDataSetChanged(View *v);
void  ListView_setOnItemClickListener(View *v, OnItemClickCb cb, void *user);
void  ListView_setChoiceMode(View *v, int mode);
bool  ListView_isItemChecked(const View *v, int pos);
void  ListView_setItemChecked(View *v, int pos, bool checked);
void  ListView_setSelection(View *v, int pos);
void  ListView_smoothScrollToPosition(View *v, int pos);
void  ListView_setDivider(View *v, ColorInt c, int heightPx);
/* ArrayAdapter<String> pronto: copia as strings. */
typedef struct ArrayAdapter ArrayAdapter;
ArrayAdapter *ArrayAdapter_new(void);
void  ArrayAdapter_add(ArrayAdapter *a, const char *s);
void  ArrayAdapter_clear(ArrayAdapter *a);
int   ArrayAdapter_getCount(const ArrayAdapter *a);
const char *ArrayAdapter_getItem(const ArrayAdapter *a, int pos);
ListAdapter ArrayAdapter_asListAdapter(ArrayAdapter *a);
void  ArrayAdapter_free(ArrayAdapter *a);

/* ---------- Dialog / AlertDialog / ProgressDialog ---------- */
typedef struct UiRoot UiRoot;
typedef struct Dialog Dialog;
typedef void (*DialogClickCb)(Dialog *d, int which, void *user);       /* which: -1 positivo, -2 negativo, -3 neutro, >=0 item */
Dialog *Dialog_new(UiRoot *root);                                      /* new Dialog(ctx) */
static inline Dialog *Dialog_newTheme(UiRoot *root, int theme) { (void)theme; return Dialog_new(root); }
void  Dialog_setContentView(Dialog *d, View *content);                 /* toma posse */
void  Dialog_show(Dialog *d);  void Dialog_dismiss(Dialog *d);  bool Dialog_isShowing(const Dialog *d);
void  Dialog_setCancelable(Dialog *d, bool c);  void Dialog_setCanceledOnTouchOutside(Dialog *d, bool c);
void  Dialog_setOnDismissListener(Dialog *d, void (*cb)(Dialog *d, void *user), void *user);
void  Dialog_free(Dialog *d);
typedef struct AlertDialogBuilder AlertDialogBuilder;
AlertDialogBuilder *AlertDialogBuilder_new(UiRoot *root);
void  AlertDialogBuilder_setTitle(AlertDialogBuilder *b, const char *s);
void  AlertDialogBuilder_setMessage(AlertDialogBuilder *b, const char *s);
void  AlertDialogBuilder_setPositiveButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *user);
void  AlertDialogBuilder_setNegativeButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *user);
void  AlertDialogBuilder_setNeutralButton(AlertDialogBuilder *b, const char *s, DialogClickCb cb, void *user);
void  AlertDialogBuilder_setItems(AlertDialogBuilder *b, const char *const *items, int n, DialogClickCb cb, void *user);
void  AlertDialogBuilder_setView(AlertDialogBuilder *b, View *v);
void  AlertDialogBuilder_setCancelable(AlertDialogBuilder *b, bool c);
Dialog *AlertDialogBuilder_create(AlertDialogBuilder *b);              /* consome o builder */
Dialog *AlertDialogBuilder_show(AlertDialogBuilder *b);
Dialog *ProgressDialog_show(UiRoot *root, const char *title, const char *message);   /* ProgressDialog.show(ctx,title,msg) */
static inline Dialog *ProgressDialog_showDialog(Dialog *d) { Dialog_show(d); return d; }
void  ProgressDialog_setMessage(Dialog *d, const char *msg);

/* ---------- janela (substitui Activity.setContentView + ViewRootImpl) ---------- */
UiRoot *UiRoot_new(int w, int h);
void  UiRoot_free(UiRoot *r);
void  UiRoot_setContentView(UiRoot *r, View *content);                 /* toma posse */
View *UiRoot_getContentView(UiRoot *r);
bool  UiRoot_dispatchTouch(UiRoot *r, const MotionEvent *e);           /* ligar ao InputDispatcher.onTouch */
bool  UiRoot_dispatchKey(UiRoot *r, const KeyEvent *e);                /* D-pad move o foco; BUTTON_A clica; BUTTON_B volta/fecha dialogo */
void  UiRoot_setCursor(UiRoot *r, float x, float y, bool visible);
/* Mede/posiciona/desenha se algo mudou. Retorna true se redesenhou (entao reenvie a textura). */
bool  UiRoot_update(UiRoot *r);
void  UiRoot_forceRedraw(UiRoot *r);
const Bitmap *UiRoot_getBitmap(const UiRoot *r);
/* Entrada de texto: o EditText chama isto. Plataforma: OSK do PSP; host: texto de teste. */
bool  ap_plat_osk(const char *title, const char *initial, char *out, size_t n, bool numeric);
/* ---------- sobreposicao de UI sobre o jogo (ui_overlay.c) ---------- */
UiRoot *UiOverlay_root(void);                                   /* raiz padrao: Dialog_new(NULL)/AlertDialogBuilder_new(NULL) usam esta */
bool  UiOverlay_active(void);                                   /* ha dialogo, toast ou conteudo aberto */
bool  UiOverlay_key(const KeyEvent *e);                         /* true = consumido pela UI (nao repassar ao jogo) */
bool  UiRoot_scrollWheel(UiRoot *r, int dy);                  /* roda do mouse: rola a 1a lista vertical do topo */
bool  UiOverlay_wheel(int dy);                                  /* idem, na raiz do overlay (true se havia UI aberta) */
bool  UiOverlay_touch(const MotionEvent *e, float renderScale); /* idem; coordenadas em pixels do framebuffer */
void  UiOverlay_draw(float cx, float cy, float renderScale, int fbw, int fbh, bool showCursor);   /* depois do quadro do jogo, antes de GLES_endFrame */
bool  UiRoot_isActive(const UiRoot *r);
int   UiRoot_dialogCount(const UiRoot *r);
void  UiRoot_dismissAll(UiRoot *r);
bool  UiRoot_touchPasses(const UiRoot *r, float x, float y);
bool  UiRoot_keysPass(const UiRoot *r);
void  UiRoot_resize(UiRoot *r, int w, int h);
void  UiOverlay_resize(void);                                   /* acompanha Display_configure (escala de render) */
/* Tecla enviada ANTES da UI quando nao ha dialogo aberto (BACK da "Activity" em foreground). true = consumida. */
void  UiOverlay_setBackHandler(bool (*cb)(const KeyEvent *, void *), void *user);
/* ---------- rede (net_util.c) ---------- */
bool  ap_net_init(void);                                         /* pilha de sockets do SDK da plataforma (idempotente) */
bool  ap_net_local_ip(char *out, size_t n);                      /* IP local desta maquina ("192.168.0.10"); false = sem rede */
void  ap_plat_osk_test_text(const char *t);                            /* so host/testes */

/* ---------- View.animate() (ViewPropertyAnimator) ---------- */
typedef struct ViewAnim ViewAnim;
ViewAnim *View_animate(View *v);
ViewAnim *ViewAnim_alpha(ViewAnim *a, float v);
ViewAnim *ViewAnim_translationX(ViewAnim *a, float v);
ViewAnim *ViewAnim_translationY(ViewAnim *a, float v);
ViewAnim *ViewAnim_scaleX(ViewAnim *a, float v);
ViewAnim *ViewAnim_scaleY(ViewAnim *a, float v);
ViewAnim *ViewAnim_rotation(ViewAnim *a, float v);
ViewAnim *ViewAnim_x(ViewAnim *a, float v);
ViewAnim *ViewAnim_y(ViewAnim *a, float v);
ViewAnim *ViewAnim_setDuration(ViewAnim *a, int64_t ms);
ViewAnim *ViewAnim_setStartDelay(ViewAnim *a, int64_t ms);
ViewAnim *ViewAnim_setInterpolator(ViewAnim *a, Interpolator i);
ViewAnim *ViewAnim_withEndAction(ViewAnim *a, Task fn, void *user);
void      ViewAnim_start(ViewAnim *a);                                 /* e libera sozinho ao terminar */
void      ViewAnim_startAt(ViewAnim *a, int64_t nowMs);                /* testes */
void      View_clearAnimation(View *v);                                /* cancela a animacao em curso */

/* ---------- Dialog.OnKeyListener ---------- */
typedef bool (*OnDialogKeyCb)(Dialog *d, int keyCode, const KeyEvent *e, void *user);
void Dialog_setOnKeyListener(Dialog *d, OnDialogKeyCb cb, void *user);   /* chamado no BACK/B antes de cancelar */

/* ---------- Window (Dialog.getWindow()): no PSP a tela e sempre cheia, entao so guarda as flags ---------- */
typedef struct Window { int flags; } Window;
Window *Dialog_getWindow(Dialog *d);                              /* flags por dialogo (ui_root.c) */
static inline void Window_addFlags(Window *w, int f) { if (w) w->flags |= f; }
static inline void Window_clearFlags(Window *w, int f) { if (w) w->flags &= ~f; }
static inline void Window_setFlags(Window *w, int f, int mask) { if (w) w->flags = (w->flags & ~mask) | (f & mask); }
static inline LayoutParams *Window_getAttributes(Window *w) { static LayoutParams lp; (void)w; return &lp; }
static inline void Window_setAttributes(Window *w, LayoutParams *lp) { (void)w; (void)lp; }
static inline void Window_setBackgroundDrawableResource(Window *w, int res) { (void)w; (void)res; }
static inline void Window_setBackgroundDrawable(Window *w, void *d) { (void)w; (void)d; }
static inline void Window_setLayout(Window *w, int width, int height) { (void)w; (void)width; (void)height; }
static inline View *Window_getDecorView(Window *w) { static View *v; (void)w; if (!v) v = View_new(); return v; }
static inline void View_setSystemUiVisibility(View *v, int f) { (void)v; (void)f; }

/* ---------- VideoView ----------
 * O PSP nao toca os .mp4 do mod; o VideoView avisa "terminou" na proxima passada do laco (OnCompletion), para o fluxo do
 * Story/Extra mode seguir. Video em PMF e tratado por video_core/game_video (Video.dac), nao por aqui. */
#include "android_media.h"
View *VideoView_new(void);
void  VideoView_setVideoPath(View *v, const char *path);
void  VideoView_start(View *v);  void VideoView_pause(View *v);  void VideoView_stopPlayback(View *v);
void  VideoView_seekTo(View *v, int ms);  bool VideoView_isPlaying(const View *v);
void  VideoView_setOnCompletionListener(View *v, MediaPlayer_Listener l, void *user);
void  VideoView_setOnErrorListener(View *v, MediaPlayer_ErrorListener l, void *user);
void  VideoView_setOnPreparedListener(View *v, MediaPlayer_Listener l, void *user);
static inline void VideoView_setVisibility(View *v, int vis) { View_setVisibility(v, vis); }
struct VideoPlayer;
void VideoView_tick(uint32_t nowMs);   /* 1x por quadro (tcb_video.c) */
int  VideoView_players(const struct VideoPlayer **out, int max);   /* players em execucao (overlay/blit) */
#endif
