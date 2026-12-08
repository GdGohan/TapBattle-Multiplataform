/* j2c v4: NinePatchLoader */
#include "j2c_all.h"

void NinePatchLoader___init(NinePatchLoader *self) {
    if (!self) return;
}

NinePatchLoader *NinePatchLoader_new(void) {
    NinePatchLoader *self = (NinePatchLoader *)J2C_OBJECT_CALLOC(1, sizeof(NinePatchLoader));
    if (!self) return NULL;
    self->__cls = NinePatchLoader_CLSID;
    NinePatchLoader___init(self);
    return self;
}

/* parcial: 5 TODO */
NinePatchDrawable * NinePatchLoader_load(Context * ctx, int32_t rawResId) {
    int8_t * pngData = NinePatchLoader_readAll(ctx, rawResId);
    if ((pngData == NULL)) {
        return NULL;
    }
    Bitmap * bmp = BitmapFactory_decodeByteArray(pngData, 0, J2C_ALEN(pngData), NULL);
    int8_t * chunk = NinePatchLoader_findChunk(pngData);
    if (((chunk == NULL) || (!J2C_TODO("metodo de objeto sem tipo", "isNinePatchChunk")))) {
        {
        return NULL;
        }
    }
    return J2C_TODO("new de classe externa", "NinePatchDrawable");
}

/* parcial: 5 TODO */
NinePatchDrawable * NinePatchLoader_loadFromFile(Context * ctx, File * file) {
    /* J2C_REVIEW: try/catch aproximado */
    {
        FileInputStream * fis = FileInputStream_new(file);
        int8_t * pngData = J2C_NEWARR(int8_t, ((int32_t)(File_length(file))));
        int32_t read = InputStream_readArray(&fis->in, (uint8_t *)pngData);
        if ((read <= 0)) {
            NinePatchDrawable * j2c_return_1 = NULL;
            FileInputStream_close(fis);
            return j2c_return_1;
        }
        Bitmap * bmp = BitmapFactory_decodeByteArray(pngData, 0, J2C_ALEN(pngData), NULL);
        int8_t * chunk = NinePatchLoader_findChunk(pngData);
        if (((chunk == NULL) || (!J2C_TODO("metodo de objeto sem tipo", "isNinePatchChunk")))) {
            NinePatchDrawable * j2c_return_2 = NULL;
            FileInputStream_close(fis);
            return j2c_return_2;
        }
        NinePatchDrawable * j2c_return_3 = J2C_TODO("new de classe externa", "NinePatchDrawable");
        FileInputStream_close(fis);
        return j2c_return_3;
        FileInputStream_close(fis);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* parcial: 2 TODO */
int8_t * NinePatchLoader_readAll(Context * ctx, int32_t resId) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            InputStream * is = J2C_TODO("metodo de objeto sem tipo", "openRawResource");
            ByteArrayOutputStream * bos = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, 4096);
            int32_t volatile n;
            while (((n = InputStream_readArray(is, buf)) > 0)) {
                ByteArrayOutputStream_write(bos, buf, 0, n);
            }
            int8_t * j2c_return_2 = ByteArrayOutputStream_toByteArray(bos);
            ByteArrayOutputStream_close(bos);
            InputStream_close(is);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            ByteArrayOutputStream_close(bos);
            InputStream_close(is);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * NinePatchLoader_findChunk(int8_t * png) {
    int8_t * npTc = J2C_ARRLIT(int8_t, 4, 'n', 'p', 'T', 'c');
    int32_t idx = NinePatchLoader_indexOf(png, npTc);
    if ((idx < 0)) {
        return NULL;
    }
    int32_t length = NinePatchLoader_readInt(png, (idx - 4));
    int32_t start = (idx + 4);
    int32_t end = (start + length);
    if ((end > J2C_ALEN(png))) {
        return NULL;
    }
    return (int8_t *)J2C_arrcopyRange(png, start, end, sizeof(int8_t));
}

/* completo: 0 TODO */
int32_t NinePatchLoader_indexOf(int8_t * data, int8_t * pattern) {
    for (int32_t i = 0; (i < (J2C_ALEN(data) - J2C_ALEN(pattern))); (i++)) {
        {
        bool ok = true;
        for (int32_t j = 0; (j < J2C_ALEN(pattern)); (j++)) {
            {
            if ((data[(i + j)] != pattern[j])) {
                {
                (ok = false);
                break;
                }
            }
            }
        }
        if (ok) {
            return i;
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t NinePatchLoader_readInt(int8_t * data, int32_t off) {
    return (((((data[off] & 0xFF) << 24) | ((data[(off + 1)] & 0xFF) << 16)) | ((data[(off + 2)] & 0xFF) << 8)) | (data[(off + 3)] & 0xFF));
}

