/* parcial: 1 TODO */
TextView * ExtraModes_label(Context * ctx, const char * t, float sp, int32_t color, bool bold) {
    TextView * tv = TextView_new(ctx);
    TextView_setText(tv, t);
    TextView_setTextSize(tv, sp);
    TextView_setTextColor(tv, color);
    TextView_setGravity(tv, Gravity_CENTER);
    if (bold) {
        TextView_setTypeface(tv, Typeface_DEFAULT_BOLD);
    }
    return tv;
}
