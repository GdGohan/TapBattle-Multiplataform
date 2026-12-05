/* Cenario sem imagem: a grade verde do jogo. */
Drawable * Carousel_fallbackDrawable(Carousel *self) {
    Bitmap * grid = MenuSkin_bitmap(self->ctx, "bg_grid");
    return grid ? BitmapDrawable_new(grid) : GradientDrawable_vertical(0xFF0C8F0C, 0xFF065206);
}
