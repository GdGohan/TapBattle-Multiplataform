/* Drawables do menu no toolkit de UI do port: Slant (Drawable proprio com Path/Paint) e a lista de estados com int[] viram GradientDrawable/StateListDrawable nativos. */
static Drawable * mk_grad(int32_t top, int32_t bottom, int32_t stroke, float strokePx, float radiusPx) {
    Drawable * g = GradientDrawable_new();
    ColorInt cs[2] = { (ColorInt)top, (ColorInt)bottom };
    GradientDrawable_setColors(g, 0, cs, 2);
    GradientDrawable_setCornerRadius(g, radiusPx);
    if (strokePx > 0) { GradientDrawable_setStroke(g, (int)(strokePx + 0.5f), (ColorInt)stroke); }
    return g;
}
