View * MenuKit_banner__0(Context * c, const char * kicker, const char * title, Runnable * onBack) {
    LinearLayout * bar = LinearLayout_new(c);
    LinearLayout_setOrientation(bar, 0);
    LinearLayout_setGravity(bar, Gravity_CENTER_VERTICAL);
    View_setBackground(bar, MenuKit_skinned(c, "bar_blue", MenuKit_plate(c, 0xFF1D86B8, 0xFF0A3558, MenuKit_BLUE, 12.0f)));
    View_setPadding(bar, MenuKit_dp(c, 34), MenuKit_dp(c, 4), MenuKit_dp(c, 38), MenuKit_dp(c, 6));
    TextView * t = MenuKit_label(c, Str_toUpper(title), 22, MenuKit_GOLD, true);
    ViewGroup_addView(bar, t, LayoutParams_newW(0, -2, 1.0f));
    TextView * k = MenuKit_label(c, Str_toUpper(kicker), 18, 4294967295, true);
    ViewGroup_addView(bar, k, NULL);
    J2C_TODO("API externa sem esse metodo", "LinearLayout.setMinimumHeight");
    MenuKit_slideIn(bar, 280);
    return bar;
}
