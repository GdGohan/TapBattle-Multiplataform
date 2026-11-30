/* j2c v4: PrivSpriteData */
#include "j2c_all.h"

void PrivSpriteData___init(PrivSpriteData *self) {
    if (!self) return;
}

PrivSpriteData *PrivSpriteData_new(void) {
    PrivSpriteData *self = (PrivSpriteData *)J2C_OBJECT_CALLOC(1, sizeof(PrivSpriteData));
    if (!self) return NULL;
    self->__cls = PrivSpriteData_CLSID;
    PrivSpriteData___init(self);
    return self;
}

/* completo: 0 TODO */
bool PrivSpriteData_Init(PrivSpriteData *self, GlobalWork * var1, int32_t var2, ByteBuffer * var3) {
    bool var15;
    {
    bool var10001;
    {
        J2CExFrame j2c_tf2;
        static const int32_t j2c_tc2[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
        if (setjmp(j2c_tf2.jb) == 0) {
            SpriteData_Clear(self, var1);
            J2C_ex_pop(&j2c_tf2);
        } else {
            void *j2c_te2 = j2c_tf2.exc;
            if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                void * var41 = j2c_te2;
                (void)var41;
                (var10001 = false);
                goto J2C_BRK_1;
            }
        }
    }
    if ((var3 == NULL)) {
        {
        (var15 = false);
        return var15;
        }
    }
    int32_t var5;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (var5 = (((ByteBuffer_get(var3) & 255) | ((ByteBuffer_get(var3) & 255) << 8)) ^ PrivGameData_m));
    int32_t var4 = 0;
    while (true) {
        {
        if ((var4 >= var5)) {
            {
            (var15 = true);
            return var15;
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        ByteBuffer_positionSet(var3, (((var4 << 4) + var2) + 2));
        int32_t var11;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var11 = ByteBuffer_get(var3));
        int8_t var8;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var8 = ByteBuffer_get(var3));
        int8_t var7;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var7 = ByteBuffer_get(var3));
        int8_t var9;
        int32_t var10;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var9 = ByteBuffer_get(var3));
        (var10 = PrivGameData_j);
        int32_t var12;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var12 = ByteBuffer_get(var3));
        int32_t var6;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var6 = ByteBuffer_get(var3));
        int8_t var13;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var13 = ByteBuffer_get(var3));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var6 = ((((((var12 & 255) | ((var6 & 255) << 8)) | ((var13 & 255) << 16)) | ((ByteBuffer_get(var3) & 255) << 24)) ^ PrivGameData_k) ^ var4));
        int8_t var14;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var14 = ByteBuffer_get(var3));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var13 = ByteBuffer_get(var3));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var12 = ByteBuffer_get(var3));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var12 = (((((((var14 & 255) << 24) | ((var13 & 255) << 16)) | ((var12 & 255) << 8)) | (ByteBuffer_get(var3) & 255)) ^ PrivGameData_l) ^ var4));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        ByteBuffer_positionSet(var3, (((((((((var11 & 255) | ((var8 & 255) << 8)) | ((var7 & 255) << 16)) | ((var9 & 255) << 24)) ^ var4) ^ var10) + (var5 << 4)) + 2) + var2));
        {
        {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((PrivGameData_f != var12)) {
            {
            goto J2C_BRK_5;
            }
        }
        AndroidGLTexture * var42;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var42 = AndroidGLTexture_new__1());
        int8_t var43;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var43 = ByteBuffer_get(var3));
        (var7 = ByteBuffer_get(var3));
        (var10 = PrivGameData_n);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (var9 = ByteBuffer_get(var3));
        (var8 = ByteBuffer_get(var3));
        (var11 = PrivGameData_o);
        {
            J2CExFrame j2c_tf6;
            static const int32_t j2c_tc6[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf6, j2c_tc6, 1);
            if (setjmp(j2c_tf6.jb) == 0) {
                if ((!AndroidGLTexture_loadTexture__0(var42, ByteBuffer_position(var3), (var6 - 4), (((((var43 & 255) << 8) | (var7 & 255)) ^ var4) ^ var10), (((((var9 & 255) << 8) | (var8 & 255)) ^ var4) ^ var11), true))) {
                    {
                    goto J2C_BRK_3;
                    }
                }
                J2C_ex_pop(&j2c_tf6);
            } else {
                void *j2c_te6 = j2c_tf6.exc;
                if (J2C_ex_is(j2c_te6, J2C_EX_Exception)) {
                    void * var38 = j2c_te6;
                    (void)var38;
                    (var10001 = false);
                    break;
                }
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2CList_add(self->_imageList, (void *)(var42));
        goto J2C_BRK_4;
        }
        J2C_BRK_5:;
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((PrivGameData_c != var12)) {
            {
            goto J2C_BRK_4;
            }
        }
        if ((var6 <= 0)) {
            {
            (var15 = false);
            return var15;
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->pData[0] = NULL);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (self->pData[0] = J2C_NEWARR(int8_t, var6));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        ByteBuffer_getBuf(var3, self->pData[0], 0, var6);
        }
        J2C_BRK_4:;
        (++var4);
        continue;
        }
        J2C_BRK_3:;
        (var15 = false);
        return var15;
        }
    }
    }
    J2C_BRK_1:;
    (var15 = false);
    return var15;
}

