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
