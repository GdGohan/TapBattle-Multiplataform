void TCBManajer_SetBinary(TCBManajer *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    (TCBManajer_iBinarySize = 0);
    (TCBManajer_pBinaryData = NULL);
    const char * var6 = "";
    const char * var5 = NULL;
    if ((var2 == 0)) {
        {
        if ((var3 == 0)) {
            {
            return;
            }
        }
        (var5 = J2C_concat("card", Utility_InttoString(3, var3)));
        }
    } else {
        {
        (var5 = var6);
        if ((var2 == 1)) {
            {
            switch (var4) {
            case 0:
                (var5 = J2C_concat("char", Utility_InttoString(2, var3)));
                break;
            case 1:
                (var5 = J2C_concat("chardemo", Utility_InttoString(2, var3)));
                break;
            case 2:
                (var5 = J2C_concat("charf", Utility_InttoString(2, var3)));
                break;
            default:
                (var5 = var6);
            }
            }
        }
        }
    }
    if ((Str_len(var5) > 0)) {
        {
        for ((var2 = 0); (var2 < 2); (++var2)) {
            {
            {
            bool var10001;
            if ((var2 == 0)) {
                {
                /* J2C_REVIEW: try/catch aproximado */
                (TCBManajer_pBinaryData = Utility_readDataRaw(var1->context, var5));
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            } else {
                {
                /* J2C_REVIEW: try/catch aproximado */
                Context * var11 = var1->context;
                J2CSB * var7 = J2CSB_new();
                (TCBManajer_pBinaryData = Utility_readDataFile__0(var11, Str_valueOfI(var11)));
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            /* J2C_REVIEW: try/catch aproximado */
            if ((TCBManajer_pBinaryData != NULL)) {
                {
                (TCBManajer_iBinarySize = J2C_ALEN(TCBManajer_pBinaryData));
                break;
                }
            }
            continue;
            J2C_TODO("try/catch não traduzido", "Throwable");
            }
            J2C_BRK_1:;
            (TCBManajer_pBinaryData = NULL);
            }
        }
        }
    }
}
