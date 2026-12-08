GradientDrawable * MenuKit_shape(int32_t color, float radiusPx) {
    GradientDrawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, color);
    GradientDrawable_setCornerRadius(g, radiusPx);
    return g;
}
