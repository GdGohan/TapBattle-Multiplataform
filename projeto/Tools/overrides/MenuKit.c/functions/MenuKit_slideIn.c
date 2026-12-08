void MenuKit_slideIn(View * v, int32_t fromDp) {
    View_setTranslationX(v, (-MenuKit_dp(J2C_TODO("API externa sem esse metodo", "View.getContext"), fromDp)));
    View_setAlpha(v, 0.0f);
    ViewAnim_start(ViewAnim_setInterpolator(ViewAnim_setDuration(ViewAnim_alpha(ViewAnim_translationX(View_animate(v), 0.0f), 1.0f), 280), DecelerateInterpolator_new(1.0f)));
}
