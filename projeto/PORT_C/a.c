/* j2c v4: a */
#include "j2c_all.h"

void a___init(a *self, int32_t i, ByteBuffer * byteBuffer, int32_t i2, AssetManager * assetManager) {
    if (!self) return;
    (self->p = a_n(i, byteBuffer, i2, assetManager));
}

a *a_new(int32_t i, ByteBuffer * byteBuffer, int32_t i2, AssetManager * assetManager) {
    a *self = (a *)J2C_OBJECT_CALLOC(1, sizeof(a));
    if (!self) return NULL;
    self->__cls = a_CLSID;
    a___init(self, i, byteBuffer, i2, assetManager);
    return self;
}

/* completo: 0 TODO */
int32_t a_d(int64_t j) {
}

/* completo: 0 TODO */
int32_t a_l(int64_t j, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, bool z) {
}

/* completo: 0 TODO */
int64_t a_n(int32_t i, void * obj, int32_t i2, void * obj2) {
}

/* completo: 0 TODO */
bool a_o(int64_t j, const char * str) {
}

/* completo: 0 TODO */
void a_w(int64_t j, int32_t i, int32_t i2, int8_t * bArr) {
}

/* completo: 0 TODO */
bool a_z(int64_t j, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4) {
}

/* completo: 0 TODO */
bool a_readFile(a *self, const char * str) {
    return a_o(self->p, str);
}

/* completo: 0 TODO */
void a_loadSound(a *self, int32_t i, int32_t i2, int8_t * bArr) {
    a_w(self->p, i, i2, bArr);
}

/* completo: 0 TODO */
int32_t a_loadTexture(a *self, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, bool z) {
    return a_l(self->p, i, i2, i3, i4, i5, z);
}

/* completo: 0 TODO */
bool a_decompress(a *self, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4) {
    return a_z(self->p, bArr, i, i2, i3, i4);
}

/* parcial: 1 TODO */
void a_finalize(a *self) {
    a_d(self->p);
    J2C_TODO("super sem base traduzida");
}

