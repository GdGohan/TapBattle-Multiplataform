int32_t ExtraModes_dp(Context * c, float v) {
    (void)c;
    return (int32_t)(v * ap_displayMetrics()->density + 0.5f);
}
