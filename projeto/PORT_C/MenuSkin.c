/* j2c v4: MenuSkin */
#include "j2c_all.h"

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

/* completo: 0 TODO */
Bitmap * MenuSkin_load(Context * c, const char * name) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * f = AndroidData_getFile(c, J2C_concat(J2C_concat("Config/menu/", name), ".png"));
    if (File_isFile(f)) {
        return BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            InputStream * in = AssetManager_openIS(Context_getAssets(c), J2C_concat(J2C_concat("menu/", name), ".png"));
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Bitmap * j2c_return_2 = BitmapFactory_decodeStream(in, NULL);
            InputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            InputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
bool MenuSkin_has(Context * c, const char * name) {
    return (MenuSkin_bitmap(c, name) != NULL);
}

/* completo: 0 TODO */
Drawable * MenuSkin_bar(Context * c, const char * name) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return ((b == NULL) ? NULL : Slice_new(b, ((int32_t *)(J2CMap_get(MenuSkin_CAPS, ((const void *)(name))))), 0.0f, NULL));
}

/* completo: 0 TODO */
Drawable * MenuSkin_panel(Context * c, const char * name, float scale) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return ((b == NULL) ? NULL : Slice_new(b, ((int32_t *)(J2CMap_get(MenuSkin_CAPS, ((const void *)(name))))), scale, NULL));
}

/* parcial: 2 TODO */
Drawable * MenuSkin_button(Context * c, const char * name) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    if ((b == NULL)) {
        return NULL;
    }
    int32_t * caps = ((int32_t *)(J2CMap_get(MenuSkin_CAPS, ((const void *)(name)))));
    StateListDrawable * s = StateListDrawable_new();
    StateListDrawable_addState(s, J2C_ARRLIT(int32_t, 1, J2C_TODO("campo de objeto sem tipo", "state_pressed")), Slice_new(b, caps, 0.0f, LightingColorFilter_new(0xFFFFFFFF, 0x00404040)));
    StateListDrawable_addState(s, J2C_ARRLIT(int32_t, 0, 0), Slice_new(b, caps, 0.0f, NULL));
    return s;
}

void MenuSkin__clinit(void) {
    MenuSkin_CACHE = J2CMap_new();
    MenuSkin_MISSING = Bitmap_createBitmap(1, 1, Bitmap_Config_ALPHA_8);
    MenuSkin_CAPS = J2CMap_new();
}

