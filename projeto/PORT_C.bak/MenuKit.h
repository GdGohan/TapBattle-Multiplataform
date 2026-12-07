/* j2c v4: MenuKit (de MenuKit.java) */
#ifndef J2C_MENUKIT_H
#define J2C_MENUKIT_H

typedef struct MenuKit {
    int32_t __cls;
} MenuKit;

extern int32_t MenuKit_ACCENT;
extern int32_t MenuKit_BLUE;
extern int32_t MenuKit_GOLD;
extern int32_t MenuKit_GREEN;
extern int32_t MenuKit_NAVY;
extern int32_t MenuKit_PANEL;
extern Handler * MenuKit_uiHandler;
extern const char * * MenuKit_IMAGE_EXT;
extern Typeface * MenuKit_titleFace;
extern int32_t MenuKit_SILVER;

void MenuKit___init(MenuKit *self);
MenuKit *MenuKit_new(void);
Handler * MenuKit_ui(void);
void MenuKit_runOnUi(Runnable * r);
const char * MenuKit_tr(const char * en, const char * pt);
int32_t MenuKit_dp(Context * c, float v);
Entry * MenuKit_parseEntry(const char * line, const char * tag);
J2CList * MenuKit_readEntries(File * file, const char * tag);
void MenuKit_playSound(Context * ctx, const char * fileName);
bool MenuKit_isImage(const char * name);
const char * MenuKit_baseName(const char * name);
int32_t MenuKit_naturalCompare(const char * a, const char * b);
J2CList * MenuKit_listImages(File * dir);
File * MenuKit_findImage(File * dir, const char * base);
Bitmap * MenuKit_decodeSampled(File * f, int32_t reqW, int32_t reqH);
Activity * MenuKit_activityOf(Context * c);
Typeface * MenuKit_titleFont(void);
GradientDrawable * MenuKit_shape(int32_t color, float radiusPx);
Drawable * MenuKit_pressable(int32_t normal, int32_t pressed, float radiusPx);
Drawable * MenuKit_skinned(Context * c, const char * name, Drawable * fallback);
Drawable * MenuKit_slant(Context * c, int32_t top, int32_t bottom, int32_t stroke, float strokeDp, float skewDp);
Drawable * MenuKit_plate(Context * c, int32_t top, int32_t bottom, int32_t stroke, float skewDp);
Drawable * MenuKit_slantPressable(Context * c, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, float strokeDp, float skewDp);
Drawable * MenuKit_panelBackground(Context * c);
TextView * MenuKit_label(Context * c, const char * text, float sp, int32_t color, bool bold);
TextView * MenuKit_button(Context * c, const char * text, Runnable * onClick, const char * sprite, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, int32_t textColor);
TextView * MenuKit_pill(Context * c, const char * text, Runnable * onClick);
TextView * MenuKit_primary(Context * c, const char * text, Runnable * onClick);
View * MenuKit_arrowButton(Context * c, bool right, Runnable * onClick);
void MenuKit_pop(View * v);
void MenuKit_slideIn(View * v, int32_t fromDp);
void MenuKit_sfx(Context * c, const char * name);
View * MenuKit_backChip(Context * c, Runnable * onBack);
View * MenuKit_banner__0(Context * c, const char * kicker, const char * title, Runnable * onBack);
View * MenuKit_banner__1(Context * c, const char * kicker, const char * title);
View * MenuKit_stepBar(Context * c, const char * * steps, int32_t current);
FxView * MenuKit_addFx__0(Context * c, FrameLayout * root);
FxView * MenuKit_addFx__1(Context * c, FrameLayout * root, bool solid);
void MenuKit__clinit(void);
#endif
