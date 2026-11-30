/* j2c v4: BinWriter_2 */
#include "j2c_all.h"

void BinWriter_2___init(BinWriter_2 *self) {
    if (!self) return;
}

BinWriter_2 *BinWriter_2_new(void) {
    BinWriter_2 *self = (BinWriter_2 *)J2C_OBJECT_CALLOC(1, sizeof(BinWriter_2));
    if (!self) return NULL;
    self->__cls = BinWriter_2_CLSID;
    self->buf = J2C_NEWARR(int8_t, 4096);
    self->pos = 0;
    BinWriter_2___init(self);
    return self;
}

/* completo: 0 TODO */
void BinWriter_2_grow(BinWriter_2 *self, int32_t extra) {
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
void BinWriter_2_writeByte(BinWriter_2 *self, int32_t v) {
    BinWriter_2_grow(self, 1);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_2_writeShortLE(BinWriter_2 *self, int32_t v) {
    BinWriter_2_grow(self, 2);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_2_writeIntLE(BinWriter_2 *self, int32_t v) {
    BinWriter_2_grow(self, 4);
    (self->buf[(self->pos++)] = ((int8_t)((v & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 8) & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 16) & 0xFF))));
    (self->buf[(self->pos++)] = ((int8_t)(((v >> 24) & 0xFF))));
}

/* completo: 0 TODO */
void BinWriter_2_writeBytes(BinWriter_2 *self, int8_t * arr) {
    if ((arr == NULL)) {
        return;
    }
    BinWriter_2_grow(self, J2C_ALEN(arr));
    J2C_arraycopy(arr, 0, self->buf, self->pos, J2C_ALEN(arr), sizeof(*(self->buf)));
    (self->pos += J2C_ALEN(arr));
}

/* completo: 0 TODO */
void BinWriter_2_patchShortLE(BinWriter_2 *self, int32_t offset, int32_t v) {
    (self->buf[offset] = ((int8_t)((v & 0xFF))));
    (self->buf[(offset + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
int32_t BinWriter_2_position(BinWriter_2 *self) {
    return self->pos;
}

/* completo: 0 TODO */
int8_t * BinWriter_2_toByteArray(BinWriter_2 *self) {
    int8_t * out = J2C_NEWARR(int8_t, self->pos);
    J2C_arraycopy(self->buf, 0, out, 0, self->pos, sizeof(*(out)));
    return out;
}

