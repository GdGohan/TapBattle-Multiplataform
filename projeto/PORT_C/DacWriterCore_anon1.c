/* j2c v4: DacWriterCore_anon1 */
#include "j2c_all.h"

void DacWriterCore_anon1___init(DacWriterCore_anon1 *self) {
    if (!self) return;
}

DacWriterCore_anon1 *DacWriterCore_anon1_new(DacWriterCore *j2c_outer, BinWriter * j2c_cap_w) {
    DacWriterCore_anon1 *self = (DacWriterCore_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(DacWriterCore_anon1));
    if (!self) return NULL;
    self->__cls = DacWriterCore_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->w = j2c_cap_w;
    DacWriterCore_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void DacWriterCore_anon1_writeByte(DacWriterCore_anon1 *self, int32_t v) {
    BinWriter_writeByte(self->w, v);
}

/* completo: 0 TODO */
void DacWriterCore_anon1_writeShortLE(DacWriterCore_anon1 *self, int32_t v) {
    BinWriter_writeShortLE(self->w, v);
}

