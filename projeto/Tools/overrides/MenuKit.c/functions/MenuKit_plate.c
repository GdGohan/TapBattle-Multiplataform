Drawable * MenuKit_plate(Context * c, int32_t top, int32_t bottom, int32_t stroke, float skewDp) {
    return mk_grad(top, bottom, stroke, MenuKit_dp(c, 1.5f), MenuKit_dp(c, skewDp));
}
