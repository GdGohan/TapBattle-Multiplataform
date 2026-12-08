int32_t MenuKit_dp(Context * c, float v) {
    return lround(TypedValue_applyDimension(1, v * MK_SCALE, ap_displayMetrics()));
}
