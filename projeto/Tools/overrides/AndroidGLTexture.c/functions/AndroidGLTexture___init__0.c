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
