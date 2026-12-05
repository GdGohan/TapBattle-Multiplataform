bool AndroidGLTexture_loadTexture__3(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr, int32_t i, int32_t i2, bool z, int32_t chrId) {
    if ((i2 >= 28) && (bArr != NULL) && (bArr[i] == 'P') && (bArr[(i + 1)] == 'T') && (bArr[(i + 2)] == 'X') && (bArr[(i + 3)] == 'C')) {
        /* textura pre-convertida (Tools/tcb_convert_assets.py): sem PNG, sem quantizacao, sem paleta por PNG indexado */
        GL10 * g = AndroidGLTexture_glFor(gl10);
        if ((g == NULL)) {
            return false;
        }
        (self->tex[0] = 0);
        glGenTextures(1, (GLuint *)self->tex);
        glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, z ? GL_LINEAR : GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, z ? GL_LINEAR : GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        (self->width = ((bArr[(i + 6)] & 255) | ((bArr[(i + 7)] & 255) << 8)));
        (self->height = ((bArr[(i + 8)] & 255) | ((bArr[(i + 9)] & 255) << 8)));
        return GLUtils_texImagePtxc((const uint8_t *)bArr + i, i2);
    }
    int32_t kind = FormatDetector_detect__1(bArr, i, i2);
    if ((kind == FormatDetector_GIF)) {
        {
        (self->isGif = AndroidGLTexture_initGIF(self, gl10, bArr, i, i2, z, ImageDecoder_getGifLoopCount(bArr)));
        (self->isApng = false);
        return self->isGif;
        }
    } else if ((kind == FormatDetector_APNG)) {
        {
        (self->isApng = AndroidGLTexture_initAPNG(self, gl10, bArr, i, i2, z));
        (self->isGif = false);
        return self->isApng;
        }
    } else if (FormatDetector_isVideo__0(kind)) {
        {
        (self->isGif = false);
        (self->isApng = false);
        return AndroidGLTexture_initVideo(self, gl10, bArr, i, i2, kind, z);
        }
    }
    bool ok = false;
    Bitmap * bitmap = NULL;
    (self->tex[0] = 0);
    /* J2C_REVIEW: try/catch aproximado */
    bool z2 = Utility_loadPalette__0();
    const char * str = NULL;
    if (z2) {
        const char * chosen = (const char *)AtomicReferenceArray_get(Palette_slot, chrId);
        (str = Utility_loadPalette__1(chosen, chrId, TCBManajer_LoadData[chrId]));
        if (chosen && Str_eq(chosen, "cancel")) {
            (str = NULL);
        }
    }
    if ((((!z2) || (str == NULL)) || Str_eq(str, ""))) {
        return AndroidGLTexture_loadTexture__4(self, gl10, bArr, i, i2, z);
    }
    if (Str_isEmpty(str)) {
        (str = J2C_TODO("metodo de objeto sem tipo", "valueOf"));
    }
    File * paletteDir = AndroidData_getFile(Utility_activ, J2C_concat("palettes/", str));
    if ((!File_exists(paletteDir))) {
        File_mkdirs(paletteDir);
    }
    int8_t * data = J2C_NEWARR(int8_t, i2);
    J2C_arraycopy(bArr, i, data, 0, i2, sizeof(*(data)));
    const char * id = AndroidGLTexture_calculateHash(data);
    if (Str_isEmpty(id)) {
        return AndroidGLTexture_loadTexture__4(self, gl10, bArr, i, i2, z);
    }
    (bitmap = IndexedImageHelper_loadWithPalette(data, paletteDir, ((int32_t)(strtol((const char *)(id), NULL, (int)(10))))));
    bool shadow = ((ShadowBlob_reflectionMode() && ((chrId == 3) || (chrId == 4))) && (TCBManajer_PlayerYPos[(chrId - 3)] <= TCBManajer_PlayerYLimit[(chrId - 3)]));
    if (shadow) {
        (bitmap = IndexedImageHelper_applyShadow(bitmap));
    }
    (ok = AndroidGLTexture_loadTexture__1(self, gl10, bitmap, z));
    J2C_TODO("try/catch não traduzido", "Throwable");
    J2C_TODO("finally só no fluxo normal");
    if ((bitmap != NULL)) {
        Bitmap_recycle(bitmap);
    }
    return ok;
}
