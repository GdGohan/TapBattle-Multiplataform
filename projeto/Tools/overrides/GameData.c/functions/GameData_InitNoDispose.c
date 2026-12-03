/* Copia do GameData_Init__0 sem o Dispose inicial: decodifica as entradas de um mini-pac (uma por vez). Gerada por
 * Tools/make_stream_override.py; regenere se mudar GameData.java. */
bool GameData_InitNoDispose(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2) {
    if (false) {
        {
        GameData_Dispose(self, globalWork);
        if ((bArr == NULL)) {
            {
            return false;
            }
        }
        int32_t i3 = ((bArr[0] & 255) | ((bArr[1] & 255) << 8));
        for (int32_t i4 = 0; (i4 < i3); (i4++)) {
            {
            int32_t i5 = ((i4 << 4) + 2);
            int8_t b = bArr[(i5 + 4)];
            int8_t b2 = bArr[(i5 + 5)];
            int8_t b3 = bArr[(i5 + 6)];
            int8_t b4 = bArr[(i5 + 7)];
            int8_t b5 = bArr[i5];
            int8_t b6 = bArr[(i5 + 1)];
            int8_t b7 = bArr[(i5 + 2)];
            int8_t b8 = bArr[(i5 + 3)];
            int32_t i6 = (i5 + 8);
            if ((!j2c_virt_decodeData_7((void *)(self), globalWork, bArr, ((((((b5 & 255) | ((b6 & 255) << 8)) | ((b7 & 255) << 16)) | ((b8 & 255) << 24)) + (i3 << 4)) + 2), ((((b & 255) | ((b2 & 255) << 8)) | ((b3 & 255) << 16)) | ((b4 & 255) << 24)), (((((bArr[i6] & 255) << 24) | ((bArr[(i6 + 1)] & 255) << 16)) | ((bArr[(i6 + 2)] & 255) << 8)) | (bArr[(i6 + 3)] & 255)), i, i2))) {
                {
                return false;
                }
            }
            }
        }
        return true;
        }
    }
    int8_t * bArr2;
    if ((bArr == NULL)) {
        {
        return false;
        }
    }
    int32_t i3 = ((bArr[0] & 255) + ((bArr[1] & 255) << 8));
    for (int32_t i4 = 0; (i4 < i3); (i4++)) {
        {
        int32_t i5 = ((i4 << 4) + 2);
        int32_t i6 = ((((bArr[i5] & 255) + ((bArr[(i5 + 1)] & 255) << 8)) + ((bArr[(i5 + 2)] & 255) << 16)) + ((bArr[(i5 + 3)] & 255) << 24));
        int32_t i7 = ((((bArr[(i5 + 4)] & 255) + ((bArr[(i5 + 5)] & 255) << 8)) + ((bArr[(i5 + 6)] & 255) << 16)) + ((bArr[(i5 + 7)] & 255) << 24));
        int32_t i8 = (((i3 << 4) + 2) + i6);
        int32_t i9 = (i5 + 8);
        if (GameData_isTextureEntry(bArr, i9, i8, i7)) {
            {
            if (((i2 & 1) == 0)) {
                {
                AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
                AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i8, i7, true, self->id);
                J2CList_add(self->imageList, (void *)(androidGLTexture));
                }
            } else {
                {
                continue;
                }
            }
            }
        } else if ((((bArr[i9] == 97) && (bArr[(i9 + 1)] == 99)) && (bArr[(i9 + 2)] == 116))) {
            {
            if (((i2 & 2) != 0)) {
                {
                continue;
                }
            } else if ((i != 1)) {
                {
                (self->data[1] = NULL);
                (self->data[1] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[1], 0, i7, sizeof(*(self->data[1])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 98) && (bArr[(i9 + 1)] == 105)) && (bArr[(i9 + 2)] == 110))) {
            {
            if (((i2 & 4) != 0)) {
                {
                continue;
                }
            } else if ((i != 2)) {
                {
                (self->data[2] = NULL);
                (self->data[2] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[2], 0, i7, sizeof(*(self->data[2])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 99) && (bArr[(i9 + 1)] == 110)) && (bArr[(i9 + 2)] == 118))) {
            {
            if (((i2 & 8) != 0)) {
                {
                continue;
                }
            } else if ((i != 0)) {
                {
                (self->data[0] = NULL);
                (self->data[0] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[0], 0, i7, sizeof(*(self->data[0])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 100) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 99))) {
            {
            if (((i2 & 16) != 0)) {
                {
                continue;
                }
            } else if ((i != 3)) {
                {
                (self->data[3] = NULL);
                (self->data[3] = J2C_NEWARR(int8_t, i7));
                J2C_arraycopy(bArr, i8, self->data[3], 0, i7, sizeof(*(self->data[3])));
                }
            } else if ((!j2c_virt_binCnv_3((void *)(self), bArr, i8, i7))) {
                {
                GameData_Dispose(self, globalWork);
                return false;
                }
            }
            }
        } else if ((((bArr[i9] == 115) && (bArr[(i9 + 1)] == 112)) && (bArr[(i9 + 2)] == 114))) {
            {
            if ((((i2 & 32) == 0) && ((bArr2 = J2C_NEWARR(int8_t, i7)) != NULL))) {
                {
                J2C_arraycopy(bArr, i8, bArr2, 0, i7, sizeof(*(bArr2)));
                if ((self->sprite != NULL)) {
                    {
                    SpriteData_Dispose(self->sprite, globalWork);
                    (self->sprite = NULL);
                    }
                }
                (self->sprite = SpriteData_new());
                (self->sprite->id = self->id);
                SpriteData_Init__1(self->sprite, globalWork, bArr2);
                if (!self->sprite->keepsSource) J2C_arrfree(bArr2);   /* copia temporaria da secao spr: o SpriteData ja copiou o bin e subiu as texturas */
                }
            }
            }
        } else if (((((bArr[i9] == 119) && (bArr[(i9 + 1)] == 97)) && (bArr[(i9 + 2)] == 118)) && ((i2 & 64) == 0))) {
            {
            (self->sound[self->iSoundCount] = NULL);
            (self->sound[self->iSoundCount] = J2C_NEWARR(int8_t, i7));
            if ((self->sound[self->iSoundCount] != NULL)) {
                {
                J2C_arraycopy(bArr, i8, self->sound[self->iSoundCount], 0, i7, sizeof(*(self->sound[self->iSoundCount])));
                (self->iSoundCount++);
                }
            }
            }
        }
        }
    }
    return true;
}
