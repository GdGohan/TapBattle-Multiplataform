/* j2c v4: MenuSkin */
#include "j2c_all.h"
/* Margens fixas dos sprites (CAPS do MenuSkin.java): esquerda, topo, direita, base. */
static const int *ms_caps(const char *n) {
    static const struct { const char *n; int c[4]; } T[] = {
        {"panel", {16, 16, 16, 16}}, {"plate_big", {26, 26, 26, 26}}, {"chip_blue", {26, 0, 26, 0}}, {"plate_cyan", {26, 0, 26, 0}}, {"bar_blue", {26, 0, 26, 0}},
        {"bar_cyan", {26, 0, 26, 0}}, {"bar_dark", {20, 0, 20, 0}}, {"btn_green", {20, 0, 20, 0}}, {"bar_slim", {16, 0, 16, 0}}, {"plate_grey", {16, 0, 16, 0}},
        {"plate_outline", {18, 0, 18, 0}}, {"bar_teal", {16, 0, 16, 0}} };
    for (size_t i = 0; i < sizeof T / sizeof *T; i++) if (!strcmp(T[i].n, n)) return T[i].c;
    return NULL;
}

J2CMap * MenuSkin_CACHE;
Bitmap * MenuSkin_MISSING;
J2CMap * MenuSkin_CAPS;
void MenuSkin___init(MenuSkin *self) {
    if (!self) return;
}

MenuSkin *MenuSkin_new(void) {
    MenuSkin *self = (MenuSkin *)J2C_OBJECT_CALLOC(1, sizeof(MenuSkin));
    if (!self) return NULL;
    self->__cls = MenuSkin_CLSID;
    MenuSkin___init(self);
    return self;
}

/* completo: 0 TODO */
Bitmap * MenuSkin_bitmap(Context * c, const char * name) {
    Bitmap * b = ((Bitmap *)(J2CMap_get(MenuSkin_CACHE, ((const void *)(name)))));
    if ((b == NULL)) {
        {
        (b = MenuSkin_load(c, name));
        J2CMap_putK(MenuSkin_CACHE, ((const void *)((void *)(J2C_strkeep(name)))), (void *)((void *)(((b == NULL) ? MenuSkin_MISSING : b))), J2C_K_STR);
        }
    }
    return ((b == MenuSkin_MISSING) ? NULL : b);
}

/* No Android os sprites vem de assets/menu; nos ports eles ficam em files/menu. */
Bitmap * MenuSkin_load(Context * c, const char * name) {
    File * f = AndroidData_getFile(c, J2C_concat(J2C_concat("Config/menu/", name), ".png"));
    if (!File_isFile(f)) { f = AndroidData_getFile(c, J2C_concat(J2C_concat("menu/", name), ".png")); }
    return File_isFile(f) ? BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL) : NULL;
}

/* completo: 0 TODO */
bool MenuSkin_has(Context * c, const char * name) {
    return (MenuSkin_bitmap(c, name) != NULL);
}

/* completo: 0 TODO */
Drawable * MenuSkin_bar(Context * c, const char * name) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return b ? SliceDrawable_new(b, ms_caps(name), 0.0f) : NULL;
}

/* completo: 0 TODO */
Drawable * MenuSkin_panel(Context * c, const char * name, float scale) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return b ? SliceDrawable_new(b, ms_caps(name), scale) : NULL;
}

/* parcial: 2 TODO */
Drawable * MenuSkin_button(Context * c, const char * name) {
    return MenuSkin_bar(c, name);
}

/* static {} do Java: o j2c perdia os CAPS.put(...) */
void MenuSkin__clinit(void) {
    MenuSkin_CACHE = J2CMap_new();
    MenuSkin_MISSING = Bitmap_createBitmap(1, 1, Bitmap_Config_ALPHA_8);
    MenuSkin_CAPS = J2CMap_new();
    J2CMap_put(MenuSkin_CAPS, "panel", J2C_ARRLIT(int32_t, 4, 16, 16, 16, 16));
    J2CMap_put(MenuSkin_CAPS, "plate_big", J2C_ARRLIT(int32_t, 4, 26, 26, 26, 26));
    J2CMap_put(MenuSkin_CAPS, "chip_blue", J2C_ARRLIT(int32_t, 4, 26, 0, 26, 0));
    J2CMap_put(MenuSkin_CAPS, "plate_cyan", J2C_ARRLIT(int32_t, 4, 26, 0, 26, 0));
    J2CMap_put(MenuSkin_CAPS, "bar_blue", J2C_ARRLIT(int32_t, 4, 26, 0, 26, 0));
    J2CMap_put(MenuSkin_CAPS, "bar_cyan", J2C_ARRLIT(int32_t, 4, 26, 0, 26, 0));
    J2CMap_put(MenuSkin_CAPS, "bar_dark", J2C_ARRLIT(int32_t, 4, 20, 0, 20, 0));
    J2CMap_put(MenuSkin_CAPS, "btn_green", J2C_ARRLIT(int32_t, 4, 20, 0, 20, 0));
    J2CMap_put(MenuSkin_CAPS, "bar_slim", J2C_ARRLIT(int32_t, 4, 16, 0, 16, 0));
    J2CMap_put(MenuSkin_CAPS, "plate_grey", J2C_ARRLIT(int32_t, 4, 16, 0, 16, 0));
    J2CMap_put(MenuSkin_CAPS, "plate_outline", J2C_ARRLIT(int32_t, 4, 18, 0, 18, 0));
    J2CMap_put(MenuSkin_CAPS, "bar_teal", J2C_ARRLIT(int32_t, 4, 16, 0, 16, 0));
}

