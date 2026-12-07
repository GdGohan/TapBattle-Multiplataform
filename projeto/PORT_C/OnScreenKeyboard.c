/* j2c v4: OnScreenKeyboard */
#include "j2c_all.h"

const char * OnScreenKeyboard_ROW1;
const char * OnScreenKeyboard_ROW2;
const char * OnScreenKeyboard_ROW3;
const char * OnScreenKeyboard_ROW4;
void OnScreenKeyboard___init(OnScreenKeyboard *self, Context * ctx, const char * * hints, const char * * initial, bool * numericOnly) {
    if (!self) return;
    (self->ctx = ctx);
    (self->hints = hints);
    (self->values = J2C_NEWARR(const char *, J2C_ALEN(hints)));
    for (int32_t i = 0; (i < J2C_ALEN(hints)); (i++)) {
        (self->values[i] = J2C_strkeep((((initial != NULL) && (initial[i] != NULL)) ? initial[i] : "")));
    }
    (self->numeric = numericOnly);
    (self->shown = J2C_NEWARR(TextView *, J2C_ALEN(hints)));
    (self->letters = LinearLayout_new(ctx));
    (self->active = 0);
}

OnScreenKeyboard *OnScreenKeyboard_new(Context * ctx, const char * * hints, const char * * initial, bool * numericOnly) {
    OnScreenKeyboard *self = (OnScreenKeyboard *)J2C_OBJECT_CALLOC(1, sizeof(OnScreenKeyboard));
    if (!self) return NULL;
    self->__cls = OnScreenKeyboard_CLSID;
    OnScreenKeyboard___init(self, ctx, hints, initial, numericOnly);
    return self;
}

/* completo: 0 TODO */
const char * OnScreenKeyboard_getText(OnScreenKeyboard *self, int32_t i) {
    return self->values[i];
}

/* parcial: 1 TODO */
int32_t OnScreenKeyboard_dp(Context * c, float v) {
    return ((int32_t)(((v * ap_displayMetrics()->density) + 0.5f)));
}

/* completo: 0 TODO */
GradientDrawable * OnScreenKeyboard_box(int32_t fill, int32_t stroke, int32_t radiusDp, Context * c) {
    GradientDrawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, fill);
    GradientDrawable_setStroke(g, OnScreenKeyboard_dp(c, 2), stroke);
    GradientDrawable_setCornerRadius(g, OnScreenKeyboard_dp(c, radiusDp));
    return g;
}

/* parcial: 1 TODO */
View * OnScreenKeyboard_view(OnScreenKeyboard *self) {
    DisplayMetrics * dm = ap_displayMetrics();
    int32_t total = (dm->widthPixels - OnScreenKeyboard_dp(self->ctx, 56));
    if ((total > OnScreenKeyboard_dp(self->ctx, 520))) {
        (total = OnScreenKeyboard_dp(self->ctx, 520));
    }
    int32_t keyW = (total / 10);
    int32_t keyH = J2C_minI(OnScreenKeyboard_dp(self->ctx, 40), (dm->heightPixels / 12));
    LinearLayout * col = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(col, 1);
    LinearLayout_setGravity(col, Gravity_CENTER_HORIZONTAL);
    for (int32_t i = 0; (i < J2C_ALEN(self->hints)); (i++)) {
        {
        TextView * t = TextView_new(self->ctx);
        TextView_setTextSize(t, 16);
        TextView_setTextColor(t, 4294967295);
        TextView_setGravity(t, (Gravity_LEFT | Gravity_CENTER_VERTICAL));
        View_setPadding(t, OnScreenKeyboard_dp(self->ctx, 8), 0, OnScreenKeyboard_dp(self->ctx, 8), 0);
        (self->shown[i] = t);
        int32_t idx = i;
        View_setOnClickListener(t, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnScreenKeyboard_anon1_new(self, idx)));
        ViewGroup_addView(col, t, LayoutParams_newA((keyW * 10), keyH));
        }
    }
    ViewGroup_addView(col, OnScreenKeyboard_row(self, OnScreenKeyboard_ROW1, keyW, keyH), NULL);
    LinearLayout_setOrientation(self->letters, 1);
    ViewGroup_addView(self->letters, OnScreenKeyboard_row(self, OnScreenKeyboard_ROW2, keyW, keyH), NULL);
    ViewGroup_addView(self->letters, OnScreenKeyboard_row(self, OnScreenKeyboard_ROW3, keyW, keyH), NULL);
    ViewGroup_addView(self->letters, OnScreenKeyboard_lastLetters(self, keyW, keyH), NULL);
    ViewGroup_addView(col, self->letters, NULL);
    ViewGroup_addView(col, OnScreenKeyboard_symbols(self, keyW, keyH), NULL);
    OnScreenKeyboard_refresh(self);
    return col;
}

/* completo: 0 TODO */
View * OnScreenKeyboard_row(OnScreenKeyboard *self, const char * chars, int32_t keyW, int32_t keyH) {
    LinearLayout * r = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(r, 0);
    LinearLayout_setGravity(r, Gravity_CENTER_HORIZONTAL);
    for (int32_t i = 0; (i < Str_len(chars)); (i++)) {
        {
        ViewGroup_addView(r, OnScreenKeyboard_key(self, Str_sub2(chars, i, (i + 1)), 0), LayoutParams_newA(keyW, keyH));
        }
    }
    return r;
}

/* completo: 0 TODO */
View * OnScreenKeyboard_lastLetters(OnScreenKeyboard *self, int32_t keyW, int32_t keyH) {
    LinearLayout * r = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(r, 0);
    LinearLayout_setGravity(r, Gravity_CENTER_HORIZONTAL);
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "Aa", 3), LayoutParams_newA((keyW + (keyW / 2)), keyH));
    for (int32_t i = 0; (i < Str_len(OnScreenKeyboard_ROW4)); (i++)) {
        {
        ViewGroup_addView(r, OnScreenKeyboard_key(self, Str_sub2(OnScreenKeyboard_ROW4, i, (i + 1)), 0), LayoutParams_newA(keyW, keyH));
        }
    }
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "<", 1), LayoutParams_newA((keyW + (keyW / 2)), keyH));
    return r;
}

/* completo: 0 TODO */
View * OnScreenKeyboard_symbols(OnScreenKeyboard *self, int32_t keyW, int32_t keyH) {
    LinearLayout * r = LinearLayout_new(self->ctx);
    LinearLayout_setOrientation(r, 0);
    LinearLayout_setGravity(r, Gravity_CENTER_HORIZONTAL);
    ViewGroup_addView(r, OnScreenKeyboard_key(self, ".", 0), LayoutParams_newA(keyW, keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, ":", 0), LayoutParams_newA(keyW, keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "-", 0), LayoutParams_newA(keyW, keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "/", 0), LayoutParams_newA(keyW, keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "<", 1), LayoutParams_newA((keyW * 2), keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "Clear", 2), LayoutParams_newA((keyW * 2), keyH));
    ViewGroup_addView(r, OnScreenKeyboard_key(self, "Next", 4), LayoutParams_newA((keyW * 2), keyH));
    return r;
}

/* completo: 0 TODO */
View * OnScreenKeyboard_key(OnScreenKeyboard *self, const char * label, int32_t kind) {
    LinearLayout * k = LinearLayout_new(self->ctx);
    LinearLayout_setGravity(k, Gravity_CENTER);
    View_setBackground(k, OnScreenKeyboard_box(0xFF0B2A4A, 0xFF39C6FF, 6, self->ctx));
    TextView * t = TextView_new(self->ctx);
    TextView_setText(t, label);
    TextView_setTextSize(t, 15);
    TextView_setTextColor(t, 4294967295);
    TextView_setGravity(t, Gravity_CENTER);
    ViewGroup_addView(k, t, LayoutParams_newA(-2, -2));
    View_setOnClickListener(k, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnScreenKeyboard_anon2_new(self, kind, label)));
    return k;
}

/* completo: 0 TODO */
void OnScreenKeyboard_select(OnScreenKeyboard *self, int32_t i) {
    (self->active = i);
    OnScreenKeyboard_refresh(self);
}

/* completo: 0 TODO */
void OnScreenKeyboard_press(OnScreenKeyboard *self, const char * label, int32_t kind) {
    const char * cur = self->values[self->active];
    if ((kind == 1)) {
        {
        if ((Str_len(cur) > 0)) {
            (self->values[self->active] = J2C_strkeep(Str_sub2(cur, 0, (Str_len(cur) - 1))));
        }
        }
    } else if ((kind == 2)) {
        {
        (self->values[self->active] = "");
        }
    } else if ((kind == 3)) {
        {
        (self->upper = (!self->upper));
        }
    } else if ((kind == 4)) {
        {
        (self->active = ((self->active + 1) % J2C_ALEN(self->values)));
        }
    } else {
        {
        const char * c = label;
        if (self->upper) {
            (c = Str_toUpper(c));
        }
        if ((Str_len(cur) < 64)) {
            (self->values[self->active] = J2C_strkeep(J2C_concat(cur, c)));
        }
        }
    }
    OnScreenKeyboard_refresh(self);
}

/* completo: 0 TODO */
void OnScreenKeyboard_refresh(OnScreenKeyboard *self) {
    for (int32_t i = 0; (i < J2C_ALEN(self->shown)); (i++)) {
        {
        const char * v = self->values[i];
        bool empty = (Str_len(v) == 0);
        TextView_setText(self->shown[i], (empty ? self->hints[i] : J2C_concat(v, ((i == self->active) ? "_" : ""))));
        TextView_setTextColor(self->shown[i], (empty ? 0xFF9FB6C9 : 4294967295));
        View_setBackground(self->shown[i], OnScreenKeyboard_box(0xFF102F52, ((i == self->active) ? 0xFFFFD34D : 0xFF39C6FF), 4, self->ctx));
        }
    }
    bool onlyNum = ((self->numeric != NULL) && self->numeric[self->active]);
    View_setVisibility(self->letters, (onlyNum ? 8 : 0));
}

void OnScreenKeyboard__clinit(void) {
    OnScreenKeyboard_ROW1 = "1234567890";
    OnScreenKeyboard_ROW2 = "qwertyuiop";
    OnScreenKeyboard_ROW3 = "asdfghjkl";
    OnScreenKeyboard_ROW4 = "zxcvbnm";
}

