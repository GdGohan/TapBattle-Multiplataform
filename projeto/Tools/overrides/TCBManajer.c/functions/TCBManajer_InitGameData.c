bool TCBManajer_InitGameData(TCBManajer *self, GlobalWork * var1) {
    if ((self->pGameData != NULL)) {
        {
        GameData_Dispose(self->pGameData, var1);
        (self->pGameData = NULL);
        }
    }
    (self->pGameData = PrivGameData_newGameDataInstance());
    if ((Utility_Dump() && (!AndroidData_privatem))) {
        {
        Compiler * compGD = Compiler_new();
        (self->pGameData = Compiler_loadSpecial(compGD, var1, "gamedata", 3, 0));
        if ((self->pGameData == NULL)) {
            LogUtil_log("InitGameData: dump de gamedata falhou; usando PAC original");
            (self->pGameData = PrivGameData_newGameDataInstance());
            int8_t * gdRaw = j2c_virt_GetResData2_3((void *)(self), var1, 14, 0);
            j2c_virt_Init_4_GlobalWork_byteArr_int_int((void *)(self->pGameData), var1, gdRaw, 3, 0);
            if ((!self->pGameData->keepsSource)) {
                Utility_freeArray(gdRaw);
            }
        }
        }
    } else {
        {
        int8_t * gdRaw = j2c_virt_GetResData2_3((void *)(self), var1, 14, 0);
        j2c_virt_Init_4_GlobalWork_byteArr_int_int((void *)(self->pGameData), var1, gdRaw, 3, 0);
        if ((!self->pGameData->keepsSource)) {
            Utility_freeArray(gdRaw);
        }
        }
    }
    if ((self->pTextData != NULL)) {
        {
        GameData_Dispose(self->pTextData, var1);
        (self->pTextData = NULL);
        }
    }
    (self->pTextData = PrivGameData_newGameDataInstance());
    if ((Utility_Dump() && (!AndroidData_privatem))) {
        {
        Compiler * compText = Compiler_new();
        (self->pTextData = Compiler_loadSpecial(compText, var1, "text00", 3, 0));
        if ((self->pTextData == NULL)) {
            LogUtil_log("InitGameData: dump de text00 falhou; usando PAC original");
            (self->pTextData = PrivGameData_newGameDataInstance());
            int8_t * txRaw = j2c_virt_GetResData2_3((void *)(self), var1, 15, 0);
            j2c_virt_Init_4_GlobalWork_byteArr_int_int((void *)(self->pTextData), var1, txRaw, 3, 0);
            if ((!self->pTextData->keepsSource)) {
                Utility_freeArray(txRaw);
            }
        }
        }
    } else {
        {
        int8_t * txRaw = j2c_virt_GetResData2_3((void *)(self), var1, 15, 0);
        j2c_virt_Init_4_GlobalWork_byteArr_int_int((void *)(self->pTextData), var1, txRaw, 3, 0);
        if ((!self->pTextData->keepsSource)) {
            Utility_freeArray(txRaw);
        }
        }
    }
    return true;
}
