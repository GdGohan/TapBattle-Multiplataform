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
