View * MenuKit_backChip(Context * c, Runnable * onBack) {
    FrameLayout * f = FrameLayout_new();
    View_setBackground(f, MenuKit_plate(c, 0xFF59D0F2, 0xFF1A7FB0, MenuKit_BLUE, 12.0f));
    View * arrow = MenuKit_anon8_new();
    ViewGroup_addView(f, arrow, LayoutParams_newG(MenuKit_dp(c, 50), MenuKit_dp(c, 34), Gravity_CENTER));
    View_setClickable(f, (onBack != NULL));
    if ((onBack != NULL)) {
        {
        View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MenuKit_anon9_new(onBack)));
        }
    }
    return f;
}
