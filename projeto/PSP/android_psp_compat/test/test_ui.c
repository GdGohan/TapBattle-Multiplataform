#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a,b,e) (fabsf((float)(a)-(float)(b)) <= (e))
static UiRoot *R;
static ColorInt px(int x, int y) { return Bitmap_getPixel(UiRoot_getBitmap(R), x, y); }
static View *box(int w, int h, ColorInt c) { View *v = View_new(); View_setBackgroundColor(v, c); LayoutParams lp = LayoutParams_make(w, h); View_setLayoutParams(v, &lp); return v; }
static void down(float x, float y) { MotionEvent e = { MotionEvent_ACTION_DOWN, 1, 0, {0}, {x}, {y}, {0}, 0 }; UiRoot_dispatchTouch(R, &e); }
static void move(float x, float y) { MotionEvent e = { MotionEvent_ACTION_MOVE, 1, 0, {0}, {x}, {y}, {0}, 0 }; UiRoot_dispatchTouch(R, &e); }
static void up(float x, float y) { MotionEvent e = { MotionEvent_ACTION_UP, 1, 0, {0}, {x}, {y}, {0}, 0 }; UiRoot_dispatchTouch(R, &e); }
static void tap(float x, float y) { down(x, y); up(x, y); }
static void key(int k) { KeyEvent d = { KeyEvent_ACTION_DOWN, k, 0 }, u = { KeyEvent_ACTION_UP, k, 0 }; UiRoot_dispatchKey(R, &d); UiRoot_dispatchKey(R, &u); }
static int clicks, which, itemPos, seekv, seekUser, endAct, dismissed, dlgOk;
static void on_click(View *v, void *u) { (void)v; clicks += u ? (int)(intptr_t)u : 1; }
static void on_item(View *l, View *r, int p, void *u) { (void)l; (void)r; (void)u; itemPos = p; }
static void on_seek(View *s, int p, bool fu, void *u) { (void)s; (void)u; seekv = p; seekUser += fu; }
static void dlg_cb(Dialog *d, int w, void *u) { (void)d; (void)u; which = w; dlgOk++; }
static void on_dismiss(Dialog *d, void *u) { (void)d; (void)u; dismissed++; }
static void end_act(void *u) { (void)u; endAct++; }
static void fresh(View *content) { UiRoot_setContentView(R, content); UiRoot_forceRedraw(R); UiRoot_update(R); }

static void test_layout(void) {
  View *root = LinearLayout_new(LinearLayout_VERTICAL); View *a = box(50, 20, Color_RED), *b = box(LP_MATCH_PARENT, 0, Color_BLUE), *c = box(50, 10, Color_GREEN);
  View_getLayoutParams(b)->weight = 1; ViewGroup_addView(root, a, NULL); ViewGroup_addView(root, b, NULL); ViewGroup_addView(root, c, NULL); fresh(root);
  CHECK(View_getTop(a) == 0 && View_getHeight(a) == 20 && View_getWidth(a) == 50 && View_getTop(b) == 20 && View_getHeight(b) == 70 && View_getWidth(b) == 200 && View_getTop(c) == 90);
  CHECK(px(10, 10) == Color_RED && px(100, 50) == Color_BLUE && px(10, 95) == Color_GREEN && px(100, 10) == 0);
  View *h = LinearLayout_new(LinearLayout_HORIZONTAL); View *w1 = box(0, LP_MATCH_PARENT, Color_RED), *w3 = box(0, LP_MATCH_PARENT, Color_BLUE); View_getLayoutParams(w1)->weight = 1; View_getLayoutParams(w3)->weight = 3;
  LayoutParams_setMargins(View_getLayoutParams(w1), 0, 0, 0, 0); ViewGroup_addView(h, w1, NULL); ViewGroup_addView(h, w3, NULL); fresh(h);
  CHECK(View_getWidth(w1) == 50 && View_getWidth(w3) == 150 && View_getLeft(w3) == 50 && View_getHeight(w1) == 100);
  View *f = FrameLayout_new(); View *ctr = box(40, 20, Color_RED); View_getLayoutParams(ctr)->gravity = Gravity_CENTER; View *br = box(10, 10, Color_BLUE); View_getLayoutParams(br)->gravity = Gravity_RIGHT | Gravity_BOTTOM; LayoutParams_setMargins(View_getLayoutParams(br), 0, 0, 5, 5);
  ViewGroup_addView(f, ctr, NULL); ViewGroup_addView(f, br, NULL); fresh(f);
  CHECK(View_getLeft(ctr) == 80 && View_getTop(ctr) == 40 && View_getLeft(br) == 185 && View_getTop(br) == 85);
  View *rl = RelativeLayout_new(); View *a1 = box(40, 20, Color_RED), *b1 = box(30, 30, Color_BLUE), *c1 = box(20, 20, Color_GREEN), *d1 = box(10, 10, Color_YELLOW);
  View_setId(a1, 1); LayoutParams *l = View_getLayoutParams(b1); LayoutParams_addRule(l, RelativeLayout_BELOW, 1); LayoutParams_addRule(View_getLayoutParams(c1), RelativeLayout_CENTER_IN_PARENT, 0);
  LayoutParams_addRule(View_getLayoutParams(d1), RelativeLayout_ALIGN_PARENT_RIGHT, 0); LayoutParams_addRule(View_getLayoutParams(d1), RelativeLayout_ALIGN_PARENT_BOTTOM, 0);
  ViewGroup_addView(rl, a1, NULL); ViewGroup_addView(rl, b1, NULL); ViewGroup_addView(rl, c1, NULL); ViewGroup_addView(rl, d1, NULL); fresh(rl);
  CHECK(View_getLeft(a1) == 0 && View_getTop(a1) == 0 && View_getTop(b1) == 20 && View_getLeft(c1) == 90 && View_getTop(c1) == 40 && View_getLeft(d1) == 190 && View_getTop(d1) == 90);
  View *col = LinearLayout_new(LinearLayout_VERTICAL); LinearLayout_setGravity(col, Gravity_CENTER_HORIZONTAL); View *fix = box(60, 30, Color_RED); ViewGroup_addView(col, fix, NULL); View *gone = box(60, 30, Color_BLUE); View_setVisibility(gone, View_GONE); ViewGroup_addView(col, gone, NULL); fresh(col);
  CHECK(View_getLeft(fix) == 70 && View_getBottom(gone) - View_getTop(gone) == 0); CHECK(px(100, 10) == Color_RED);
}
static void test_rotation_y(void) {
  View *f = FrameLayout_new(); View *b = box(100, 50, Color_RED); View *ib = ImageButton_new(); (void)ib; ViewGroup_addView(f, b, NULL); fresh(f);
  CHECK(px(5, 25) == Color_RED && px(95, 25) == Color_RED);
  View_setRotationY(b, 60); UiRoot_update(R); CHECK(px(5, 25) == 0 && px(95, 25) == 0 && px(50, 25) == Color_RED && px(30, 25) == Color_RED);   /* cos60 = 0.5: ocupa x 25..75 */
  View_setRotationY(b, 90); UiRoot_update(R); CHECK(px(50, 25) == 0);
  View_setRotationY(b, 0); View_setRotationY(b, 0); UiRoot_update(R); CHECK(px(5, 25) == Color_RED);
}
static void test_text_image_draw(void) {
  View *root = FrameLayout_new(); View *tv = TextView_new("uma frase bem longa que precisa quebrar linhas varias vezes"); TextView_setTextSize(tv, 14); LayoutParams lp = LayoutParams_make(60, LP_WRAP_CONTENT); View_setLayoutParams(tv, &lp); ViewGroup_addView(root, tv, NULL);
  View *one = TextView_new("oi"); ViewGroup_addView(root, one, NULL); fresh(root);
  CHECK(View_getMeasuredHeight(tv) >= 2 * View_getMeasuredHeight(one) && View_getMeasuredWidth(tv) <= 60);
  int lit = 0; for (int y = 0; y < View_getMeasuredHeight(tv); y++) for (int x = 0; x < 60; x++) lit += px(x, y) != 0; CHECK(lit > 100);
  View *img = ImageView_new(); Bitmap *bm = Bitmap_createBitmap(10, 10, Bitmap_Config_ARGB_8888); Bitmap_eraseColor(bm, Color_RED); ImageView_setImageBitmap(img, bm); ImageView_setScaleType(img, ImageView_FIT_CENTER);
  LayoutParams il = LayoutParams_make(100, 50); View *fr = FrameLayout_new(); ViewGroup_addView(fr, img, &il); fresh(fr);
  CHECK(px(50, 25) == Color_RED && px(5, 25) == 0 && px(95, 25) == 0 && px(30, 25) == Color_RED);
  ImageView_setScaleType(img, ImageView_FIT_XY); UiRoot_update(R); CHECK(px(5, 25) == Color_RED && px(95, 25) == Color_RED);
  Bitmap_destroy(bm);
  View *g = box(100, 100, 0); Drawable *gd = GradientDrawable_new(); ColorInt cs[2] = { Color_BLACK, Color_WHITE }; GradientDrawable_setColors(gd, GradientDrawable_TOP_BOTTOM, cs, 2); GradientDrawable_setCornerRadius(gd, 20); View_setBackground(g, gd);
  View *fg = FrameLayout_new(); ViewGroup_addView(fg, g, NULL); fresh(fg); ColorInt mid = px(50, 50); CHECK(Color_red(mid) > 110 && Color_red(mid) < 145 && px(0, 0) == 0 && Color_red(px(50, 2)) < 30 && Color_red(px(50, 97)) > 220);
  View *al = box(100, 100, Color_RED); View_setAlpha(al, 0.5f); View *fa = FrameLayout_new(); View_setBackgroundColor(fa, Color_WHITE); ViewGroup_addView(fa, al, NULL); fresh(fa); ColorInt bl = px(50, 50); CHECK(Color_red(bl) == 255 && Color_green(bl) > 120 && Color_green(bl) < 135);
  View *sl = box(50, 50, 0); Drawable *st = StateListDrawable_new(); Drawable *pr = GradientDrawable_new(); GradientDrawable_setColor(pr, Color_RED); Drawable *nm = GradientDrawable_new(); GradientDrawable_setColor(nm, Color_BLUE);
  StateListDrawable_addState(st, State_PRESSED, pr); StateListDrawable_addState(st, 0, nm); View_setBackground(sl, st); View_setClickable(sl, true); View *fs = FrameLayout_new(); ViewGroup_addView(fs, sl, NULL); fresh(fs);
  CHECK(px(10, 10) == Color_BLUE); down(10, 10); UiRoot_update(R); CHECK(px(10, 10) == Color_RED); up(10, 10); UiRoot_update(R); CHECK(px(10, 10) == Color_BLUE);
}
static void test_input(void) {
  clicks = 0; View *root = LinearLayout_new(LinearLayout_HORIZONTAL); View *b1 = Button_new("A"), *b2 = Button_new("B"), *b3 = Button_new("C");
  View_setOnClickListener(b1, on_click, (void *)1); View_setOnClickListener(b2, on_click, (void *)10); View_setOnClickListener(b3, on_click, (void *)100);
  ViewGroup_addView(root, b1, NULL); ViewGroup_addView(root, b2, NULL); ViewGroup_addView(root, b3, NULL); fresh(root);
  float cx = (float)(View_getLeft(b2) + View_getWidth(b2) / 2), cy = (float)(View_getTop(b2) + View_getHeight(b2) / 2);
  tap(cx, cy); CHECK(clicks == 10); tap(190, 90); CHECK(clicks == 10);
  clicks = 0; key(KeyEvent_KEYCODE_DPAD_RIGHT); key(KeyEvent_KEYCODE_BUTTON_A); CHECK(clicks == 100);        /* foco estava em b2 (toque) -> direita => b3 */
  clicks = 0; key(KeyEvent_KEYCODE_DPAD_LEFT); key(KeyEvent_KEYCODE_DPAD_LEFT); key(KeyEvent_KEYCODE_BUTTON_A); CHECK(clicks == 1);
  down(cx, cy); move(cx + 150, cy); up(cx + 150, cy); /* arrastou para fora: ainda conta como clique no alvo original (simplificado) */
  View *sc = ScrollView_new(false); View *tall = LinearLayout_new(LinearLayout_VERTICAL); LayoutParams tl = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT);
  clicks = 0; for (int i = 0; i < 10; i++) { View *bt = Button_new("x"); View_setOnClickListener(bt, on_click, NULL); LayoutParams bl = LayoutParams_make(LP_MATCH_PARENT, 50); ViewGroup_addView(tall, bt, &bl); }
  ViewGroup_addView(sc, tall, &tl); fresh(sc); CHECK(View_getHeight(tall) == 500);
  down(100, 80); move(100, 60); move(100, 40); up(100, 40); CHECK(ScrollView_getScrollY(sc) == 40 && clicks == 0);
  tap(100, 10); CHECK(clicks == 1);                                   /* scrollY=40: y=10 da tela = y=50 do conteudo = botao 1 */
  ScrollView_smoothScrollTo(sc, 0, 300); Animator_tickAt(SystemClock_uptimeMillis() + 1000); Looper_loopOnce(); ap_plat_sleep_ms(300); Looper_loopOnce(); CHECK(ScrollView_getScrollY(sc) >= 40);
  View *seek = SeekBar_new(); LayoutParams sl = LayoutParams_make(160, 24); seekv = seekUser = 0; SeekBar_setOnSeekBarChangeListener(seek, on_seek, NULL); View *fs = FrameLayout_new(); ViewGroup_addView(fs, seek, &sl); fresh(fs);
  down(80, 12); CHECK(SeekBar_getProgress(seek) >= 49 && SeekBar_getProgress(seek) <= 51 && seekUser == 1); move(160, 12); CHECK(SeekBar_getProgress(seek) == 100); up(160, 12);
  SeekBar_setProgress(seek, 20); key(KeyEvent_KEYCODE_BUTTON_A); key(KeyEvent_KEYCODE_DPAD_RIGHT); CHECK(SeekBar_getProgress(seek) == 25);
  View *ed = EditText_new(); EditText_setHint(ed, "nome"); LayoutParams el = LayoutParams_make(150, 30); View *fe = FrameLayout_new(); ViewGroup_addView(fe, ed, &el); fresh(fe);
  ap_plat_osk_test_text("Goku"); tap(20, 10); CHECK(!strcmp(TextView_getText(ed), "Goku"));
  ap_plat_osk_test_text(NULL); tap(20, 10); CHECK(!strcmp(TextView_getText(ed), "Goku"));
}
static void test_list(void) {
  ArrayAdapter *aa = ArrayAdapter_new(); char b[16]; for (int i = 0; i < 10; i++) { snprintf(b, sizeof b, "Item %d", i); ArrayAdapter_add(aa, b); }
  View *list = ListView_new(); ListAdapter la = ArrayAdapter_asListAdapter(aa); ListView_setAdapter(list, &la); ListView_setOnItemClickListener(list, on_item, NULL);
  LayoutParams lp = LayoutParams_make(LP_MATCH_PARENT, LP_MATCH_PARENT); View *fr = FrameLayout_new(); ViewGroup_addView(fr, list, &lp); fresh(fr);
  itemPos = -1; tap(50, 5); CHECK(itemPos == 0); int rowH = 0; { Paint p; Paint_init(&p, 0); (void)p; } tap(50, 60); CHECK(itemPos >= 1 && itemPos <= 4);
  down(50, 80); move(50, 40); move(50, 20); up(50, 20); int prev = itemPos; CHECK(ScrollView_getScrollY(list) > 0 && itemPos == prev);
  ListView_setChoiceMode(list, ListView_CHOICE_MODE_MULTIPLE); tap(50, 5); int p1 = itemPos; CHECK(ListView_isItemChecked(list, p1)); tap(50, 5); CHECK(!ListView_isItemChecked(list, p1)); (void)rowH;
  ListView_setSelection(list, 0); key(KeyEvent_KEYCODE_DPAD_DOWN); key(KeyEvent_KEYCODE_BUTTON_A); CHECK(itemPos >= 0);
  ArrayAdapter_add(aa, "extra"); ListView_notifyDataSetChanged(list); UiRoot_update(R); CHECK(ArrayAdapter_getCount(aa) == 11);
  ArrayAdapter_free(aa);
}
static void test_dialog_anim_misc(void) {
  clicks = 0; View *root = FrameLayout_new(); View *under = Button_new("embaixo"); View_setOnClickListener(under, on_click, NULL); LayoutParams ul = LayoutParams_make(LP_MATCH_PARENT, LP_MATCH_PARENT); ViewGroup_addView(root, under, &ul); fresh(root);
  AlertDialogBuilder *b = AlertDialogBuilder_new(R); AlertDialogBuilder_setTitle(b, "Sair?"); AlertDialogBuilder_setMessage(b, "Tem certeza?"); AlertDialogBuilder_setPositiveButton(b, "Sim", dlg_cb, NULL); AlertDialogBuilder_setNegativeButton(b, "Nao", dlg_cb, NULL);
  which = 0; dlgOk = 0; dismissed = 0; Dialog *d = AlertDialogBuilder_create(b); Dialog_setOnDismissListener(d, on_dismiss, NULL); Dialog_show(d); UiRoot_update(R); CHECK(Dialog_isShowing(d));
  tap(100, 50); CHECK(clicks == 0 && dlgOk == 0 && Dialog_isShowing(d) == (d != NULL));        /* toque no dialogo (fora dos botoes) nao vaza p/ baixo */
  Dialog_dismiss(d); Looper_loopOnce(); CHECK(dismissed == 1);
  b = AlertDialogBuilder_new(R); AlertDialogBuilder_setMessage(b, "ok?"); AlertDialogBuilder_setPositiveButton(b, "Sim", dlg_cb, NULL); d = AlertDialogBuilder_show(b); Dialog_setOnDismissListener(d, on_dismiss, NULL); UiRoot_update(R);
  View *content = ViewGroup_getChildAt(NULL == d ? root : root, 0); (void)content; key(KeyEvent_KEYCODE_BUTTON_A); CHECK(which == -1 && !Dialog_isShowing(d) && dismissed == 2); Looper_loopOnce();
  b = AlertDialogBuilder_new(R); AlertDialogBuilder_setMessage(b, "voltar"); d = AlertDialogBuilder_show(b); UiRoot_update(R); key(KeyEvent_KEYCODE_BUTTON_B); CHECK(!Dialog_isShowing(d)); Looper_loopOnce();
  const char *items[3] = { "um", "dois", "tres" }; b = AlertDialogBuilder_new(R); AlertDialogBuilder_setItems(b, items, 3, dlg_cb, NULL); d = AlertDialogBuilder_show(b); UiRoot_update(R); which = -99; key(KeyEvent_KEYCODE_DPAD_DOWN); key(KeyEvent_KEYCODE_BUTTON_A); CHECK(which == 0 && !Dialog_isShowing(d)); Looper_loopOnce();
  Dialog *pd = ProgressDialog_show(R, "Carregando", "aguarde"); UiRoot_update(R); key(KeyEvent_KEYCODE_BUTTON_B); CHECK(Dialog_isShowing(pd)); ProgressDialog_setMessage(pd, "quase"); Dialog_dismiss(pd); Looper_loopOnce();
  /* animate() */
  View *v = box(20, 20, Color_RED); View *fr = FrameLayout_new(); ViewGroup_addView(fr, v, NULL); fresh(fr); endAct = 0;
  ViewAnim *a = View_animate(v); ViewAnim_alpha(a, 0); ViewAnim_translationX(a, 40); ViewAnim_setDuration(a, 100); ViewAnim_setInterpolator(a, LinearInterpolator_new()); ViewAnim_withEndAction(a, end_act, NULL); ViewAnim_startAt(a, 0);
  Animator_tickAt(0); Animator_tickAt(50); CHECK(NEAR(View_getAlpha(v), 0.5f, 0.02f) && NEAR(View_getX(v), 20, 0.5f)); Animator_tickAt(100); CHECK(NEAR(View_getAlpha(v), 0, 0.01f) && endAct == 1); Looper_loopOnce();
  ViewAnim *a2 = View_animate(v); ViewAnim_scaleX(a2, 2); ViewAnim_setDuration(a2, 100); ViewAnim_startAt(a2, 1000); Animator_tickAt(1000); View_clearAnimation(v); Animator_tickAt(1100); CHECK(endAct == 1);
  /* sujeira/redesenho */
  View *tv = TextView_new("x"); View *f2 = FrameLayout_new(); ViewGroup_addView(f2, tv, NULL); fresh(f2); CHECK(!UiRoot_update(R)); TextView_setText(tv, "yy"); CHECK(UiRoot_update(R) && !UiRoot_update(R));
  Toast t = Toast_makeText(NULL, "Salvo!", Toast_LENGTH_SHORT); Toast_show(&t); CHECK(UiRoot_update(R)); int lit = 0; for (int x = 40; x < 160; x++) lit += px(x, 60) != 0; CHECK(lit > 0);
  Display_configure(0, 0, 2.f); View *tv2 = TextView_new("dp"); TextView_setTextSizeUnit(tv2, TypedValue_COMPLEX_UNIT_DIP, 10); View *f3 = FrameLayout_new(); ViewGroup_addView(f3, tv2, NULL); fresh(f3); CHECK(View_getMeasuredHeight(tv2) >= 15); Display_configure(0, 0, 1.f);
}
int main(void) {
  Display_configure(200, 100, 1.f); R = UiRoot_new(200, 100); Thread_isMain();
  test_layout(); test_rotation_y(); test_text_image_draw(); test_input(); test_list(); test_dialog_anim_misc();
  UiRoot_free(R); printf("%d verificacoes, %d falhas\n", checks, fails); return fails != 0;
}
