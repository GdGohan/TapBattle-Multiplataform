/* j2c v4: BinWriter */
#include "j2c_all.h"

void BinWriter___init(BinWriter *self) {
    if (!self) return;
}

BinWriter *BinWriter_new(void) {
    BinWriter *self = (BinWriter *)J2C_OBJECT_CALLOC(1, sizeof(BinWriter));
    if (!self) return NULL;
    self->__cls = BinWriter_CLSID;
    self->buf = J2C_NEWARR(int8_t, 4096);
    self->pos = 0;
    BinWriter___init(self);
    return self;
}

/* completo: 0 TODO */
void BinWriter_grow(BinWriter *self, int32_t extra) {
    int32_t need = (self->pos + extra);
    if ((need <= J2C_ALEN(self->buf))) {
        return;
    }
    int32_t newLen = (J2C_ALEN(self->buf) * 2);
    while ((newLen < need)) {
        (newLen *= 2);
    }
    int8_t * nb = J2C_NEWARR(int8_t, newLen);
    J2C_arraycopy(self->buf, 0, nb, 0, self->pos, sizeof(*(nb)));
    (self->buf = nb);
}

/* completo: 0 TODO */
void BinWriter_writeByte(BinWriter *self, int32_t v) {
    BinWriter_grow(self, 1);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_writeShortLE(BinWriter *self, int32_t v) {
    BinWriter_grow(self, 2);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_writeIntLE(BinWriter *self, int32_t v) {
    BinWriter_grow(self, 4);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 8) & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 16) & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 24) & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_writeBytes(BinWriter *self, int8_t * arr) {
    if ((arr == NULL)) {
        return;
    }
    BinWriter_grow(self, J2C_ALEN(arr));
    J2C_arraycopy(arr, 0, self->buf, self->pos, J2C_ALEN(arr), sizeof(*(self->buf)));
    (self->pos += J2C_ALEN(arr));
}

/* completo: 0 TODO */
void BinWriter_patchShortLE(BinWriter *self, int32_t offset, int32_t v) {
    (self->buf[offset] = ((int8_t)((v & 0xFF))));
    (self->buf[(offset + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
int32_t BinWriter_position(BinWriter *self) {
    return self->pos;
}

/* completo: 0 TODO */
int8_t * BinWriter_toByteArray(BinWriter *self) {
    int8_t * out = J2C_NEWARR(int8_t, self->pos);
    J2C_arraycopy(self->buf, 0, out, 0, self->pos, sizeof(*(out)));
    return out;
}

