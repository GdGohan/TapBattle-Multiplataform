Drawable * MenuSkin_bar(Context * c, const char * name) {
    Bitmap * b = MenuSkin_bitmap(c, name);
    return b ? SliceDrawable_new(b, ms_caps(name), 0.0f) : NULL;
}
