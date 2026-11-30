void AnoInstance_2_addLink(AnoInstance_2 *self, int32_t bx, int32_t by, int32_t flag4, int32_t ano12) {
    if (((flag4 < 0) || (flag4 > 15))) {
        /* throw J2C_TODO("new de classe externa", "IllegalArgumentException") */
    }
    if (((ano12 < 0) || (ano12 > 4095))) {
        /* throw J2C_TODO("new de classe externa", "IllegalArgumentException") */
    }
    Link * l = Link_new();
    (l->bx = bx);
    (l->by = by);
    /* Link guarda flag4 decomposto (inverso de Link_flag4): bit0=spawnPos, bit2=xy, bit3=mpt */
    (l->spawnPos = (flag4 & 1));
    (l->xy = ((flag4 >> 2) & 1));
    (l->mpt = ((flag4 >> 3) & 1));
    (l->ano12 = ano12);
    J2CList_add(self->links, (void *)(l));
    (self->used = true);
}
