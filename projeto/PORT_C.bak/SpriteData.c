/* j2c v4: SpriteData */
#include "j2c_all.h"

void SpriteData___init(SpriteData *self) {
    if (!self) return;
}

SpriteData *SpriteData_new(void) {
    SpriteData *self = (SpriteData *)J2C_OBJECT_CALLOC(1, sizeof(SpriteData));
    if (!self) return NULL;
    self->__cls = SpriteData_CLSID;
    self->_imageList = J2CList_new();
    self->pData = J2C_NEWARR2(int8_t *, 1, 0);
    self->models2 = J2CList_new();
    self->id = (-1);
    SpriteData___init(self);
    return self;
}

/* completo: 0 TODO */
J2CList * SpriteData_getImageList(SpriteData *self) {
    return self->_imageList;
}

/* completo: 0 TODO */
void SpriteData_Clear(SpriteData *self, GlobalWork * globalWork) {
    if ((self->pData != NULL)) {
        {
        for (int32_t i = 0; (i < J2C_ALEN(self->pData)); (i++)) {
            {
            (self->pData[i] = NULL);
            }
        }
        }
    }
    for (int32_t i2 = 0; (i2 < J2CList_size(self->_imageList)); (i2++)) {
        {
        AndroidGLTexture_Dispose(((AndroidGLTexture *)(J2CList_get(self->_imageList, i2))), globalWork->gl);
        }
    }
    J2CList_clear(self->_imageList);
    J2CList_clear(self->models2);
}

/* completo: 0 TODO */
void SpriteData_Dispose(SpriteData *self, GlobalWork * globalWork) {
    SpriteData_Clear(self, globalWork);
    (self->pData = NULL);
    (self->_imageList = NULL);
    (GameData_temp2 = NULL);
}

/* completo: 0 TODO */
bool SpriteData_Init__0(SpriteData *self, GlobalWork * globalWork, int32_t i, ByteBuffer * byteBuffer) {
    return false;
}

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

/* completo: 0 TODO */
bool SpriteData_Init__3(SpriteData *self, GlobalWork * globalWork, File * folder) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            SpriteData_Clear(self, globalWork);
            File * * files = File_listFiles(folder);
            if ((files == NULL)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)SpriteData_anon1_compare, (void *)SpriteData_anon1_new(self), J2C_K_STR);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * f = files[j2c_iNone];
                {
                if (File_isDirectory(f)) {
                    continue;
                }
                const char * name = Str_toLower(File_getName(f));
                int8_t * fileBytes = GameData_fileToBytes(f);
                if (FormatDetector_isTexture__1(fileBytes)) {
                    {
                    AndroidGLTexture * texture = AndroidGLTexture_new__1();
                    if ((!AndroidGLTexture_loadTexture__3(texture, globalWork->gl, fileBytes, 0, J2C_ALEN(fileBytes), true, self->id))) {
                        {
                        bool j2c_return_3 = false;
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_3;
                        }
                    }
                    J2CList_add(self->_imageList, (void *)(texture));
                    }
                } else if (Str_endsWith(name, ".bin")) {
                    {
                    (self->pData[0] = J2C_NEWARR(int8_t, J2C_ALEN(fileBytes)));
                    J2C_arraycopy(fileBytes, 0, self->pData[0], 0, J2C_ALEN(fileBytes), sizeof(*(self->pData[0])));
                    }
                }
                }
            }
            bool j2c_return_4 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                Utility_showToast__1(Str_valueOfObj((const void *)(J2C_ex_getMessage(e))));
                return false;
            }
        }
    }
}

/* parcial: 10 TODO */
bool SpriteData_InitZip(SpriteData *self, GlobalWork * globalWork, ByteArrayInputStream * sprZip) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            SpriteData_Clear(self, globalWork);
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = {  };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 0);
                if (setjmp(j2c_tf2.jb) == 0) {
                    ZipInputStream * zis = J2C_TODO("new de classe externa", "ZipInputStream");
                    J2CList * entries = J2CList_new();
                    J2CMap * entryData = J2CMap_new();
                    ZipEntry * volatile e;
                    while (((e = J2C_TODO("metodo de objeto externo", "ZipInputStream.getNextEntry")) != NULL)) {
                        {
                        if (J2C_TODO("metodo de objeto externo", "ZipEntry.isDirectory")) {
                            continue;
                        }
                        int8_t * data = BuildBinary_readAllBytes(zis);
                        J2CList_add(entries, (void *)(e));
                        J2CMap_putK(entryData, ((const void *)((void *)(J2C_TODO("metodo de objeto externo", "ZipEntry.getName")))), (void *)((void *)(data)), J2C_K_STR);
                        }
                    }
                    J2CList_sortCmp(entries, (J2CCmpFn)SpriteData_anon2_compare, (void *)SpriteData_anon2_new(self), J2C_K_PTR);
                    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
                        ZipEntry * entry = (ZipEntry *)J2CList_get(entries, j2c_iNone);
                        {
                        if (J2C_TODO("metodo de objeto externo", "ZipEntry.isDirectory")) {
                            continue;
                        }
                        const char * name = J2C_TODO("metodo de objeto sem tipo", "toLowerCase");
                        int8_t * fileBytes = BuildBinary_readAllBytes(zis);
                        if (FormatDetector_isTexture__1(fileBytes)) {
                            {
                            AndroidGLTexture * texture = AndroidGLTexture_new__1();
                            if ((!AndroidGLTexture_loadTexture__3(texture, globalWork->gl, fileBytes, 0, J2C_ALEN(fileBytes), true, self->id))) {
                                {
                                bool j2c_return_3 = false;
                                J2C_TODO("close de recurso sem stub", "ZipInputStream");
                                J2C_ex_pop(&j2c_tf2);
                                J2C_ex_pop(&j2c_tf1);
                                return j2c_return_3;
                                }
                            }
                            J2CList_add(self->_imageList, (void *)(texture));
                            }
                        } else if (Str_endsWith(name, ".bin.txt")) {
                            {
                            ByteArrayInputStream * ba = J2C_TODO("new de classe externa", "ByteArrayInputStream");
                            int8_t * data = SprBuilder_buildBinFromText__0(ba);
                            (self->pData[0] = J2C_arrcopyOf(data, J2C_ALEN(data), sizeof(*(data))));
                            }
                        } else if (Str_endsWith(name, ".bin")) {
                            {
                            (self->pData[0] = J2C_arrcopyOf(fileBytes, J2C_ALEN(fileBytes), sizeof(*(fileBytes))));
                            }
                        }
                        }
                    }
                    J2C_TODO("close de recurso sem stub", "ZipInputStream");
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                }
            }
            bool j2c_return_4 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                Utility_showToast__1(Str_valueOfObj((const void *)(J2C_ex_getMessage(e))));
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
bool SpriteData_contains(SpriteData *self, J2CList * list, int8_t * data) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        int8_t * b = (int8_t *)J2CList_get(list, j2c_iNone);
        {
        if (J2C_TODO("Arrays.equals")) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
int8_t * SpriteData_getData__0(SpriteData *self) {
    return self->pData[0];
}

/* completo: 0 TODO */
int8_t * SpriteData_getData__1(SpriteData *self, int32_t i) {
    return self->pData[i];
}

/* completo: 0 TODO */
int32_t SpriteData_getImage(SpriteData *self, int32_t i) {
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->_imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->_imageList, i)))) == NULL))) {
        {
        return 0;
        }
    }
    return AndroidGLTexture_GetImage(androidGLTexture);
}

/* completo: 0 TODO */
int32_t SpriteData_getImageHeight(SpriteData *self, int32_t i) {
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->_imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->_imageList, i)))) == NULL))) {
        {
        return 1;
        }
    }
    return AndroidGLTexture_GetHeight(androidGLTexture);
}

/* completo: 0 TODO */
int32_t SpriteData_getImageWidth(SpriteData *self, int32_t i) {
    AndroidGLTexture * androidGLTexture;
    if ((((i < 0) || (i >= J2CList_size(self->_imageList))) || ((androidGLTexture = ((AndroidGLTexture *)(J2CList_get(self->_imageList, i)))) == NULL))) {
        {
        return 1;
        }
    }
    return AndroidGLTexture_GetWidth(androidGLTexture);
}

