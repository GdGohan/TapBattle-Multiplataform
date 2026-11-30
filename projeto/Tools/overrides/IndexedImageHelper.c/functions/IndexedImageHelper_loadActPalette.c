int32_t * IndexedImageHelper_loadActPalette(File * actFile) {
    int8_t * data = J2C_NEWARR(int8_t, ((int32_t)(File_length(actFile))));
    /* J2C_REVIEW: try/catch aproximado */
    {
        FileInputStream * fis = FileInputStream_new(actFile);
        if ((InputStream_readArray(&fis->in, (uint8_t *)data) != J2C_ALEN(data))) {
            {
            /* throw J2C_TODO("new de classe externa", "IOException") */
            }
        }
        FileInputStream_close(fis);
    }
    if ((J2C_ALEN(data) < 768)) {
        /* throw J2C_TODO("new de classe externa", "IOException") */
    }
    int32_t colors = 256;
    if ((J2C_ALEN(data) >= 770)) {
        {
        int32_t declared = (((data[768] & 0xFF) << 8) | (data[769] & 0xFF));
        if (((declared > 0) && (declared <= 256))) {
            (colors = declared);
        }
        }
    }
    int32_t * palette = J2C_NEWARR(int32_t, colors);
    for (int32_t i = 0; (i < colors); (i++)) {
        {
        int32_t r = (data[(i * 3)] & 0xFF);
        int32_t g = (data[((i * 3) + 1)] & 0xFF);
        int32_t b = (data[((i * 3) + 2)] & 0xFF);
        (palette[((colors - 1) - i)] = (((0xFF000000 | (r << 16)) | (g << 8)) | b));
        }
    }
    return palette;
}
