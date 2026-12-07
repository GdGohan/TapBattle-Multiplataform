/* j2c v4: DacRebuilder */
#include "j2c_all.h"

void DacRebuilder___init(DacRebuilder *self, int32_t anoCount) {
    if (!self) return;
    if ((anoCount <= 0)) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("anoCount deve ser > 0"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    (self->anos = J2C_NEWARR(AnoInstance *, anoCount));
    for (int32_t i = 0; (i < anoCount); (i++)) {
        {
        (self->anos[i] = AnoInstance_new(i));
        }
    }
}

DacRebuilder *DacRebuilder_new(int32_t anoCount) {
    DacRebuilder *self = (DacRebuilder *)J2C_OBJECT_CALLOC(1, sizeof(DacRebuilder));
    if (!self) return NULL;
    self->__cls = DacRebuilder_CLSID;
    DacRebuilder___init(self, anoCount);
    return self;
}

/* completo: 0 TODO */
AnoInstance * DacRebuilder_getAno(DacRebuilder *self, int32_t idx) {
    if (((idx < 0) || (idx >= J2C_ALEN(self->anos)))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IndexOutOfBoundsException, (const char *)(J2C_concat("Índice de ANO inválido: ", Str_valueOfI((int32_t)(idx)))))))) return (AnoInstance *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    return self->anos[idx];
}

/* completo: 0 TODO */
int8_t * DacRebuilder_build(DacRebuilder *self) {
    return DacWriterCore_build(DacWriterCore_new(self->anos));
}

/* completo: 0 TODO */
int32_t DacRebuilder_getAnoCount(DacRebuilder *self) {
    return J2C_ALEN(self->anos);
}

