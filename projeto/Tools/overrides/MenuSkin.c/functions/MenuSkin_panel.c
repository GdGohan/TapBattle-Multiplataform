Drawable * MenuSkin_panel(Context * c, const char * name, float scale) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return b ? SliceDrawable_new(b, ms_caps(name), scale) : NULL;
}
