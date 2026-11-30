bool SpriteData_Init__2(SpriteData *self, GlobalWork * globalWork, int32_t i, int8_t * bArr) {
    /* J2C_REVIEW: try/catch aproximado */
    SpriteData_Clear(self, globalWork);
    if ((bArr == NULL)) {
        {
        return false;
        }
    }
    int32_t i2 = ((bArr[i] & 255) | ((bArr[(i + 1)] & 255) << 8));
    for (int32_t i3 = 0; (i3 < i2); (i3++)) {
        {
        int32_t i4 = (((i3 << 4) + i) + 2);
        int32_t i5 = ((((bArr[(i4 + 4)] & 255) | ((bArr[(i4 + 5)] & 255) << 8)) | ((bArr[(i4 + 6)] & 255) << 16)) | ((bArr[(i4 + 7)] & 255) << 24));
        int32_t i6 = ((((i2 << 4) + 2) + i) + ((((bArr[i4] & 255) | ((bArr[(i4 + 1)] & 255) << 8)) | ((bArr[(i4 + 2)] & 255) << 16)) | ((bArr[(i4 + 3)] & 255) << 24)));
        int32_t i7 = (i4 + 8);
        if (GameData_isTextureEntry(bArr, i7, i6, i5)) {
            {
            AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
            if ((!AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i6, i5, true, self->id))) {
                {
                return false;
                }
            }
            J2CList_add(self->_imageList, (void *)(androidGLTexture));
            }
        } else if ((((bArr[i7] == 98) && (bArr[(i7 + 1)] == 105)) && (bArr[(i7 + 2)] == 110))) {
            {
            (self->pData[0] = J2C_NEWARR(int8_t, i5));
            J2C_arraycopy(bArr, i6, self->pData[0], 0, i5, sizeof(*(self->pData[0])));
            }
        }
        }
    }
    return true;
    J2C_TODO("try/catch não traduzido", "Throwable");
}
