/* j2c v4: MenuSkin (de MenuSkin.java) */
#ifndef J2C_MENUSKIN_H
#define J2C_MENUSKIN_H

typedef struct MenuSkin {
    int32_t __cls;
} MenuSkin;

extern J2CMap * MenuSkin_CACHE;
extern Bitmap * MenuSkin_MISSING;
extern J2CMap * MenuSkin_CAPS;

void MenuSkin___init(MenuSkin *self);
MenuSkin *MenuSkin_new(void);
Bitmap * MenuSkin_bitmap(Context * c, const char * name);
Bitmap * MenuSkin_load(Context * c, const char * name);
bool MenuSkin_has(Context * c, const char * name);
Drawable * MenuSkin_bar(Context * c, const char * name);
Drawable * MenuSkin_panel(Context * c, const char * name, float scale);
Drawable * MenuSkin_button(Context * c, const char * name);
void MenuSkin__clinit(void);
#endif
