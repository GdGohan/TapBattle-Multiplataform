Drawable * MenuKit_slant(Context * c, int32_t top, int32_t bottom, int32_t stroke, float strokeDp, float skewDp) {
    return mk_grad(top, bottom, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp));
}
