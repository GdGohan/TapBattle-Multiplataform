/* j2c v4: AndroidGLTexture */
#include "j2c_all.h"
#include "video_tex.h"

const char * AndroidGLTexture_TAG;
J2CList * AndroidGLTexture__registry;
void AndroidGLTexture___init__0(AndroidGLTexture *self, GL10 * gl, const char * assetFileName) {
    if (!self) return;
    J2CList_add(AndroidGLTexture__registry, (void *)self);
    InputStream * is = NULL;
    /* J2C_REVIEW: try/catch aproximado */
    File * f = AndroidData_getFile(Utility_activ, J2C_concat("models/", assetFileName));
    (is = FileInputStream_new(f));
    int8_t * data = J2C_NEWARR(int8_t, ((int32_t)(File_length(f))));
    int32_t read;
    int32_t offset = 0;
    while (((offset < J2C_ALEN(data)) && ((read = InputStream_readBuf(is, data, offset, (J2C_ALEN(data) - offset))) != (-1)))) {
        {
        (offset += read);
        }
    }
    if ((offset != J2C_ALEN(data))) {
        /* throw J2C_TODO("new de classe externa", "IOException") */
    }
    int32_t kind = FormatDetector_detect__1(data, 0, J2C_ALEN(data));
    if ((kind == FormatDetector_GIF)) {
        {
        AndroidGLTexture_initGIF(self, gl, data, 0, J2C_ALEN(data), true, ImageDecoder_getGifLoopCount(data));
        }
    } else if ((kind == FormatDetector_APNG)) {
        {
        AndroidGLTexture_initAPNG(self, gl, data, 0, J2C_ALEN(data), true);
        AndroidGLTexture_updateAPNGFrame(self, gl);
        }
    } else if (FormatDetector_isVideo__0(kind)) {
        {
        AndroidGLTexture_initVideo(self, gl, data, 0, J2C_ALEN(data), kind, true);
        }
    } else {
        {
        Bitmap * bitmap = BitmapFactory_decodeByteArray(data, 0, J2C_ALEN(data), NULL);
        if ((self->tex == NULL)) {
            (self->tex = J2C_NEWARR(int32_t, 1));
        }
        (self->tex[0] = 0);
        AndroidGLTexture_loadTexture__1(self, gl, bitmap, true);
        }
    }
    J2C_TODO("finally só no fluxo normal");
    if ((is != NULL)) {
        InputStream_close(is);
    }
}

AndroidGLTexture *AndroidGLTexture_new__0(GL10 * gl, const char * assetFileName) {
    AndroidGLTexture *self = (AndroidGLTexture *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLTexture));
    if (!self) return NULL;
    self->__cls = AndroidGLTexture_CLSID;
    self->height = 0;
    self->width = 0;
    self->currentLoop = 0;
    self->isGif = false;
    self->isApng = false;
    self->isVideo = false;
    self->video = NULL;
    self->usedThisFrame = false;
    self->lastFrameTime = 0;
    self->currentFrame = 0;
    self->textureCreated = false;
    self->loopCount = 0;
    self->isSmooth = true;
    self->apngIndex = 0;
    AndroidGLTexture___init__0(self, gl, assetFileName);
    return self;
}

void AndroidGLTexture___init__1(AndroidGLTexture *self) {
    if (!self) return;
    (self->tex = J2C_NEWARR(int32_t, 1));
    (self->tex[0] = 0);
    J2CList_add(AndroidGLTexture__registry, (void *)self);
}

AndroidGLTexture *AndroidGLTexture_new__1(void) {
    AndroidGLTexture *self = (AndroidGLTexture *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLTexture));
    if (!self) return NULL;
    self->__cls = AndroidGLTexture_CLSID;
    self->height = 0;
    self->width = 0;
    self->currentLoop = 0;
    self->isGif = false;
    self->isApng = false;
    self->isVideo = false;
    self->video = NULL;
    self->usedThisFrame = false;
    self->lastFrameTime = 0;
    self->currentFrame = 0;
    self->textureCreated = false;
    self->loopCount = 0;
    self->isSmooth = true;
    self->apngIndex = 0;
    AndroidGLTexture___init__1(self);
    return self;
}

/* parcial: 1 TODO */
void AndroidGLTexture_invalidateAll(void) {
    for (int32_t i = (J2CList_size(AndroidGLTexture__registry) - 1); (i >= 0); (i--)) {
        {
        AndroidGLTexture * t = (AndroidGLTexture *)J2CList_get(AndroidGLTexture__registry, i);
        if ((t == NULL)) {
            {
            J2CList_removeAt(AndroidGLTexture__registry, i);
            }
        } else {
            {
            if ((t->video != NULL)) {
                {
                tcb_vtex_close((TcbVTex *)t->video);
                (t->video = NULL);
                (t->isVideo = false);
                }
            }
            if ((t->tex != NULL)) {
                {
                (t->tex[0] = 0);
                }
            }
            }
        }
        }
    }
}

/* Textura de video: precisa do FFmpeg (src/video_tex.c). Funciona em ES 1.1 e ES 2.0. */
bool AndroidGLTexture_isVideoSupported(void) {
    return tcb_vtex_supported();
}

/* completo: 0 TODO */
bool AndroidGLTexture_isGIF(AndroidGLTexture *self) {
    return self->isGif;
}

/* completo: 0 TODO */
bool AndroidGLTexture_isAPNG(AndroidGLTexture *self) {
    return self->isApng;
}

/* completo: 0 TODO */
bool AndroidGLTexture_isVideo(AndroidGLTexture *self) {
    return self->isVideo;
}

/* completo: 0 TODO */
bool AndroidGLTexture_initGIF(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, bool smooth, int32_t loopCount) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->decoder = ImageDecoder_new(bArr, offset, length));
            if (((self->decoder == NULL) || (ImageDecoder_getFrameCount(self->decoder) == 0))) {
                {
                (self->isGif = false);
                bool j2c_return_2 = self->isGif;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            (self->loopCount = loopCount);
            (self->currentLoop = 0);
            Bitmap * firstFrame = ImageDecoder_getFrame(self->decoder, 0);
            if ((firstFrame == NULL)) {
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            (self->isSmooth = smooth);
            (self->textureCreated = AndroidGLTexture_loadTexture__1(self, gl, firstFrame, smooth));
            if ((self->textureCreated && (Utility_GIFtex != NULL))) {
                J2CList_add(Utility_GIFtex, (void *)(self));
            }
            bool j2c_return_4 = self->textureCreated;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(AndroidGLTexture_TAG, J2C_concat("initGIF error: ", J2C_ex_toString(e)));
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void AndroidGLTexture_updateGIFFrame(AndroidGLTexture *self, GL10 * gl) {
    if ((gl == NULL)) {
        return;
    }
    if (((((!self->isGif) || (self->decoder == NULL)) || (!self->textureCreated)) || (ImageDecoder_getFrameCount(self->decoder) == 0))) {
        {
        (self->isGif = false);
        return;
        }
    }
    int64_t now = J2C_millis();
    int32_t delay = ImageDecoder_getDelay(self->decoder, ImageDecoder_getCurrentFrameIndex(self->decoder));
    if (((now - self->lastFrameTime) < delay)) {
        return;
    }
    (self->lastFrameTime = now);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Bitmap * frame = ImageDecoder_nextFrame(self->decoder);
            if ((frame == NULL)) {
                {
                (self->isGif = false);
                J2C_ex_pop(&j2c_tf1);
                return;
                }
            }
            if ((ImageDecoder_getCurrentFrameIndex(self->decoder) == 0)) {
                {
                (self->currentLoop++);
                if (((self->loopCount > 0) && (self->currentLoop >= self->loopCount))) {
                    {
                    (self->isGif = false);
                    J2C_ex_pop(&j2c_tf1);
                    return;
                    }
                }
                }
            }
            if ((self->tex == NULL)) {
                (self->tex = J2C_NEWARR(int32_t, 1));
            }
            (self->textureCreated = AndroidGLTexture_uploadFrame(self, gl, frame, self->isSmooth));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(AndroidGLTexture_TAG, J2C_concat("UpdateGIFFrame error: ", J2C_ex_toString(e)));
                Utility_showToast__1(J2C_concat("UpdateGIFFrame error: ", J2C_ex_getMessage(e)));
            }
        }
    }
}

/* completo: 0 TODO */
bool AndroidGLTexture_initAPNG(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, bool smooth) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * data = J2C_NEWARR(int8_t, length);
            J2C_arraycopy(bArr, offset, data, 0, length, sizeof(*(data)));
            APNG * apng = ImageDecoder_parse(data);
            if (((apng == NULL) || (J2CList_size(apng->frames2) == 0))) {
                {
                (self->isApng = false);
                bool j2c_return_2 = self->isApng;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            (self->apngFrames = ImageDecoder_extractAllFrames(apng));
            (self->apngDelays = J2CList_new());
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(apng->frames2); j2c_iNone++) {
                APNGFrame * frame = (APNGFrame *)J2CList_get(apng->frames2, j2c_iNone);
                {
                J2CList_add(self->apngDelays, J2C_box(((frame->delay <= 0) ? 50 : frame->delay)));
                }
            }
            (self->loopCount = apng->numPlays);
            (self->currentLoop = 0);
            (self->apngIndex = 0);
            Bitmap * firstFrame = BitmapFactory_decodeByteArray(((int8_t *)(J2CList_get(self->apngFrames, 0))), 0, J2C_ALEN(((int8_t *)(J2CList_get(self->apngFrames, 0)))), NULL);
            if ((firstFrame == NULL)) {
                {
                (self->isApng = false);
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            (self->isSmooth = smooth);
            (self->textureCreated = AndroidGLTexture_loadTexture__1(self, gl, firstFrame, smooth));
            (self->apngIndex++);
            if ((self->textureCreated && (Utility_GIFtex != NULL))) {
                J2CList_add(Utility_GIFtex, (void *)(self));
            }
            bool j2c_return_4 = self->textureCreated;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_ef(AndroidGLTexture_TAG, "initAPNG error", e);
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void AndroidGLTexture_updateAPNGFrame(AndroidGLTexture *self, GL10 * gl) {
    if ((gl == NULL)) {
        return;
    }
    if (((((!self->isApng) || (self->apngFrames == NULL)) || (J2CList_size(self->apngFrames) == 0)) || (!self->textureCreated))) {
        {
        (self->isApng = false);
        return;
        }
    }
    int64_t now = J2C_millis();
    if (((self->apngIndex >= J2CList_size(self->apngFrames)) || (self->apngIndex >= J2CList_size(self->apngDelays)))) {
        {
        (self->apngIndex = 0);
        }
    }
    int32_t delay = J2C_unboxi(J2CList_get(self->apngDelays, self->apngIndex));
    if (((now - self->lastFrameTime) < delay)) {
        {
        return;
        }
    }
    (self->lastFrameTime = now);
    int8_t * frameData = ((int8_t *)(J2CList_get(self->apngFrames, self->apngIndex)));
    Bitmap * frame = BitmapFactory_decodeByteArray(frameData, 0, J2C_ALEN(frameData), NULL);
    if ((frame == NULL)) {
        {
        (self->isApng = false);
        return;
        }
    }
    if ((self->tex == NULL)) {
        (self->tex = J2C_NEWARR(int32_t, 1));
    }
    (self->textureCreated = AndroidGLTexture_uploadFrame(self, gl, frame, self->isSmooth));
    Bitmap_destroy(frame);                                  /* a textura ja tem a copia */
    (self->apngIndex++);
    if ((self->apngIndex >= J2CList_size(self->apngFrames))) {
        {
        (self->apngIndex = 0);
        (self->currentLoop++);
        if (((self->loopCount != 0) && (self->currentLoop >= self->loopCount))) {
            {
            (self->isApng = false);
            return;
            }
        }
        }
    }
}

/* parcial: 4 TODO */
bool AndroidGLTexture_initVideo(AndroidGLTexture *self, GL10 * gl, int8_t * bArr, int32_t offset, int32_t length, int32_t kind, bool smooth) {
    if (!AndroidGLTexture_isVideoSupported()) {
        Log_w(AndroidGLTexture_TAG, J2C_concat(J2C_concat("video (", FormatDetector_name(kind)), "): build sem FFmpeg, ignorado"));
        return false;
    }
    TcbVTex * v = tcb_vtex_open(bArr + offset, length);
    if (!v) return false;
    int w = 0, h = 0;
    const uint32_t * px = tcb_vtex_frame(v, true, &w, &h);
    Bitmap * b = px ? Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888) : NULL;
    if (!b) { tcb_vtex_close(v); return false; }
    memcpy(b->pixels, px, (size_t)w * h * 4);
    if (self->tex == NULL) self->tex = J2C_NEWARR(int32_t, 1);
    self->isSmooth = smooth;
    self->textureCreated = AndroidGLTexture_loadTexture__1(self, gl, b, smooth);
    Bitmap_destroy(b);
    if (!self->textureCreated) { tcb_vtex_close(v); return false; }
    self->video = (VideoTexture *)v;                           /* no port, o campo guarda o decodificador proprio */
    self->isVideo = true;
    if (Utility_GIFtex != NULL) J2CList_add(Utility_GIFtex, (void *)(self));
    return true;
}

/* completo: 0 TODO */
void AndroidGLTexture_updateVideoFrame(AndroidGLTexture *self, GL10 * gl) {
    if (gl == NULL) return;
    if (self->video == NULL) { self->isVideo = false; return; }
    bool used = self->usedThisFrame;
    self->usedThisFrame = false;
    int w = 0, h = 0;
    const uint32_t * px = tcb_vtex_frame((TcbVTex *)self->video, used, &w, &h);
    if (!px) return;                                           /* quadro igual ao anterior, ou textura fora da tela */
    Bitmap * b = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    if (!b) return;
    memcpy(b->pixels, px, (size_t)w * h * 4);
    AndroidGLTexture_uploadFrame(self, gl, b, self->isSmooth);
    Bitmap_destroy(b);
}

/* completo: 0 TODO */
void AndroidGLTexture_pauseVideo(AndroidGLTexture *self) {
    if (self->video != NULL) tcb_vtex_pause((TcbVTex *)self->video, true);
}

/* completo: 0 TODO */
void AndroidGLTexture_resumeVideo(AndroidGLTexture *self) {
    if (self->video != NULL) tcb_vtex_pause((TcbVTex *)self->video, false);
}

/* completo: 0 TODO */
void AndroidGLTexture_releaseVideo(AndroidGLTexture *self, bool glValid) {
    (void)glValid;
    if (self->video != NULL) { tcb_vtex_close((TcbVTex *)self->video); self->video = NULL; }
    self->isVideo = false;
}

/* completo: 0 TODO */
bool AndroidGLTexture_uploadFrame(AndroidGLTexture *self, GL10 * gl, Bitmap * frame, bool smooth) {
    if ((frame == NULL)) {
        return false;
    }
    if ((self->tex == NULL)) {
        (self->tex = J2C_NEWARR(int32_t, 1));
    }
    if ((self->tex[0] != 0)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        GL10 * g = AndroidGLTexture_glFor(gl);
        if ((g == NULL)) {
            return false;
        }
        glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
        GLUtils_texImage2D(3553, 0, frame, 0);
        (self->width = Bitmap_getWidth(frame));
        (self->height = Bitmap_getHeight(frame));
        return true;
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    return AndroidGLTexture_loadTexture__1(self, gl, frame, smooth);
}

/* completo: 0 TODO */
bool AndroidGLTexture_loadTexture__0(AndroidGLTexture *self, int32_t i, int32_t i2, int32_t i3, int32_t i4, bool z) {
    if ((touhouflowerstap_privData != NULL)) {
        {
        (self->tex[0] = a_loadTexture(touhouflowerstap_privData, i, i2, (-15), i3, i4, z));
        if ((self->tex[0] != 0)) {
            {
            (self->width = i3);
            (self->height = i4);
            return true;
            }
        }
        (self->width = 0);
        (self->height = 0);
        }
    }
    return false;
}

/* completo: 0 TODO */
bool AndroidGLTexture_loadTexture__1(AndroidGLTexture *self, GL10 * gl10, Bitmap * bitmap, bool smooth) {
    if ((bitmap == NULL)) {
        return false;
    }
    (self->width = Bitmap_getWidth(bitmap));
    (self->height = Bitmap_getHeight(bitmap));
    GL10 * g = AndroidGLTexture_glFor(gl10);
    if ((g == NULL)) {
        {
        Log_e(AndroidGLTexture_TAG, "loadTexture: sem GL disponivel");
        return false;
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    glGenTextures(1, (GLuint *)self->tex);
    glBindTexture(GL_TEXTURE_2D, (GLuint)self->tex[0]);
    float filter = (smooth ? 9729 : 9728);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GLUtils_texImage2D(3553, 0, bitmap, 0);
    return true;
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
bool AndroidGLTexture_loadTexture__2(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr) {
    bool volatile ok;
    Bitmap * volatile bitmap = NULL;
    (self->tex[0] = 0);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (bitmap = BitmapFactory_decodeByteArray(bArr, 0, J2C_ALEN(bArr), NULL));
            (ok = AndroidGLTexture_loadTexture__1(self, gl10, bitmap, true));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(AndroidGLTexture_TAG, J2C_concat("loadTexture(byte[]): ", J2C_ex_toString(e)));
                (ok = false);
            } else {
                if ((bitmap != NULL)) {
                    Bitmap_recycle(bitmap);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((bitmap != NULL)) {
                Bitmap_recycle(bitmap);
            }
        }
    }
    return ok;
}

/* parcial: 3 TODO */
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

/* completo: 0 TODO */
bool AndroidGLTexture_loadTexture__4(AndroidGLTexture *self, GL10 * gl10, int8_t * bArr, int32_t i, int32_t i2, bool z) {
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
    bool volatile ok = false;
    Bitmap * volatile bitmap = NULL;
    (self->tex[0] = 0);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (bitmap = BitmapFactory_decodeByteArray(bArr, i, i2, NULL));
            (ok = AndroidGLTexture_loadTexture__1(self, gl10, bitmap, z));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(AndroidGLTexture_TAG, J2C_concat("loadTexture(byte[],...): ", J2C_ex_toString(e)));
            } else {
                if ((bitmap != NULL)) {
                    Bitmap_recycle(bitmap);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((bitmap != NULL)) {
                Bitmap_recycle(bitmap);
            }
        }
    }
    return ok;
}

/* completo: 0 TODO */
GL10 * AndroidGLTexture_glFor(GL10 * gl) {
    if ((gl != NULL)) {
        return gl;
    }
    return (AndroidGLRender_isDeviceSupportGLES2() ? GL20_new() : NULL);
}

/* completo: 0 TODO */
void AndroidGLTexture_Dispose(AndroidGLTexture *self, GL10 * gl10) {
    AndroidGLTexture_releaseVideo(self, true);
    if (self->decoder != NULL) {                              /* quadros do GIF: o port em C nao tem coletor de lixo */
        for (int i = 0; i < J2CList_size(self->decoder->frames); i++) Bitmap_destroy((Bitmap *)J2CList_get(self->decoder->frames, i));
        J2CList_clear(self->decoder->frames);
        self->decoder = NULL;
    }
    /* J2C_REVIEW: try/catch aproximado */
    if ((self->tex[0] != 0)) {
        {
        GL10 * g = AndroidGLTexture_glFor(gl10);
        if ((g != NULL)) {
            glDeleteTextures(1, (const GLuint *)self->tex);
        }
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    (self->tex[0] = 0);
    (self->width = 0);
    (self->height = 0);
    (self->isGif = false);
    (self->isApng = false);
    (self->isVideo = false);
    (self->textureCreated = false);
}

/* completo: 0 TODO */
int32_t AndroidGLTexture_GetHeight(AndroidGLTexture *self) {
    return self->height;
}

/* completo: 0 TODO */
int32_t AndroidGLTexture_GetImage(AndroidGLTexture *self) {
    if ((self->video != NULL)) {
        (self->usedThisFrame = true);
    }
    return self->tex[0];
}

/* completo: 0 TODO */
int32_t AndroidGLTexture_GetWidth(AndroidGLTexture *self) {
    return self->width;
}

/* parcial: 1 TODO */
const char * AndroidGLTexture_calculateBitmapHash(Bitmap * bitmap) {
    ByteArrayOutputStream * stream = ByteArrayOutputStream_new();
    J2C_TODO("API externa sem esse metodo", "Bitmap.compress");
    int8_t * byteArray = ByteArrayOutputStream_toByteArray(stream);
    return Str_valueOfObj((const void *)(J2C_TODO("Arrays.hashCode")));
}

/* completo: 0 TODO */
const char * AndroidGLTexture_calculateHash(int8_t * byteArray) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return Str_valueOfObj((const void *)(J2C_TODO("Arrays.hashCode")));
    return "";
}

void AndroidGLTexture__clinit(void) {
    AndroidGLTexture_TAG = "AndroidGLTexture";
    AndroidGLTexture__registry = J2CList_new();
}

