TextView * MenuKit_label(Context * c, const char * text, float sp, int32_t color, bool bold) {
    TextView * t;
    if (bold) {
        {
        OutlineText * o = OutlineText_new(c);
        (t = o);
        TextView_setTypeface(t, MenuKit_titleFont());
        J2C_TODO("API externa sem esse metodo", "TextView.setLetterSpacing");
        }
    } else {
        {
        (t = TextView_new(c));
        TextView_setShadowLayer(t, MenuKit_dp(c, 3), 0, MenuKit_dp(c, 1), 0xFF000000);
        }
    }
    TextView_setText(t, text);
    TextView_setTextSizeUnit(t, 2, sp * MK_SCALE);
    TextView_setTextColor(t, color);
    View_setFocusable(t, false);
    return t;
}
