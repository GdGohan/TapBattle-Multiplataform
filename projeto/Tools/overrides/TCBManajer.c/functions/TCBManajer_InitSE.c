void TCBManajer_InitSE(TCBManajer *self, GlobalWork * var1) {
    int32_t var2;
    if ((TCBManajer_iReqSEBuf == NULL) || (var1 == NULL)) {
        return;
    }
    for ((var2 = 0); (var2 < 5); (++var2)) {
        {
        (TCBManajer_iReqSEBuf[var2] = (-1));
        }
    }
    (TCBManajer_iReqSECount = 0);
    SoundEffect_dispose(SoundEffect_getInstance());
    for ((var2 = (AndroidData_assets ? 0 : Utility_InitSENumber())); (var2 < 80); (++var2)) {
        {
        SoundEffect_load(SoundEffect_getInstance(), var1->context, J2C_concat("se_", Utility_InttoString(3, var2)));
        }
    }
    for (int32_t c = 4; (c <= 5); (c++)) {
        {
        int32_t i = Utility_firstSE(c);
        if ((i == (-1))) {
            break;
        }
        int32_t i2 = Utility_countSE(c);
        if (Utility_DebugMode2()) {
            {
            Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat("firstSE (", Str_valueOfI((int32_t)(c))), "): "), Str_valueOfI((int32_t)(i))));
            Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat("countSE (", Str_valueOfI((int32_t)(c))), "): "), Str_valueOfI((int32_t)(i2))));
            }
        }
        for ((var2 = i); (var2 < (i2 + i)); (++var2)) {
            {
            SoundEffect_load(SoundEffect_getInstance(), var1->context, J2C_concat("se_", Utility_InttoString(c, var2)));
            }
        }
        }
    }
}
