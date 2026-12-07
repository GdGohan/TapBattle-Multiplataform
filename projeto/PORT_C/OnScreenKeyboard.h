/* j2c v4: OnScreenKeyboard (de OnScreenKeyboard.java) */
#ifndef J2C_ONSCREENKEYBOARD_H
#define J2C_ONSCREENKEYBOARD_H

typedef struct OnScreenKeyboard {
    int32_t __cls;
    Context * ctx;
    const char * * hints;
    const char * * values;
    bool * numeric;
    TextView * * shown;
    LinearLayout * letters;
    int32_t active;
    bool upper;
} OnScreenKeyboard;

extern const char * OnScreenKeyboard_ROW1;
extern const char * OnScreenKeyboard_ROW2;
extern const char * OnScreenKeyboard_ROW3;
extern const char * OnScreenKeyboard_ROW4;

void OnScreenKeyboard___init(OnScreenKeyboard *self, Context * ctx, const char * * hints, const char * * initial, bool * numericOnly);
OnScreenKeyboard *OnScreenKeyboard_new(Context * ctx, const char * * hints, const char * * initial, bool * numericOnly);
const char * OnScreenKeyboard_getText(OnScreenKeyboard *self, int32_t i);
int32_t OnScreenKeyboard_dp(Context * c, float v);
GradientDrawable * OnScreenKeyboard_box(int32_t fill, int32_t stroke, int32_t radiusDp, Context * c);
View * OnScreenKeyboard_view(OnScreenKeyboard *self);
View * OnScreenKeyboard_row(OnScreenKeyboard *self, const char * chars, int32_t keyW, int32_t keyH);
View * OnScreenKeyboard_lastLetters(OnScreenKeyboard *self, int32_t keyW, int32_t keyH);
View * OnScreenKeyboard_symbols(OnScreenKeyboard *self, int32_t keyW, int32_t keyH);
View * OnScreenKeyboard_key(OnScreenKeyboard *self, const char * label, int32_t kind);
void OnScreenKeyboard_select(OnScreenKeyboard *self, int32_t i);
void OnScreenKeyboard_press(OnScreenKeyboard *self, const char * label, int32_t kind);
void OnScreenKeyboard_refresh(OnScreenKeyboard *self);
void OnScreenKeyboard__clinit(void);
#endif
