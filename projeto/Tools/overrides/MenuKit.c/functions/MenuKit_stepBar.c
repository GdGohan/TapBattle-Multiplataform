View * MenuKit_stepBar(Context * c, const char * * steps, int32_t current) {
    if (((steps == NULL) || (J2C_ALEN(steps) < 2))) {
        return NULL;
    }
    LinearLayout * row = LinearLayout_new(c);
    LinearLayout_setOrientation(row, 0);
    for (int32_t i = 0; (i < J2C_ALEN(steps)); (i++)) {
        {
        LinearLayout * chip = LinearLayout_new(c);
        LinearLayout_setOrientation(chip, 0);
        LinearLayout_setGravity(chip, Gravity_CENTER_VERTICAL);
        Drawable * bg;
        int32_t textColor;
        if ((i == current)) {
            {
            (bg = MenuKit_skinned(c, "btn_green", MenuKit_plate(c, 0xFF6BE03A, 0xFF16851A, 0xFFB6FF8A, 8.0f)));
            (textColor = MenuKit_GOLD);
            }
        } else if ((i < current)) {
            {
            (bg = MenuKit_skinned(c, "chip_blue", MenuKit_plate(c, 0xFF2D8FD0, 0xFF0B3A66, MenuKit_BLUE, 8.0f)));
            (textColor = 4294967295);
            }
        } else {
            {
            (bg = MenuKit_skinned(c, "plate_grey", MenuKit_slant(c, 0xAA27506E, 0xAA0E2A40, 0x884FE3FF, 1.0f, 8.0f)));
            (textColor = 0x99FFFFFF);
            }
        }
        View_setBackground(chip, bg);
        View_setPadding(chip, MenuKit_dp(c, 22), MenuKit_dp(c, 2), MenuKit_dp(c, 24), MenuKit_dp(c, 2));
        J2C_TODO("API externa sem esse metodo", "LinearLayout.setMinimumHeight");
        Bitmap * digit = (((i + 1) <= 9) ? MenuSkin_bitmap(c, J2C_concat("digit_", Str_valueOfI((int32_t)((i + 1))))) : NULL);
        if ((digit != NULL)) {
            {
            ImageView * iv = ImageView_new();
            ImageView_setImageBitmap(iv, digit);
            View_setAlpha(iv, ((i > current) ? 0.55f : 1.0f));
            int32_t hh = MenuKit_dp(c, 20);
            ViewGroup_addView(chip, iv, LayoutParams_newA(((hh * Bitmap_getWidth(digit)) / Bitmap_getHeight(digit)), hh));
            }
        }
        TextView * t = MenuKit_label(c, J2C_concat(((digit != NULL) ? " " : J2C_concat(Str_valueOfI((int32_t)((i + 1))), "  ")), Str_toUpper(steps[i])), 12, textColor, true);
        J2C_UNUSED(t);
        ViewGroup_addView(chip, t, NULL);
        LayoutParams * lp = LayoutParams_newA(-2, -2);
        (lp->mr = MenuKit_dp(c, 2));
        ViewGroup_addView(row, chip, lp);
        }
    }
    return row;
}
