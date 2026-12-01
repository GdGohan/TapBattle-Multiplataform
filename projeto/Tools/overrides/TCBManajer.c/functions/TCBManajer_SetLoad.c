void TCBManajer_SetLoad(TCBManajer *self, GlobalWork * var1, bool var2) {
    /* J2C_REVIEW: try/catch aproximado */
    (TCBManajer_LoadData[0] = 0);
    (TCBManajer_LoadData[30] = 0);
    (TCBManajer_LoadData[29] = 0);
    int32_t var3;
    for ((var3 = 0); (var3 < 33); (++var3)) {
        {
        (TCBManajer_Create[var3] = (-1));
        if ((self->ChrGameData[var3] == NULL)) {
            {
            (self->ChrGameData[var3] = PrivGameData_newGameDataInstance());
            }
        }
        if ((TCBManajer_LoadData[var3] != (-1))) {
            {
            int32_t var4 = (self->IDList[var3] + TCBManajer_LoadData[var3]);
            if ((TCBManajer_CreatedAct[var3] != var4)) {
                {
                GameData_Dispose(self->ChrGameData[var3], var1);
                (TCBManajer_CreatedAct[var3] = var4);
                (TCBManajer_Create[var3] = var4);
                }
            }
            }
        } else if ((TCBManajer_CreatedAct[var3] != (-1))) {
            {
            GameData_Dispose(self->ChrGameData[var3], var1);
            (TCBManajer_CreatedAct[var3] = (-1));
            (TCBManajer_LoadFilter[var3] = 0);
            }
        }
        (self->ChrGameData[var3]->id = var3);
        }
    }
    (TCBManajer_iLoadingType = 0);
    if (var2) {
        {
        (TCBManajer_iLoadingType = 31);
        (TCBManajer_bDLError = false);
        for ((var3 = 0); (var3 < 31); (++var3)) {
            {
            (self->ChrSoundCount[var3] = 0);
            if ((TCBManajer_Create[var3] == (-1))) {
                {
                (TCBManajer_LoadFilter[var3] = 0);
                }
            } else {
                {
                const char * var5 = TCBManajer_GetResName2__1(self, var1, self->IDList[var3], TCBManajer_LoadData[var3], var3);
                if (((!Str_isEmpty(TCBManajer_slotpath)) || (!Str_isEmpty(TCBManajer_slotprefix)))) {
                    {
                    bool slotCheck = TCBManajer_CheckSlot(self, var1, var5);
                    if ((!slotCheck)) {
                        (var5 = Str_replace(Str_replace(var5, TCBManajer_slotpath, ""), TCBManajer_slotprefix, ""));
                    }
                    }
                }
                if ((!GameData_Init__1(self->ChrGameData[var3], var1, var5, 2, TCBManajer_LoadFilter[var3]))) {
                    {
                    Log_ef("SetLoad", "falhou slot %d: %s (heap usado %d KB)", var3, var5 ? var5 : "(null)", (int)(ap_plat_heap_used() >> 10));
                    (TCBManajer_bDLError = true);
                    }
                } else {
                    Log_if("SetLoad", "slot %d: %s (heap usado %d KB)", var3, var5 ? var5 : "(null)", (int)(ap_plat_heap_used() >> 10));
                }
                (TCBManajer_LoadFilter[var3] = 0);
                }
            }
            }
        }
        TCBManajer_SoundLoad(self, var1);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
