bool PrivGameData_Init__1(PrivGameData *self, GlobalWork * var1, const char * var2, int32_t var3, int32_t var4) {
    if ((!Str_isEmpty(TCBManajer_slotprefix))) {
        {
        bool z = GameData_InitSlot(self, var1, var2, var3, var4);
        if (z) {
            return z;
        } else {
            (var2 = Str_replace(Str_replace(var2, TCBManajer_slotpath, ""), TCBManajer_slotprefix, ""));
        }
        }
    }
    if (File_exists(AndroidData_getFile(Utility_activ, J2C_concat(var2, ".pac")))) {
        return GameData_Init2(self, var1, var2, var3, var4);
    }
    bool var6 = false;
    (self->NAME = J2C_strkeep(var2));
    GameData_Dispose(self, var1);
    bool volatile var5 = var6;
    if ((var2 != NULL)) {
        {
        (var5 = var6);
        if ((Str_len(var2) > 0)) {
            {
            {
            bool var10001;
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            ByteBuffer_positionSet(PrivGameData_temporalFile, 0);
            a * var7;
            J2CSB * var8;
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            (var7 = touhouflowerstap_privData);
            (var8 = J2CSB_new());
            (var5 = var6);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((!a_readFile(var7, J2CSB_str(J2CSB_append(J2CSB_append(var8, var2), ".pac"))))) {
                {
                return var5;
                }
            }
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    (var5 = PrivGameData_Init__0(self, var1, PrivGameData_temporalFile, var3, var4));
                    bool j2c_return_3 = var5;
                    J2C_ex_pop(&j2c_tf2);
                    return j2c_return_3;
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                        void * var9 = j2c_te2;
                        (void)var9;
                        (var10001 = false);
                    }
                }
            }
            }
            J2C_BRK_1:;
            (var5 = var6);
            }
        }
        }
    }
    return var5;
}
