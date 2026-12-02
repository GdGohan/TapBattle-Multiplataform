PngIndexData * IndexedImageHelper_parsePngIndexed(int8_t * data) {
    if ((J2C_ALEN(data) < 24)) {
        return NULL;
    }
    int8_t * pngSig = J2C_ARRLIT(int8_t, 8, ((int8_t)(0x89)), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A);
    for (int32_t i = 0; (i < 8); (i++)) {
        if ((data[i] != pngSig[i])) {
            return NULL;
        }
    }
    DataInputStream * dis = DataInputStream_new(J2C_TODO("new de classe externa", "ByteArrayInputStream"));
    J2C_TODO("API externa sem esse metodo", "DataInputStream.skipBytes");
    int32_t width = 0;
    int32_t height = 0;
    int32_t bitDepth = 0;
    int32_t colorType = (-1);
    int32_t * palette = NULL;
    int8_t * trns = NULL;
    J2CList * idat = J2CList_new();
    while ((J2C_TODO("API externa sem esse metodo", "DataInputStream.available") > 0)) {
        {
        int32_t len = DataInputStream_readInt(dis);
        int8_t * type = J2C_NEWARR(int8_t, 4);
        DataInputStream_readFullyAll(dis, type);
        const char * t = Str_fromBytes(type);
        int8_t * chunk = J2C_NEWARR(int8_t, len);
        DataInputStream_readFullyAll(dis, chunk);
        DataInputStream_readInt(dis);
        if (Str_eq(t, "IHDR")) {
            {
            (width = IndexedImageHelper_readIntBE(chunk, 0));
            (height = IndexedImageHelper_readIntBE(chunk, 4));
            (bitDepth = (chunk[8] & 0xFF));
            (colorType = (chunk[9] & 0xFF));
            if ((colorType != 3)) {
                return NULL;
            }
            }
        } else if (Str_eq(t, "PLTE")) {
            {
            int32_t colors = (J2C_ALEN(chunk) / 3);
            (palette = J2C_NEWARR(int32_t, colors));
            for (int32_t i = 0; (i < colors); (i++)) {
                {
                int32_t r = (chunk[(i * 3)] & 0xFF);
                int32_t g = (chunk[((i * 3) + 1)] & 0xFF);
                int32_t b = (chunk[((i * 3) + 2)] & 0xFF);
                (palette[i] = (((0xFF000000 | (r << 16)) | (g << 8)) | b));
                }
            }
            }
        } else if (Str_eq(t, "tRNS")) {
            {
            (trns = chunk);
            }
        } else if (Str_eq(t, "IDAT")) {
            {
            J2CList_add(idat, (void *)(chunk));
            }
        } else if (Str_eq(t, "IEND")) {
            {
            break;
            }
        }
        }
    }
    if (((palette == NULL) || (J2CList_size(idat) == 0))) {
        return NULL;
    }
    if ((trns != NULL)) {
        {
        for (int32_t i = 0; ((i < J2C_ALEN(trns)) && (i < J2C_ALEN(palette))); (i++)) {
            {
            (palette[i] = (((trns[i] & 0xFF) << 24) | (palette[i] & 0x00FFFFFF)));
            }
        }
        }
    }
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(idat); j2c_iNone++) {
        int8_t * c = (int8_t *)J2CList_get(idat, j2c_iNone);
        ByteArrayOutputStream_writeArray(baos, c);
    }
    int8_t * raw;
    /* J2C_REVIEW: try/catch aproximado */
    {
        InflaterInputStream * inf = J2C_TODO("new de classe externa", "InflaterInputStream");
        (raw = J2C_TODO("metodo de objeto externo", "InflaterInputStream.readAllBytes"));
        J2C_TODO("close de recurso sem stub", "InflaterInputStream");
    }
    if (((((bitDepth != 1) && (bitDepth != 2)) && (bitDepth != 4)) && (bitDepth != 8))) {
        /* throw J2C_TODO("new de classe externa", "IOException") */
    }
    int32_t stride = (((width * bitDepth) + 7) / 8);
    int32_t * indices = J2C_NEWARR(int32_t, (width * height));
    int8_t * prev = J2C_NEWARR(int8_t, stride);
    int8_t * curr = J2C_NEWARR(int8_t, stride);
    int32_t srcPos = 0;
    int32_t bpp = 1;
    int32_t mask = ((1 << bitDepth) - 1);
    for (int32_t y = 0; (y < height); (y++)) {
        {
        int32_t filter = (raw[(srcPos++)] & 0xFF);
        J2C_arrfill;
        J2C_arraycopy(raw, srcPos, curr, 0, stride, sizeof(*(curr)));
        (srcPos += stride);
        switch (filter) {
        case 0:
            break;
        case 1:
            for (int32_t i = bpp; (i < stride); (i++)) {
                (curr[i] = ((int8_t)(((curr[i] + curr[(i - bpp)]) & 0xFF))));
            }
            break;
        case 2:
            for (int32_t i = 0; (i < stride); (i++)) {
                (curr[i] = ((int8_t)(((curr[i] + prev[i]) & 0xFF))));
            }
            break;
        case 3:
            for (int32_t i = 0; (i < stride); (i++)) {
                {
                int32_t left = ((i >= bpp) ? (curr[(i - bpp)] & 0xFF) : 0);
                int32_t up = (prev[i] & 0xFF);
                (curr[i] = ((int8_t)(((curr[i] + ((left + up) >> 1)) & 0xFF))));
                }
            }
            break;
        case 4:
            for (int32_t i = 0; (i < stride); (i++)) {
                {
                int32_t a = ((i >= bpp) ? (curr[(i - bpp)] & 0xFF) : 0);
                int32_t b = (prev[i] & 0xFF);
                int32_t c = ((i >= bpp) ? (prev[(i - bpp)] & 0xFF) : 0);
                int32_t p = ((a + b) - c);
                int32_t pa = fabs((p - a));
                int32_t pb = fabs((p - b));
                int32_t pc = fabs((p - c));
                int32_t pr = (((pa <= pb) && (pa <= pc)) ? a : ((pb <= pc) ? b : c));
                (curr[i] = ((int8_t)(((curr[i] + pr) & 0xFF))));
                }
            }
            break;
        default:
            break;
            /* throw J2C_TODO("new de classe externa", "IOException") */
        }
        int32_t bitPos = 0;
        for (int32_t x = 0; (x < width); (x++)) {
            {
            int32_t byteIndex = (bitPos / 8);
            int32_t shift = ((8 - bitDepth) - (bitPos % 8));
            (indices[((y * width) + x)] = ((curr[byteIndex] >> shift) & mask));
            (bitPos += bitDepth);
            }
        }
        J2C_arraycopy(curr, 0, prev, 0, stride, sizeof(*(prev)));
        }
    }
    PngIndexData * out = PngIndexData_new();
    (out->width = width);
    (out->height = height);
    (out->palette = palette);
    (out->indices = indices);
    return out;
}
