Drawable * MenuKit_pressable(int32_t normal, int32_t pressed, float radiusPx) {
    StateListDrawable * s = StateListDrawable_new();
    StateListDrawable_addState(s, State_PRESSED, MenuKit_shape(pressed, radiusPx));
    StateListDrawable_addState(s, 0, MenuKit_shape(normal, radiusPx));
    return s;
}
