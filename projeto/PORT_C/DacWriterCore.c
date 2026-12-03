/* j2c v4: DacWriterCore */
#include "j2c_all.h"

void DacWriterCore___init(DacWriterCore *self, AnoInstance * * anos) {
    if (!self) return;
    (self->anos = anos);
}

DacWriterCore *DacWriterCore_new(AnoInstance * * anos) {
    DacWriterCore *self = (DacWriterCore *)J2C_OBJECT_CALLOC(1, sizeof(DacWriterCore));
    if (!self) return NULL;
    self->__cls = DacWriterCore_CLSID;
    DacWriterCore___init(self, anos);
    return self;
}

/* completo: 0 TODO */
bool DacWriterCore_hitNeedsFull(HitData * h) {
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
void DacWriterCore_writeExpandable(BinWriter * w, int32_t v, const char * what) {
    if (((v < 0) || (v > 65535))) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat(J2C_concat(what, " fora do intervalo permitido (0-65535): "), Str_valueOfI((int32_t)(v)))))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    if ((v <= 254)) {
        {
        BinWriter_writeByte(w, v);
        }
    } else {
        {
        BinWriter_writeByte(w, 0xFF);
        BinWriter_writeByte(w, (v & 0xFF));
        BinWriter_writeByte(w, ((v >> 8) & 0xFF));
        }
    }
}

/* completo: 0 TODO */
int8_t * DacWriterCore_buildMpt(DacWriterCore *self, MptInstance * mpt, int32_t anoIndex) {
    BinWriter * w = BinWriter_new();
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
    if ((mpt->opt->used || ExtrasBuilder_hasExtras(mpt))) {
        (flagsByte |= 64);
    }
    if (mpt->raz->used) {
        (flagsByte |= 128);
    }
    BinWriter_writeByte(w, flagsByte);
    if (mpt->hasTime) {
        {
        DacWriterCore_writeExpandable(w, mpt->time, "TIME");
        }
    }
    BinWriter_writeShortLE(w, mpt->img);
    if (mpt->hasMid) {
        {
        BinWriter_writeShortLE(w, mpt->midX);
        BinWriter_writeShortLE(w, mpt->midY);
        }
    }
    if (mpt->hasWact) {
        BinWriter_writeShortLE(w, mpt->wactFlag);
    }
    if (mpt->hasSe) {
        DacWriterCore_writeExpandable(w, mpt->se, "SE");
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
        BinWriter_writeByte(w, mv);
        if (mpt->move->hasXSpeed) {
            BinWriter_writeIntLE(w, mpt->move->xSpeed);
        }
        if (mpt->move->hasYSpeed) {
            BinWriter_writeIntLE(w, mpt->move->ySpeed);
        }
        if (mpt->move->hasXAccel) {
            BinWriter_writeIntLE(w, mpt->move->xAccel);
        }
        if (mpt->move->hasYAccel) {
            BinWriter_writeIntLE(w, mpt->move->yAccel);
        }
        }
    }
    if ((!(J2CList_size(mpt->hits) == 0))) {
        {
        BinWriter_writeByte(w, J2CList_size(mpt->hits));
        int32_t id = 0;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(mpt->hits); j2c_iNone++) {
            HitData * h = (HitData *)J2CList_get(mpt->hits, j2c_iNone);
            {
            bool full = DacWriterCore_hitNeedsFull(h);
            int32_t f = (h->flagBase & 0x7F);
            if (full) {
                (f |= 0x80);
            }
            BinWriter_writeByte(w, f);
            if (full) {
                {
                BinWriter_writeShortLE(w, h->x);
                BinWriter_writeShortLE(w, h->y);
                BinWriter_writeShortLE(w, h->w);
                BinWriter_writeShortLE(w, h->h);
                }
            } else {
                {
                BinWriter_writeByte(w, h->x);
                BinWriter_writeByte(w, h->y);
                BinWriter_writeByte(w, h->w);
                BinWriter_writeByte(w, h->h);
                }
            }
            (id++);
            }
        }
        }
    }
    if ((mpt->opt->used || ExtrasBuilder_hasExtras(mpt))) {
        {
        if (ExtrasBuilder_hasExtras(mpt)) {
            {
            ExtrasBuilder_write(DacWriterCore_anon1_new(self, w), mpt);
            }
        } else {
            {
            BinWriter_writeShortLE(w, mpt->opt->flag);
            BinWriter_writeByte(w, mpt->opt->data[0]);
            BinWriter_writeByte(w, mpt->opt->data[1]);
            BinWriter_writeByte(w, mpt->opt->data[2]);
            BinWriter_writeByte(w, mpt->opt->data[3]);
            }
        }
        }
    }
    if (mpt->raz->used) {
        {
        BinWriter_writeShortLE(w, mpt->raz->rot);
        BinWriter_writeShortLE(w, mpt->raz->alpha);
        BinWriter_writeShortLE(w, mpt->raz->xzoom);
        BinWriter_writeShortLE(w, mpt->raz->yzoom);
        }
    }
    return BinWriter_toByteArray(w);
}

/* completo: 0 TODO */
int8_t * DacWriterCore_buildAno(DacWriterCore *self, AnoInstance * ano) {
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
        BinWriter_writeBytes(w, DacWriterCore_buildMpt(self, m, ano->index));
        }
    }
    return BinWriter_toByteArray(w);
}

/* completo: 0 TODO */
int8_t * DacWriterCore_build(DacWriterCore *self) {
    BinWriter * w = BinWriter_new();
    int32_t count = J2C_ALEN(self->anos);
    BinWriter_writeShortLE(w, 0);
    BinWriter_writeShortLE(w, count);
    BinWriter_writeShortLE(w, 8);
    int32_t dataOffset = (8 + (count * 2));
    BinWriter_writeShortLE(w, dataOffset);
    int32_t tablePos = BinWriter_position(w);
    for (int32_t i = 0; (i < count); (i++)) {
        BinWriter_writeShortLE(w, 0);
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
        int32_t rel = (BinWriter_position(w) - dataOffset);
        int32_t pad = ((4 - (rel & 3)) & 3);
        for (int32_t z = 0; (z < pad); (z++)) {
            BinWriter_writeByte(w, 0);
        }
        (rel = (BinWriter_position(w) - dataOffset));
        (ptrTable[i] = (rel / 4));
        BinWriter_writeBytes(w, DacWriterCore_buildAno(self, a));
        }
    }
    for (int32_t i = 0; (i < count); (i++)) {
        {
        BinWriter_patchShortLE(w, (tablePos + (i * 2)), ptrTable[i]);
        }
    }
    BinWriter_writeByte(w, 't');
    BinWriter_writeByte(w, 'f');
    BinWriter_writeByte(w, 'm');
    BinWriter_writeByte(w, 2);
    return BinWriter_toByteArray(w);
}

