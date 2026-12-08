View * MenuKit_arrowButton(Context * c, bool right, Runnable * onClick) {
    FrameLayout * f = FrameLayout_new();
    View_setClickable(f, true);
    View_setFocusable(f, false);
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setContentDescription");
    ViewGroup_addView(f, Chevron_new(c, right), LayoutParams_newA(MenuKit_dp(c, 72), MenuKit_dp(c, 72)));
    View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon6_new(onClick)));
    return f;
}
