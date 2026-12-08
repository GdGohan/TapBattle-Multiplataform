/* j2c v4: AnoInstance_2 */
#include "j2c_all.h"

void AnoInstance_2___init(AnoInstance_2 *self, int32_t index) {
    if (!self) return;
    (self->index = index);
}

AnoInstance_2 *AnoInstance_2_new(int32_t index) {
    AnoInstance_2 *self = (AnoInstance_2 *)J2C_OBJECT_CALLOC(1, sizeof(AnoInstance_2));
    if (!self) return NULL;
    self->__cls = AnoInstance_2_CLSID;
    self->links = J2CList_new();
    self->mpts = J2CList_new();
    AnoInstance_2___init(self, index);
    return self;
}

/* completo: 0 TODO */
MptInstance * AnoInstance_2_getOrCreateMpt(AnoInstance_2 *self, int32_t mptIndex) {
    while ((J2CList_size(self->mpts) <= mptIndex)) {
        {
        J2CList_add(self->mpts, (void *)(MptInstance_new(self, J2CList_size(self->mpts))));
        }
    }
    (self->used = true);
    MptInstance * m = ((MptInstance *)(J2CList_get(self->mpts, mptIndex)));
    (m->used = true);
    return m;
}

/* completo: 0 TODO */
void AnoInstance_2_setPriority(AnoInstance_2 *self, int32_t prio) {
    if (((prio < (-128)) || (prio > 127))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat("Priority fora do range de byte: ", Str_valueOfI((int32_t)(prio)))))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    (self->hasPriority = true);
    (self->priority = prio);
    (self->used = true);
}

/* completo: 0 TODO */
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

/* completo: 0 TODO */
int32_t AnoInstance_2_getMptCountUsed(AnoInstance_2 *self) {
    int32_t max = 0;
    for (int32_t i = 0; (i < J2CList_size(self->mpts)); (i++)) {
        {
        if (((MptInstance *)(J2CList_get(self->mpts, i)))->used) {
            {
            (max = (i + 1));
            }
        }
        }
    }
    return max;
}

