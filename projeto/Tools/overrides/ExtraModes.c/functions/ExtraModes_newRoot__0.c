/* parcial: 2 TODO */
FrameLayout * ExtraModes_newRoot__0(Context * ctx, const char * bgPath) {
    FrameLayout * root = FrameLayout_new();
    GradientDrawable * bg = GradientDrawable_new();
    { static const ColorInt cols[2] = { 0xFF06182B, 0xFF020812 }; GradientDrawable_setColors(bg, GradientDrawable_TOP_BOTTOM, cols, 2); }   /* degrade azul (o tradutor perdeu o int[]) */
    View_setBackground(root, bg);
    Bitmap * b = ((bgPath == NULL) ? NULL : ExtraModes_loadBitmap(bgPath));
    if ((b != NULL)) {
        {
        ImageView * iv = ImageView_new();
        ImageView_setScaleType(iv, 2);
        ImageView_setImageBitmap(iv, b);
        ViewGroup_addView(root, iv, LayoutParams_newA(-1, -1));
        }
    }
    return root;
}
