bool SpriteData_Init__1(SpriteData *self, GlobalWork * globalWork, int8_t * bArr) {
    /* J2C_REVIEW: try/catch aproximado */
    SpriteData_Clear(self, globalWork);
    if ((bArr == NULL)) {
        {
        return false;
        }
    }
    int32_t i = ((bArr[0] & 255) + ((bArr[1] & 255) << 8));
    for (int32_t i2 = 0; (i2 < i); (i2++)) {
        {
        int32_t i3 = ((i2 << 4) + 2);
        int32_t i4 = ((((bArr[i3] & 255) + ((bArr[(i3 + 1)] & 255) << 8)) + ((bArr[(i3 + 2)] & 255) << 16)) + ((bArr[(i3 + 3)] & 255) << 24));
        int32_t i5 = ((((bArr[(i3 + 4)] & 255) + ((bArr[(i3 + 5)] & 255) << 8)) + ((bArr[(i3 + 6)] & 255) << 16)) + ((bArr[(i3 + 7)] & 255) << 24));
        int32_t i6 = (((i << 4) + 2) + i4);
        int32_t i7 = (i3 + 8);
        if ((GameData_isTextureEntry(bArr, i7, i6, i5) || (((bArr[i7] == 103) && (bArr[(i7 + 1)] == 105)) && (bArr[(i7 + 2)] == 102)))) {
            {
            AndroidGLTexture * androidGLTexture = AndroidGLTexture_new__1();
            if ((!AndroidGLTexture_loadTexture__3(androidGLTexture, globalWork->gl, bArr, i6, i5, true, self->id))) {
                /* Textura nao carregou (no PSP: sem memoria). Antes: return false aqui deixava pData[0] NULL (a entrada "bin" vem depois)
                 * com o sprite ja registrado -> TCBManajer_SpriteSet lia var4[3] de NULL (crash no inicio da batalha). Agora o indice da
                 * imagem e mantido (o jogo desenha por indice), o erro e registrado e o resto do sprite carrega. */
                Log_wf("sprite", "textura %d do sprite (%d bytes) nao carregou: memoria?", i2, (int)i5);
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
