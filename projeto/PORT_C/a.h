/* j2c v4: a (de a.java) */
#ifndef J2C_A_H
#define J2C_A_H

typedef struct a {
    int32_t __cls;
    int64_t p;
} a;


void a___init(a *self, int32_t i, ByteBuffer * byteBuffer, int32_t i2, AssetManager * assetManager);
a *a_new(int32_t i, ByteBuffer * byteBuffer, int32_t i2, AssetManager * assetManager);
int32_t a_d(int64_t j);
int32_t a_l(int64_t j, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, bool z);
int64_t a_n(int32_t i, void * obj, int32_t i2, void * obj2);
bool a_o(int64_t j, const char * str);
void a_w(int64_t j, int32_t i, int32_t i2, int8_t * bArr);
bool a_z(int64_t j, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4);
bool a_readFile(a *self, const char * str);
void a_loadSound(a *self, int32_t i, int32_t i2, int8_t * bArr);
int32_t a_loadTexture(a *self, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, bool z);
bool a_decompress(a *self, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4);
void a_finalize(a *self);
#endif
