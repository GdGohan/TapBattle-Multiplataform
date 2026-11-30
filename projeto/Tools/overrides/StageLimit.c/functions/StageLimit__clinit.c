void StageLimit__clinit(void) {
    StageLimit_armed = false;
    StageLimit_all = J2CList_new();
    StageLimit_active = J2CList_new();
    StageLimit_stamp = INT64_MIN;
    StageLimit_prev = J2C_ARRLIT(int32_t, 2, (-1), (-1));
    StageLimit_maxLife = J2C_ARRLIT(int32_t, 2, 1, 1);
    StageLimit_KV = Pattern_compileFlags("([A-Za-z]+):\\s*(-?\\d+|left|right|both)", J2C_TODO("campo externo estatico", "Pattern.CASE_INSENSITIVE"));
}
