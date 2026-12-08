void TCBManajer_badObject(TCBManajer *self, ObjReq * o, const char * why) {
    if (((self->badObjLogs++) < 20)) {
        {
        const char * extra = "";
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        GameData * gd = (((o->acttype >= 0) && (o->acttype < J2C_ALEN(self->ChrGameData))) ? self->ChrGameData[o->acttype] : NULL);
        int8_t * d3 = ((gd != NULL) ? GameData_getData(gd, 3) : NULL);
        J2CSB * sb = J2CSB_new();
        if ((d3 != NULL)) {
            {
            for (int32_t k = 0; (((k < 8) && ((o->apt + k) < J2C_ALEN(d3))) && ((o->apt + k) >= 0)); (k++)) {
                J2CSB_appendC(J2CSB_appendI(sb, (d3[(o->apt + k)] & 255)), ',');
            }
            }
        }
        (extra = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(" nome=", ((gd != NULL) ? gd->NAME : "null")), " gdId="), Str_valueOfI((int32_t)(((gd != NULL) ? gd->id : (-1))))), " load[acttype]="), Str_valueOfI((int32_t)(TCBManajer_LoadData[o->acttype]))), " bytes@apt="), ((const char *)(sb))));
        LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("objeto inválido (", why), "): acttype="), Str_valueOfI((int32_t)(o->acttype))), " ano="), Str_valueOfI((int32_t)(o->ano))), " apt="), Str_valueOfI((int32_t)(o->apt))), " pat="), Str_valueOfI((int32_t)(o->pat))), " mpt="), Str_valueOfI((int32_t)(o->mpt))), " img="), Str_valueOfI((int32_t)(o->img))), " parent="), Str_valueOfB((bool)((o->parent != NULL)))), " md="), Str_valueOfI((int32_t)(((TCBManajer_tcbNow != NULL) ? TCBManajer_tcbNow->md : (-1))))), " char="), Str_valueOfI((int32_t)(TCBManajer_LoadData[3]))), "/"), Str_valueOfI((int32_t)(TCBManajer_LoadData[4]))), " criador="), o->dbg), extra));
        }
    }
    (o->apt = 0);
    (o->img = (-1));
    (o->iHitNum = 0);
}
