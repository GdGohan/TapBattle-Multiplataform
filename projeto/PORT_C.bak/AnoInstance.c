/* j2c v4: AnoInstance */
#include "j2c_all.h"

void AnoInstance___init(AnoInstance *self, int32_t index) {
    if (!self) return;
    (self->index = index);
}

AnoInstance *AnoInstance_new(int32_t index) {
    AnoInstance *self = (AnoInstance *)J2C_OBJECT_CALLOC(1, sizeof(AnoInstance));
    if (!self) return NULL;
    self->__cls = AnoInstance_CLSID;
    self->links = J2CList_new();
    self->mpts = J2CList_new();
    AnoInstance___init(self, index);
    return self;
}

/* completo: 0 TODO */
MptInstance * AnoInstance_getOrCreateMpt(AnoInstance *self, int32_t mptIndex) {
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
void AnoInstance_setPriority(AnoInstance *self, int32_t prio) {
    if (((prio < (-128)) || (prio > 127))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat("Priority fora do range de byte: ", Str_valueOfI((int32_t)(prio)))))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    (self->hasPriority = true);
    (self->priority = prio);
    (self->used = true);
}

/* completo: 0 TODO */
void AnoInstance_addLink(AnoInstance *self, int32_t bx, int32_t by, int32_t spawnPos, int32_t xy, int32_t mpt, int32_t ano12) {
    if (((spawnPos < 0) || (spawnPos > 1))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("spawnPos deve ser 0 ou 1 (1 bit)"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if (((xy < 0) || (xy > 1))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("xy deve ser 0 ou 1 (1 bit)"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if (((mpt < 0) || (mpt > 1))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("mpt deve ser 0 ou 1 (1 bit)"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if (((ano12 < 0) || (ano12 > 4095))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("ano12 deve estar no range 0..4095 (12 bits)"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    Link * l = Link_new();
    (l->bx = bx);
    (l->by = by);
    (l->spawnPos = spawnPos);
    (l->xy = xy);
    (l->mpt = mpt);
    (l->ano12 = ano12);
    J2CList_add(self->links, (void *)(l));
    (self->used = true);
}

/* completo: 0 TODO */
int32_t AnoInstance_getMptCountUsed(AnoInstance *self) {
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

