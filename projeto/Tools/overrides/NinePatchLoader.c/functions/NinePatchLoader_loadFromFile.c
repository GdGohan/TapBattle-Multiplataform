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
