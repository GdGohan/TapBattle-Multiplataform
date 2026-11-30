/* j2c v4: DacRebuilder_2 */
#include "j2c_all.h"

void DacRebuilder_2___init(DacRebuilder_2 *self, int32_t anoCount) {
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

DacRebuilder_2 *DacRebuilder_2_new(int32_t anoCount) {
    DacRebuilder_2 *self = (DacRebuilder_2 *)J2C_OBJECT_CALLOC(1, sizeof(DacRebuilder_2));
    if (!self) return NULL;
    self->__cls = DacRebuilder_2_CLSID;
    DacRebuilder_2___init(self, anoCount);
    return self;
}

/* completo: 0 TODO */
AnoInstance * DacRebuilder_2_getAno(DacRebuilder_2 *self, int32_t idx) {
    if (((idx < 0) || (idx >= J2C_ALEN(self->anos)))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IndexOutOfBoundsException, (const char *)(J2C_concat("Índice de ANO inválido: ", Str_valueOfI((int32_t)(idx)))))))) return (AnoInstance *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    return self->anos[idx];
}

/* completo: 0 TODO */
int8_t * DacRebuilder_2_build(DacRebuilder_2 *self) {
    return DacWriterCore_build(DacWriterCore_new(self->anos));
}

/* completo: 0 TODO */
int32_t DacRebuilder_2_getAnoCount(DacRebuilder_2 *self) {
    return J2C_ALEN(self->anos);
}

