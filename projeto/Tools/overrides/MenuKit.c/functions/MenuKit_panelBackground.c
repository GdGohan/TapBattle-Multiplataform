Drawable * MenuKit_panelBackground(Context * c) {
    Drawable * d = MenuSkin_panel(c, "panel", (MenuKit_dp(c, 1.0f) * 0.9f));
    return ((d != NULL) ? d : mk_grad(0xF0176B91, 0xF00A2C45, MenuKit_BLUE, MenuKit_dp(c, 2.0f), MenuKit_dp(c, 10.0f)));
}
