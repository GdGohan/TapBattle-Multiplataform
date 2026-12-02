Drawable * MenuKit_slantPressable(Context * c, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, float strokeDp, float skewDp) {
    StateListDrawable * s = StateListDrawable_new();
    StateListDrawable_addState(s, State_PRESSED, mk_grad(topP, botP, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp)));
    StateListDrawable_addState(s, 0, mk_grad(topN, botN, stroke, MenuKit_dp(c, strokeDp), MenuKit_dp(c, skewDp)));
    return s;
}
