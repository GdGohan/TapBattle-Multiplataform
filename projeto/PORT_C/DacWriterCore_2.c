/* j2c v4: DacWriterCore_2 */
#include "j2c_all.h"

void DacWriterCore_2___init(DacWriterCore_2 *self, AnoInstance * * anos) {
    if (!self) return;
    (self->anos = anos);
}

DacWriterCore_2 *DacWriterCore_2_new(AnoInstance * * anos) {
    DacWriterCore_2 *self = (DacWriterCore_2 *)J2C_OBJECT_CALLOC(1, sizeof(DacWriterCore_2));
    if (!self) return NULL;
    self->__cls = DacWriterCore_2_CLSID;
    DacWriterCore_2___init(self, anos);
    return self;
}

/* completo: 0 TODO */
bool DacWriterCore_2_hitNeedsFull(HitData * h) {
    if (h->forceFull) {
        return true;
    }
    if (((h->x < (-128)) || (h->x > 127))) {
        return true;
    }
    if (((h->y < (-128)) || (h->y > 127))) {
        return true;
    }
    if (((h->w < 0) || (h->w > 255))) {
        return true;
    }
    if (((h->h < 0) || (h->h > 255))) {
        return true;
    }
    return false;
}

/* completo: 0 TODO */
int8_t * DacWriterCore_2_buildMpt(DacWriterCore_2 *self, MptInstance * mpt, int32_t anoIndex) {
    BinWriter_2 * w = BinWriter_2_new();
    int32_t flagsByte = 0;
    if (mpt->hasTime) {
        (flagsByte |= 32);
    }
    if (mpt->hasMid) {
        (flagsByte |= 1);
    }
    if (mpt->hasWact) {
        (flagsByte |= 2);
    }
    if (mpt->hasSe) {
        (flagsByte |= 8);
    }
    if (MoveData_hasAny(mpt->move)) {
        (flagsByte |= 4);
    }
    if ((!(J2CList_size(mpt->hits) == 0))) {
        (flagsByte |= 16);
    }
    if (mpt->opt->used) {
        (flagsByte |= 64);
    }
    if (mpt->raz->used) {
        (flagsByte |= 128);
    }
    BinWriter_2_writeByte(w, flagsByte);
    if (mpt->hasTime) {
        {
        int32_t tm = mpt->time;
        if (((tm >= 0) && (tm <= 127))) {
            {
            BinWriter_2_writeByte(w, tm);
            }
        } else {
            {
            if (((tm < 0) || (tm > 16383))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat("TIME outside the allowed interval (0-16383): ", Str_valueOfI((int32_t)(tm)))))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            int32_t tLow7 = (tm & 0x7F);
            int32_t tHigh7 = ((tm >> 7) & 0x7F);
            BinWriter_2_writeByte(w, (tLow7 | 0x80));
            BinWriter_2_writeByte(w, tHigh7);
            if (Utility_DebugMode2()) {
                Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("expanded time, time: ", Str_valueOfI((int32_t)(tm))), ", low: "), Str_valueOfI((int32_t)(tLow7))), ", high: "), Str_valueOfI((int32_t)(tHigh7))));
            }
            }
        }
        }
    }
    BinWriter_2_writeShortLE(w, mpt->img);
    if (mpt->hasMid) {
        {
        BinWriter_2_writeShortLE(w, mpt->midX);
        BinWriter_2_writeShortLE(w, mpt->midY);
        }
    }
    if (mpt->hasWact) {
        BinWriter_2_writeShortLE(w, mpt->wactFlag);
    }
    if (mpt->hasSe) {
        {
        if (((mpt->se >= 0) && (mpt->se <= 127))) {
            {
            BinWriter_2_writeByte(w, mpt->se);
            if (Utility_DebugMode2()) {
                Utility_showToast__1(J2C_concat("normal se: ", Str_valueOfI((int32_t)(mpt->se))));
            }
            }
        } else {
            {
            int32_t low7 = (mpt->se & 0x7F);
            int32_t high7 = ((mpt->se >> 7) & 0x7F);
            BinWriter_2_writeByte(w, (low7 | 0x80));
            BinWriter_2_writeByte(w, high7);
            if (Utility_DebugMode2()) {
                Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("expanded se, se: ", Str_valueOfI((int32_t)(mpt->se))), ", low: "), Str_valueOfI((int32_t)(low7))), ", high: "), Str_valueOfI((int32_t)(high7))));
            }
            }
        }
        }
    }
    if (MoveData_hasAny(mpt->move)) {
        {
        int32_t mv = 0;
        if (mpt->move->hasXSpeed) {
            (mv |= 1);
        }
        if (mpt->move->hasYSpeed) {
            (mv |= 2);
        }
        if (mpt->move->hasXAccel) {
            (mv |= 4);
        }
        if (mpt->move->hasYAccel) {
            (mv |= 8);
        }
        BinWriter_2_writeByte(w, mv);
        if (mpt->move->hasXSpeed) {
            BinWriter_2_writeIntLE(w, mpt->move->xSpeed);
        }
        if (mpt->move->hasYSpeed) {
            BinWriter_2_writeIntLE(w, mpt->move->ySpeed);
        }
        if (mpt->move->hasXAccel) {
            BinWriter_2_writeIntLE(w, mpt->move->xAccel);
        }
        if (mpt->move->hasYAccel) {
            BinWriter_2_writeIntLE(w, mpt->move->yAccel);
        }
        }
    }
    if ((!(J2CList_size(mpt->hits) == 0))) {
        {
        BinWriter_2_writeByte(w, J2CList_size(mpt->hits));
        int32_t id = 0;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(mpt->hits); j2c_iNone++) {
            HitData * h = (HitData *)J2CList_get(mpt->hits, j2c_iNone);
            {
            bool full = DacWriterCore_2_hitNeedsFull(h);
            int32_t f = (h->flagBase & 0x7F);
            if (full) {
                (f |= 0x80);
            }
            BinWriter_2_writeByte(w, f);
            if (full) {
                {
                BinWriter_2_writeShortLE(w, h->x);
                BinWriter_2_writeShortLE(w, h->y);
                BinWriter_2_writeShortLE(w, h->w);
                BinWriter_2_writeShortLE(w, h->h);
                }
            } else {
                {
                BinWriter_2_writeByte(w, h->x);
                BinWriter_2_writeByte(w, h->y);
                BinWriter_2_writeByte(w, h->w);
                BinWriter_2_writeByte(w, h->h);
                }
            }
            (id++);
            }
        }
        }
    }
    if (mpt->opt->used) {
        {
        BinWriter_2_writeShortLE(w, mpt->opt->flag);
        BinWriter_2_writeByte(w, mpt->opt->data[0]);
        BinWriter_2_writeByte(w, mpt->opt->data[1]);
        BinWriter_2_writeByte(w, mpt->opt->data[2]);
        BinWriter_2_writeByte(w, mpt->opt->data[3]);
        }
    }
    if (mpt->raz->used) {
        {
        BinWriter_2_writeShortLE(w, mpt->raz->rot);
        BinWriter_2_writeShortLE(w, mpt->raz->alpha);
        BinWriter_2_writeShortLE(w, mpt->raz->xzoom);
        BinWriter_2_writeShortLE(w, mpt->raz->yzoom);
        }
    }
    return BinWriter_2_toByteArray(w);
}

/* parcial: 1 TODO */
int8_t * DacWriterCore_2_buildAno(DacWriterCore_2 *self, AnoInstance * ano) {
    BinWriter * w = BinWriter_new();
    int32_t pflags = 0;
    if ((!(J2CList_size(ano->links) == 0))) {
        (pflags |= 2);
    }
    if (ano->hasPriority) {
        (pflags |= 4);
    }
    int32_t mptCount = AnoInstance_getMptCountUsed(ano);
    BinWriter_writeByte(w, pflags);
    BinWriter_writeByte(w, mptCount);
    if (ano->hasPriority) {
        BinWriter_writeByte(w, ano->priority);
    }
    if ((!(J2CList_size(ano->links) == 0))) {
        {
        BinWriter_writeByte(w, J2CList_size(ano->links));
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ano->links); j2c_iNone++) {
            Link * l = (Link *)J2CList_get(ano->links, j2c_iNone);
            {
            int32_t combined = (((Link_flag4(l) & 0xF) << 12) | (l->ano12 & 0xFFF));
            BinWriter_writeShortLE(w, l->bx);
            BinWriter_writeShortLE(w, l->by);
            BinWriter_writeShortLE(w, combined);
            }
        }
        }
    }
    int32_t tablePos = BinWriter_position(w);
    for (int32_t i = 0; (i < mptCount); (i++)) {
        BinWriter_writeShortLE(w, 0);
    }
    int32_t mptStartBase = BinWriter_position(w);
    for (int32_t i = 0; (i < mptCount); (i++)) {
        {
        MptInstance * m = ((MptInstance *)(J2CList_get(ano->mpts, i)));
        if ((!m->used)) {
            {
            BinWriter_patchShortLE(w, (tablePos + (i * 2)), 0);
            continue;
            }
        }
        int32_t startPos = BinWriter_position(w);
        int32_t ptr = (startPos - mptStartBase);
        BinWriter_patchShortLE(w, (tablePos + (i * 2)), ptr);
        BinWriter_writeBytes(w, DacWriterCore_2_buildMpt(self, m, ano->index));
        }
    }
    return BinWriter_toByteArray(w);
}

/* completo: 0 TODO */
int8_t * DacWriterCore_2_build(DacWriterCore_2 *self) {
    BinWriter_2 * w = BinWriter_2_new();
    int32_t count = J2C_ALEN(self->anos);
    BinWriter_2_writeShortLE(w, 0);
    BinWriter_2_writeShortLE(w, count);
    BinWriter_2_writeShortLE(w, 8);
    int32_t dataOffset = (8 + (count * 2));
    BinWriter_2_writeShortLE(w, dataOffset);
    int32_t tablePos = BinWriter_2_position(w);
    for (int32_t i = 0; (i < count); (i++)) {
        BinWriter_2_writeShortLE(w, 0);
    }
    int32_t * ptrTable = J2C_NEWARR(int32_t, count);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        AnoInstance * a = self->anos[i];
        if ((!a->used)) {
            {
            (ptrTable[i] = (-1));
            continue;
            }
        }
        int32_t rel = (BinWriter_2_position(w) - dataOffset);
        int32_t pad = ((4 - (rel & 3)) & 3);
        for (int32_t z = 0; (z < pad); (z++)) {
            BinWriter_2_writeByte(w, 0);
        }
        (rel = (BinWriter_2_position(w) - dataOffset));
        (ptrTable[i] = (rel / 4));
        BinWriter_2_writeBytes(w, DacWriterCore_2_buildAno(self, a));
        }
    }
    for (int32_t i = 0; (i < count); (i++)) {
        {
        BinWriter_2_patchShortLE(w, (tablePos + (i * 2)), ptrTable[i]);
        }
    }
    return BinWriter_2_toByteArray(w);
}

