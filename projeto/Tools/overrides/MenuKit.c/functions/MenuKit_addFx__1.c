/* FxView (grade animada): no port e a imagem da grade parada. Sem "solid" fica so por cima de uma imagem, entao nao desenha nada. */
FxView * MenuKit_addFx__1(Context * c, FrameLayout * root, bool solid) {
    View * fx = ImageView_new();
    if (solid) {
        Bitmap * grid = MenuSkin_bitmap(c, "bg_grid");
        ImageView_setScaleType(fx, ImageView_CENTER_CROP);
        ImageView_setImageDrawable(fx, grid ? BitmapDrawable_new(grid) : GradientDrawable_vertical(0xFF0C8F0C, 0xFF065206));
    }
    ViewGroup_addView(root, fx, LayoutParams_newA(-1, -1));
    return (FxView *)fx;
}
