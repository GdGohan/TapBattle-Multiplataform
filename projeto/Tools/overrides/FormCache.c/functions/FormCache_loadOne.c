void FormCache_loadOne(GlobalWork * gw, TCBManajer * t, int32_t slot, Form * form) {
    const char * k = FormCache_key(slot, form->ch, form->sub);
    if (J2CMap_has(FormCache_map, ((const void *)(k)))) {
        return;
    }
    GameData * gd = TCBManajer_initGameData__1(t, gw, form->ch, form->sub, slot);
    if (((gd != NULL) && (GameData_getData(gd, 0) != NULL))) {
        J2CMap_putK(FormCache_map, ((const void *)((void *)(J2C_strkeep(k)))), (void *)((void *)(gd)), J2C_K_STR);
    } else {
        LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("FormCache: falhou ao carregar forma ", Form_toString(form)), " (slot "), Str_valueOfI((int32_t)(slot))), ")"));
    }
}
