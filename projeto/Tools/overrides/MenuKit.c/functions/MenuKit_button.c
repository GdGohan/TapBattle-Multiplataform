TextView * MenuKit_button(Context * c, const char * text, Runnable * onClick, const char * sprite, int32_t topN, int32_t botN, int32_t topP, int32_t botP, int32_t stroke, int32_t textColor) {
    TextView * t = MenuKit_label(c, Str_toUpper(text), 15, textColor, true);
    TextView_setGravity(t, Gravity_CENTER);
    TextView_setMinHeight(t, MenuKit_dp(c, 48));
    View_setPadding(t, MenuKit_dp(c, 34), MenuKit_dp(c, 8), MenuKit_dp(c, 34), MenuKit_dp(c, 8));
    Drawable * skin = MenuSkin_button(c, sprite);
    View_setBackground(t, ((skin != NULL) ? skin : MenuKit_slantPressable(c, topN, botN, topP, botP, stroke, 1.5f, 14.0f)));
    View_setClickable(t, true);
    View_setOnClickListener(t, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon5_new(onClick)));
    return t;
}
