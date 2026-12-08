/* j2c v4: MenuKit */
#include "j2c_all.h"
#define MK_SCALE 0.72f   /* os menus foram feitos para um celular com 360 dp de altura; aqui sao 272 */

int32_t MenuKit_ACCENT;
int32_t MenuKit_BLUE;
int32_t MenuKit_GOLD;
int32_t MenuKit_GREEN;
int32_t MenuKit_NAVY;
int32_t MenuKit_PANEL;
Handler * MenuKit_uiHandler;
const char * * MenuKit_IMAGE_EXT;
Typeface * MenuKit_titleFace;
int32_t MenuKit_SILVER;
void MenuKit___init(MenuKit *self) {
    if (!self) return;
}

MenuKit *MenuKit_new(void) {
    MenuKit *self = (MenuKit *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit));
    if (!self) return NULL;
    self->__cls = MenuKit_CLSID;
    MenuKit___init(self);
    return self;
}

/* completo: 0 TODO */
Handler * MenuKit_ui(void) {
    if ((MenuKit_uiHandler == NULL)) {
        (MenuKit_uiHandler = Handler_new(Looper_getMainLooper()));
    }
    return MenuKit_uiHandler;
}

/* completo: 0 TODO */
void MenuKit_runOnUi(Runnable * r) {
    if ((Looper_myLooper() == Looper_getMainLooper())) {
        j2c_virt_run_0((void *)(r));
    } else {
        Handler_post(MenuKit_ui(), (Runnable)j2c_tramp_Runnable_run_0, r);
    }
}

const char * MenuKit_tr(const char * en, const char * pt) {
    return ("pt" ? pt : en);
}

/* parcial: 1 TODO */
int32_t MenuKit_dp(Context * c, float v) {
    return lround(TypedValue_applyDimension(1, v * MK_SCALE, ap_displayMetrics()));
}

/* completo: 0 TODO */
Entry * MenuKit_parseEntry(const char * line, const char * tag) {
    if ((line == NULL)) {
        return NULL;
    }
    const char * s = Str_trim(line);
    if (((((Str_len(s) == 0) || Str_startsWith(s, "//")) || Str_startsWith(s, "#")) || (!Str_startsWith(s, tag)))) {
        return NULL;
    }
    int32_t colon = Str_indexOfC(s, ':');
    if ((colon < 0)) {
        return NULL;
    }
    const char * payload = Str_trim(Str_sub(s, (colon + 1)));
    const char * extra = "";
    int32_t bar = Str_indexOfC(payload, '|');
    if ((bar >= 0)) {
        {
        (extra = Str_trim(Str_sub(payload, (bar + 1))));
        (payload = Str_trim(Str_sub2(payload, 0, bar)));
        }
    }
    const char * key = payload;
    const char * label = payload;
    int32_t eq = Str_indexOfC(payload, '=');
    if ((eq >= 0)) {
        {
        (key = Str_trim(Str_sub2(payload, 0, eq)));
        (label = Str_trim(Str_sub(payload, (eq + 1))));
        if ((Str_len(label) == 0)) {
            (label = key);
        }
        }
    }
    if ((Str_len(key) == 0)) {
        return NULL;
    }
    return Entry_new(key, label, extra);
}

/* completo: 0 TODO */
J2CList * MenuKit_readEntries(File * file, const char * tag) {
    J2CList * out = J2CList_new();
    if (((file == NULL) || (!File_isFile(file)))) {
        return out;
    }
    BufferedReader * volatile br = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (br = BufferedReader_newFileReader(FileReader_new(file)));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                Entry * e = MenuKit_parseEntry(line, tag);
                if ((e != NULL)) {
                    J2CList_add(out, (void *)(e));
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            } else {
                if ((br != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(br);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((br != NULL)) {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                BufferedReader_close(br);
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
void MenuKit_playSound(Context * ctx, const char * fileName) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * f = AndroidData_getFile(ctx, fileName);
    if ((!File_exists(f))) {
        return;
    }
    MediaPlayer * p = MediaPlayer_new();
    MediaPlayer_setDataSource(p, File_getAbsolutePath(f));
    MediaPlayer_setOnPreparedListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onPrepared_1, (void *)(MenuKit_anon1_new()));
    MediaPlayer_setOnCompletionListener(p, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(MenuKit_anon2_new()));
    MediaPlayer_setOnErrorListener(p, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(MenuKit_anon3_new()));
    MediaPlayer_prepareAsync(p);
}

/* parcial: 2 TODO */
bool MenuKit_isImage(const char * name) {
    const char * n = Str_toLower(name);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(MenuKit_IMAGE_EXT); j2c_iNone++) {
        const char * ext = MenuKit_IMAGE_EXT[j2c_iNone];
        if (Str_endsWith(n, ext)) {
            return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
const char * MenuKit_baseName(const char * name) {
    int32_t dot = Str_lastIndexOfCharFrom(name, '.', Str_len(name) - 1);
    return ((dot > 0) ? Str_sub2(name, 0, dot) : name);
}

/* completo: 0 TODO */
int32_t MenuKit_naturalCompare(const char * a, const char * b) {
    int32_t i = 0;
    int32_t j = 0;
    while (((i < Str_len(a)) && (j < Str_len(b)))) {
        {
        uint16_t ca = Str_charAt(a, i);
        uint16_t cb = Str_charAt(b, j);
        if ((J2C_isDigit(ca) && J2C_isDigit(cb))) {
            {
            int32_t si = i;
            int32_t sj = j;
            while (((i < Str_len(a)) && J2C_isDigit(Str_charAt(a, i)))) {
                (i++);
            }
            while (((j < Str_len(b)) && J2C_isDigit(Str_charAt(b, j)))) {
                (j++);
            }
            const char * na = Str_replaceFirst(Str_sub2(a, si, i), "^0+(?=.)", "");
            const char * nb = Str_replaceFirst(Str_sub2(b, sj, j), "^0+(?=.)", "");
            if ((Str_len(na) != Str_len(nb))) {
                return ((Str_len(na) < Str_len(nb)) ? (-1) : 1);
            }
            int32_t c = Str_compareTo(na, nb);
            if ((c != 0)) {
                return c;
            }
            }
        } else {
            {
            uint16_t la = J2C_charLower(ca);
            uint16_t lb = J2C_charLower(cb);
            if ((la != lb)) {
                return ((la < lb) ? (-1) : 1);
            }
            (i++);
            (j++);
            }
        }
        }
    }
    return ((Str_len(a) - i) - (Str_len(b) - j));
}

J2CList * MenuKit_listImages(File * dir) {
    J2CList * out = J2CList_new();
    if (((dir == NULL) || (!File_isDirectory(dir)))) {
        return out;
    }
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return out;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        if (((File_isFile(f) && MenuKit_isImage(File_getName(f))) && (!Str_eqIC(MenuKit_baseName(File_getName(f)), "default")))) {
            J2CList_add(out, (void *)(f));
        }
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "sort");
    return out;
}

/* completo: 0 TODO */
File * MenuKit_findImage(File * dir, const char * base) {
    if ((((dir == NULL) || (base == NULL)) || (Str_len(base) == 0))) {
        return NULL;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(MenuKit_IMAGE_EXT); j2c_iNone++) {
        const char * ext = MenuKit_IMAGE_EXT[j2c_iNone];
        {
        File * f = File_new2(dir, J2C_concat(base, ext));
        if (File_isFile(f)) {
            return f;
        }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
Bitmap * MenuKit_decodeSampled(File * f, int32_t reqW, int32_t reqH) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    BitmapFactory_Options * o = Options_new();
    (o->inJustDecodeBounds = true);
    BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
    int32_t sample = 1;
    while ((((o->outWidth / (sample * 2)) >= reqW) && ((o->outHeight / (sample * 2)) >= reqH))) {
        (sample *= 2);
    }
    (o->inJustDecodeBounds = false);
    (o->inSampleSize = sample);
    return BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
}

/* parcial: 1 TODO */
Activity * MenuKit_activityOf(Context * c) {
    while (J2C_isinst((const void *)(c), (int32_t)(0))) {
        {
        if (J2C_isinst((const void *)(c), (int32_t)(0))) {
            return ((Activity *)(c));
        }
        (c = J2C_TODO("metodo de objeto externo", "ContextWrapper.getBaseContext"));
        }
    }
    return NULL;
}

/* completo: 0 TODO */
Typeface * MenuKit_titleFont(void) {
    if ((MenuKit_titleFace == NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (MenuKit_titleFace = Typeface_create(Typeface_DEFAULT_BOLD, Typeface_BOLD | Typeface_ITALIC));
        }
    }
    return MenuKit_titleFace;
}

/* completo: 0 TODO */
GradientDrawable * MenuKit_shape(int32_t color, float radiusPx) {
    GradientDrawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, color);
    GradientDrawable_setCornerRadius(g, radiusPx);
    return g;
}

/* Drawables do menu no toolkit de UI do port: Slant (Drawable proprio com Path/Paint) e a lista de estados com int[] viram GradientDrawable/StateListDrawable nativos. */
/* Drawables do menu no toolkit de UI do port: Slant (Drawable proprio com Path/Paint) e a lista de estados com int[] viram GradientDrawable/StateListDrawable nativos. */
/* Drawables do menu no toolkit de UI do port: Slant (Drawable proprio com Path/Paint) e a lista de estados com int[] viram GradientDrawable/StateListDrawable nativos. */
/* Drawables do menu no toolkit de UI do port: Slant (Drawable proprio com Path/Paint) e a lista de estados com int[] viram GradientDrawable/StateListDrawable nativos. */
static Drawable * mk_grad(int32_t top, int32_t bottom, int32_t stroke, float strokePx, float radiusPx) {
    Drawable * g = GradientDrawable_new();
    ColorInt cs[2] = { (ColorInt)top, (ColorInt)bottom };
    GradientDrawable_setColors(g, 0, cs, 2);
    GradientDrawable_setCornerRadius(g, radiusPx);
    if (strokePx > 0) { GradientDrawable_setStroke(g, (int)(strokePx + 0.5f), (ColorInt)stroke); }
    return g;
}
Drawable * MenuKit_pressable(int32_t normal, int32_t pressed, float radiusPx) {
    StateListDrawable * s = StateListDrawable_new();
    StateListDrawable_addState(s, State_PRESSED, MenuKit_shape(pressed, radiusPx));
    StateListDrawable_addState(s, 0, MenuKit_shape(normal, radiusPx));
    return s;
}

/* completo: 0 TODO */
Drawable * MenuKit_skinned(Context * c, const char * name, Drawable * fallback) {
    Drawable * d = MenuSkin_bar(c, name);
    return ((d != NULL) ? d : fallback);
}

Drawable * MenuKit_slant(Context * c, int32_t top, int32_t bottom, int32_t stroke, float strokeDp, float skewDp) {
    return mk_grad(top, bottom, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp));
}

Drawable * MenuKit_plate(Context * c, int32_t top, int32_t bottom, int32_t stroke, float skewDp) {
    return mk_grad(top, bottom, stroke, MenuKit_dp(c, 1.5f), MenuKit_dp(c, skewDp));
}

Drawable * MenuKit_slantPressable(Context * c, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, float strokeDp, float skewDp) {
    StateListDrawable * s = StateListDrawable_new();
    StateListDrawable_addState(s, State_PRESSED, mk_grad(topP, botP, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp)));
    StateListDrawable_addState(s, 0, mk_grad(topN, botN, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp)));
    return s;
}

Drawable * MenuKit_panelBackground(Context * c) {
    Drawable * d = MenuSkin_panel(c, "panel", (MenuKit_dp(c, 1.0f) * 0.9f));
    return ((d != NULL) ? d : mk_grad(0xF0176B91, 0xF00A2C45, MenuKit_BLUE, MenuKit_dp(c, 2.0f), MenuKit_dp(c, 10.0f)));
}

/* parcial: 1 TODO */
TextView * MenuKit_label(Context * c, const char * text, float sp, int32_t color, bool bold) {
    TextView * t;
    if (bold) {
        {
        OutlineText * o = OutlineText_new(c);
        (t = o);
        TextView_setTypeface(t, MenuKit_titleFont());
        J2C_TODO("API externa sem esse metodo", "TextView.setLetterSpacing");
        }
    } else {
        {
        (t = TextView_new(c));
        TextView_setShadowLayer(t, MenuKit_dp(c, 3), 0, MenuKit_dp(c, 1), 0xFF000000);
        }
    }
    TextView_setText(t, text);
    TextView_setTextSizeUnit(t, 2, sp * MK_SCALE);
    TextView_setTextColor(t, color);
    View_setFocusable(t, false);
    return t;
}

/* completo: 0 TODO */
TextView * MenuKit_button(Context * c, const char * text, Runnable * onClick, const char * sprite, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, int32_t textColor) {
    TextView * t = MenuKit_label(c, Str_toUpper(text), 15, textColor, true);
    TextView_setGravity(t, Gravity_CENTER);
    TextView_setMinHeight(t, MenuKit_dp(c, 48));
    View_setPadding(t, MenuKit_dp(c, 34), MenuKit_dp(c, 8), MenuKit_dp(c, 34), MenuKit_dp(c, 8));
    Drawable * skin = MenuSkin_button(c, sprite);
    View_setBackground(t, ((skin != NULL) ? skin : MenuKit_slantPressable(c, topN, botN, topP, botP, stroke, 1.5f, 14.0f)));
    View_setClickable(t, true);
    View_setOnClickListener(t, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon5_new(onClick)));
    return t;
}

/* completo: 0 TODO */
TextView * MenuKit_pill(Context * c, const char * text, Runnable * onClick) {
    return MenuKit_button(c, text, onClick, "bar_dark", 0xFF2D8FD0, 0xFF0B3A66, 0xFF55B6F0, 0xFF14548C, MenuKit_BLUE, MenuKit_GOLD);
}

/* completo: 0 TODO */
TextView * MenuKit_primary(Context * c, const char * text, Runnable * onClick) {
    return MenuKit_button(c, text, onClick, "btn_green", 0xFF6BE03A, 0xFF16851A, 0xFF9CF26A, 0xFF22A52A, 0xFFB6FF8A, MenuKit_GOLD);
}

/* parcial: 1 TODO */
View * MenuKit_arrowButton(Context * c, bool right, Runnable * onClick) {
    FrameLayout * f = FrameLayout_new();
    View_setClickable(f, true);
    View_setFocusable(f, false);
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setContentDescription");
    ViewGroup_addView(f, Chevron_new(c, right), LayoutParams_newA(MenuKit_dp(c, 72), MenuKit_dp(c, 72)));
    View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon6_new(onClick)));
    return f;
}

/* completo: 0 TODO */
void MenuKit_pop(View * v) {
    j2c_virt_cancel_0((void *)(View_animate(v)));
    ViewAnim_start(ViewAnim_withEndAction(ViewAnim_setDuration(ViewAnim_scaleY(ViewAnim_scaleX(View_animate(v), 1.07f), 1.07f), 80), (Task)j2c_tramp_Task_run_0, (void *)(MenuKit_anon7_new(v))));
}

/* parcial: 1 TODO */
void MenuKit_slideIn(View * v, int32_t fromDp) {
    View_setTranslationX(v, (-MenuKit_dp(J2C_TODO("API externa sem esse metodo", "View.getContext"), fromDp)));
    View_setAlpha(v, 0.0f);
    ViewAnim_start(ViewAnim_setInterpolator(ViewAnim_setDuration(ViewAnim_alpha(ViewAnim_translationX(View_animate(v), 0.0f), 1.0f), 280), DecelerateInterpolator_new(1.0f)));
}

/* completo: 0 TODO */
void MenuKit_sfx(Context * c, const char * name) {
    MenuKit_playSound(c, name);
}

/* completo: 0 TODO */
View * MenuKit_backChip(Context * c, Runnable * onBack) {
    FrameLayout * f = FrameLayout_new();
    View_setBackground(f, MenuKit_plate(c, 0xFF59D0F2, 0xFF1A7FB0, MenuKit_BLUE, 12.0f));
    View * arrow = MenuKit_anon8_new();
    ViewGroup_addView(f, arrow, LayoutParams_newG(MenuKit_dp(c, 50), MenuKit_dp(c, 34), Gravity_CENTER));
    View_setClickable(f, (onBack != NULL));
    if ((onBack != NULL)) {
        {
        View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon9_new(onBack)));
        }
    }
    return f;
}

/* parcial: 1 TODO */
View * MenuKit_banner__0(Context * c, const char * kicker, const char * title, Runnable * onBack) {
    LinearLayout * bar = LinearLayout_new(c);
    LinearLayout_setOrientation(bar, 0);
    LinearLayout_setGravity(bar, Gravity_CENTER_VERTICAL);
    View_setBackground(bar, MenuKit_skinned(c, "bar_blue", MenuKit_plate(c, 0xFF1D86B8, 0xFF0A3558, MenuKit_BLUE, 12.0f)));
    View_setPadding(bar, MenuKit_dp(c, 34), MenuKit_dp(c, 4), MenuKit_dp(c, 38), MenuKit_dp(c, 6));
    TextView * t = MenuKit_label(c, Str_toUpper(title), 22, MenuKit_GOLD, true);
    ViewGroup_addView(bar, t, LayoutParams_newW(0, -2, 1.0f));
    TextView * k = MenuKit_label(c, Str_toUpper(kicker), 18, 4294967295, true);
    ViewGroup_addView(bar, k, NULL);
    J2C_TODO("API externa sem esse metodo", "LinearLayout.setMinimumHeight");
    MenuKit_slideIn(bar, 280);
    return bar;
}

/* completo: 0 TODO */
View * MenuKit_banner__1(Context * c, const char * kicker, const char * title) {
    return MenuKit_banner__0(c, kicker, title, NULL);
}

/* parcial: 1 TODO */
View * MenuKit_stepBar(Context * c, const char * * steps, int32_t current) {
    if (((steps == NULL) || (J2C_ALEN(steps) < 2))) {
        return NULL;
    }
    LinearLayout * row = LinearLayout_new(c);
    LinearLayout_setOrientation(row, 0);
    for (int32_t i = 0; (i < J2C_ALEN(steps)); (i++)) {
        {
        LinearLayout * chip = LinearLayout_new(c);
        LinearLayout_setOrientation(chip, 0);
        LinearLayout_setGravity(chip, Gravity_CENTER_VERTICAL);
        Drawable * bg;
        int32_t textColor;
        if ((i == current)) {
            {
            (bg = MenuKit_skinned(c, "btn_green", MenuKit_plate(c, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 8.0f)));
            (textColor = MenuKit_GOLD);
            }
        } else if ((i < current)) {
            {
            (bg = MenuKit_skinned(c, "chip_blue", MenuKit_plate(c, 0xFF2D8FD0, 0xFF0B3A66, MenuKit_BLUE, 8.0f)));
            (textColor = 4294967295);
            }
        } else {
            {
            (bg = MenuKit_skinned(c, "plate_grey", MenuKit_slant(c, 0xAA27506E, 0xAA0E2A40, 0x884FE3FF, 1.0f, 8.0f)));
            (textColor = 0x99FFFFFF);
            }
        }
        View_setBackground(chip, bg);
        View_setPadding(chip, MenuKit_dp(c, 22), MenuKit_dp(c, 2), MenuKit_dp(c, 24), MenuKit_dp(c, 2));
        J2C_TODO("API externa sem esse metodo", "LinearLayout.setMinimumHeight");
        Bitmap * digit = (((i + 1) <= 9) ? MenuSkin_bitmap(c, J2C_concat("digit_", Str_valueOfI((int32_t)((i + 1))))) : NULL);
        if ((digit != NULL)) {
            {
            ImageView * iv = ImageView_new();
            ImageView_setImageBitmap(iv, digit);
            View_setAlpha(iv, ((i > current) ? 0.55f : 1.0f));
            int32_t hh = MenuKit_dp(c, 20);
            ViewGroup_addView(chip, iv, LayoutParams_newA(((hh * Bitmap_getWidth(digit)) / Bitmap_getHeight(digit)), hh));
            }
        }
        TextView * t = MenuKit_label(c, J2C_concat(((digit != NULL) ? " " : J2C_concat(Str_valueOfI((int32_t)((i + 1))), "  ")), Str_toUpper(steps[i])), 12, textColor, true);
        J2C_UNUSED(t);
        ViewGroup_addView(chip, t, NULL);
        LayoutParams * lp = LayoutParams_newA(-2, -2);
        (lp->mr = MenuKit_dp(c, 2));
        ViewGroup_addView(row, chip, lp);
        }
    }
    return row;
}

/* completo: 0 TODO */
FxView * MenuKit_addFx__0(Context * c, FrameLayout * root) {
    return MenuKit_addFx__1(c, root, false);
}

/* FxView (grade animada): no port e a imagem da grade parada. Sem "solid" fica so por cima de uma imagem, entao nao desenha nada. */
/* FxView (grade animada): no port e a imagem da grade parada. Sem "solid" fica so por cima de uma imagem, entao nao desenha nada. */
FxView * MenuKit_addFx__1(Context * c, FrameLayout * root, bool solid) {
    View * fx = ImageView_new();
    if (solid) {
        Bitmap * grid = MenuSkin_bitmap(c, "bg_grid");
        ImageView_setScaleType(fx, ImageView_CENTER_CROP);
        ImageView_setImageDrawable(fx, grid ? BitmapDrawable_new(grid) : GradientDrawable_vertical(0xFF0C8F0C, 0xFF065206));
    }
    ViewGroup_addView(root, fx, LayoutParams_newA(-1, -1));
    return (FxView *)fx;
}

void MenuKit__clinit(void) {
    MenuKit_ACCENT = 0xFFFFD84D;
    MenuKit_BLUE = 0xFF4FE3FF;
    MenuKit_GOLD = 0xFFFFD84D;
    MenuKit_GREEN = 0xFF39FF14;
    MenuKit_NAVY = 0xFF0B2F4A;
    MenuKit_PANEL = 0xEE0B2F4A;
    MenuKit_IMAGE_EXT = J2C_ARRLIT(const char *, 4, ".png", ".jpg", ".jpeg", ".webp");
    MenuKit_SILVER = 0xFFE3EAF0;
}

