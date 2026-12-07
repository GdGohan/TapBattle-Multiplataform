/* j2c v4: IndexedImageHelper */
#include "j2c_all.h"

void IndexedImageHelper___init(IndexedImageHelper *self) {
    if (!self) return;
}

IndexedImageHelper *IndexedImageHelper_new(void) {
    IndexedImageHelper *self = (IndexedImageHelper *)J2C_OBJECT_CALLOC(1, sizeof(IndexedImageHelper));
    if (!self) return NULL;
    self->__cls = IndexedImageHelper_CLSID;
    IndexedImageHelper___init(self);
    return self;
}

/* completo: 0 TODO */
Bitmap * IndexedImageHelper_loadWithPalette(int8_t * imageData, File * paletteDir, int32_t paletteIndex) {
    Bitmap * src = BitmapFactory_decodeByteArray(imageData, 0, J2C_ALEN(imageData), NULL);
    if ((src == NULL)) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("Invalid image"))))) return (Bitmap *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if (Utility_DebugMode2()) {
        IndexedImageHelper_savePreview("original_", src, paletteDir, paletteIndex);
    }
    int32_t * externalPalette;
    PaletteConfig * cfg = IndexedImageHelper_loadPaletteConfig(paletteDir);
    if ((cfg->useGlobal && (!J2CList_containsK(cfg->excluded, ((const void *)(Str_valueOfI(paletteIndex))), J2C_K_STR)))) {
        {
        (externalPalette = IndexedImageHelper_loadPalette__1(paletteDir, ""));
        }
    } else {
        {
        (externalPalette = IndexedImageHelper_loadPalette__0(paletteDir, paletteIndex));
        }
    }
    PngIndexData * pngData = IndexedImageHelper_parsePngIndexed(imageData);
    if ((pngData != NULL)) {
        {
        if ((externalPalette == NULL)) {
            return src;
        }
        Bitmap * out = IndexedImageHelper_applyActPalette(pngData->indices, pngData->width, pngData->height, externalPalette);
        if (Utility_DebugMode2()) {
            IndexedImageHelper_savePreview("final_", out, paletteDir, paletteIndex);
        }
        return out;
        }
    }
    IndexData * data = IndexedImageHelper_createIndex(src, paletteDir, paletteIndex);
    if ((externalPalette == NULL)) {
        return src;
    }
    Bitmap * out = IndexedImageHelper_applyPalette(data->indexBitmap, externalPalette, data->basePalette);
    if (Utility_DebugMode2()) {
        IndexedImageHelper_savePreview("final_", out, paletteDir, paletteIndex);
    }
    Bitmap_recycle(src);
    Bitmap_recycle(data->indexBitmap);
    return out;
}

/* parcial: 2 TODO */
Bitmap * IndexedImageHelper_applyShadow(Bitmap * src) {
    int32_t w = Bitmap_getWidth(src);
    int32_t h = Bitmap_getHeight(src);
    int32_t shadowHeight = (h / 2);
    Bitmap * out = Bitmap_createBitmap(w, (h + shadowHeight), Bitmap_Config_ARGB_8888);
    Canvas * canvas = Canvas_new(out);
    Canvas_drawBitmap(canvas, src, 0, 0, NULL);
    Paint * paint = Paint_new(Paint_ANTI_ALIAS_FLAG);
    ColorMatrix * cm = J2C_TODO("new de classe externa", "ColorMatrix");
    Paint_setColorFilter(paint, ColorMatrixColorFilter_new(cm));
    Matrix * m = J2C_TODO("new de classe externa", "Matrix");
    Matrix_postScale(m, 1, (-1));
    Matrix_postTranslate(m, 0, (h * 2));
    Canvas_save(canvas);
    Canvas_translate(canvas, 0, (h + (shadowHeight / 2)));
    Canvas_drawBitmapMatrix(canvas, src, m, paint);
    Canvas_restore(canvas);
    return out;
}

/* completo: 0 TODO */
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
    DataInputStream * dis = DataInputStream_new(ByteArrayInputStream_new(data));
    DataInputStream_skipBytes(dis, 8);
    int32_t width = 0;
    int32_t height = 0;
    int32_t bitDepth = 0;
    int32_t colorType = (-1);
    int32_t * palette = NULL;
    int8_t * trns = NULL;
    J2CList * idat = J2CList_new();
    while ((DataInputStream_available(dis) > 0)) {
        {
        int32_t len = DataInputStream_readInt(dis);
        int8_t * type = J2C_NEWARR(int8_t, 4);
        DataInputStream_readFullyAll(dis, type);
        const char * t = J2C_strFromBytesCS(type, 0, 0x7FFFFFFF, "ASCII");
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
    int8_t * volatile raw;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            InflaterInputStream * inf = InflaterInputStream_new(ByteArrayInputStream_new(ByteArrayOutputStream_toByteArray(baos)));
            (raw = InputStream_readAllBytes(((InputStream *)(inf))));
            InflaterInputStream_close(inf);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    if (((((bitDepth != 1) && (bitDepth != 2)) && (bitDepth != 4)) && (bitDepth != 8))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Unsupported bitDepth ", Str_valueOfI((int32_t)(bitDepth)))))))) return (PngIndexData *)0;   /* ninguem captura: sai como o Java (sem o crash) */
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
        ({ __typeof__(curr) j2c_fa = (curr); __typeof__(*j2c_fa) j2c_fv = (((int8_t)(0))); if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (0), (J2C_ALEN(j2c_fa)), &j2c_fv); });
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
                int32_t pa = J2C_absI((p - a));
                int32_t pb = J2C_absI((p - b));
                int32_t pc = J2C_absI((p - c));
                int32_t pr = (((pa <= pb) && (pa <= pc)) ? a : ((pb <= pc) ? b : c));
                (curr[i] = ((int8_t)(((curr[i] + pr) & 0xFF))));
                }
            }
            break;
        default:
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Unsupported filter ", Str_valueOfI((int32_t)(filter)))))))) return (PngIndexData *)0;   /* ninguem captura: sai como o Java (sem o crash) */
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

/* completo: 0 TODO */
int32_t IndexedImageHelper_readIntBE(int8_t * b, int32_t off) {
    return (((((b[off] & 0xFF) << 24) | ((b[(off + 1)] & 0xFF) << 16)) | ((b[(off + 2)] & 0xFF) << 8)) | (b[(off + 3)] & 0xFF));
}

/* parcial: 2 TODO */
IndexData * IndexedImageHelper_createIndex(Bitmap * src, File * paletteDir, int32_t paletteIndex) {
    int32_t w = Bitmap_getWidth(src);
    int32_t h = Bitmap_getHeight(src);
    int32_t * pixels = J2C_NEWARR(int32_t, (w * h));
    Bitmap_getPixels(src, pixels, 0, w, 0, 0, w, h);
    J2CMap * map = J2CMap_new();
    int32_t * indexPixels = J2C_NEWARR(int32_t, J2C_ALEN(pixels));
    for (int32_t i = 0; (i < J2C_ALEN(pixels)); (i++)) {
        {
        int32_t color = (pixels[i] & 0x00FFFFFF);
        int32_t pixel = pixels[i];
        int32_t alpha = (((uint32_t)(intptr_t)(pixel) >> (24)) & 0xFF);
        int32_t rgb = (pixel & 0x00FFFFFF);
        void * idx = ((void *)(J2CMap_get(map, ((const void *)&(int32_t){(int32_t)(rgb)}))));
        if ((idx == NULL)) {
            {
            (idx = J2CMap_size(map));
            J2CMap_putK(map, ((const void *)(J2C_box(rgb))), (void *)(idx), J2C_K_INT);
            }
        }
        (indexPixels[i] = (IndexedImageHelper_encodeIndex(idx) | (alpha << 24)));
        }
    }
    File * f = File_new2(paletteDir, J2C_concat(J2C_concat("base_palette_", Str_valueOfI((int32_t)(paletteIndex))), ".png"));
    int32_t colorCount = 0;
    int32_t * basePalette = NULL;
    if ((!File_exists(f))) {
        {
        (colorCount = J2CMap_size(map));
        (basePalette = J2C_NEWARR(int32_t, colorCount));
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2C_TODO("LinkedHashMap.entrySet")); j2c_iNone++) {
            Entry * e = (Entry *)J2CList_get(J2C_TODO("LinkedHashMap.entrySet"), j2c_iNone);
            {
            (basePalette[J2C_TODO("metodo inexistente", "Entry.getValue")] = ((intptr_t)(0xFF000000) | (intptr_t)(J2C_TODO("metodo inexistente", "Entry.getKey"))));
            }
        }
        IndexedImageHelper_savePalette(basePalette, f, paletteIndex);
        }
    }
    Bitmap * indexBmp = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    Bitmap_setPixels(indexBmp, indexPixels, 0, w, 0, 0, w, h);
    IndexData * data = IndexData_new();
    (data->indexBitmap = indexBmp);
    (data->basePalette = NULL);
    (data->colorCount = colorCount);
    return data;
}

/* parcial: 1 TODO */
void IndexedImageHelper_savePalette(int32_t * palette, File * f, int32_t index) {
    if ((!File_exists(File_getParentFile(f)))) {
        File_mkdirs(File_getParentFile(f));
    }
    if (File_exists(f)) {
        return;
    }
    int32_t cols = 256;
    int32_t rows = ((int32_t)(ceil((J2C_ALEN(palette) / ((float)(cols))))));
    Bitmap * bmp = Bitmap_createBitmap(cols, rows, Bitmap_Config_ARGB_8888);
    int32_t * pixels = J2C_NEWARR(int32_t, (cols * rows));
    ({ __typeof__(pixels) j2c_fa = (pixels); __typeof__(*j2c_fa) j2c_fv = (0x00000000); if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (0), (J2C_ALEN(j2c_fa)), &j2c_fv); });
    for (int32_t i = 0; (i < J2C_ALEN(palette)); (i++)) {
        {
        (pixels[i] = palette[i]);
        }
    }
    Bitmap_setPixels(bmp, pixels, 0, cols, 0, 0, cols, rows);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(f);
        J2C_TODO("API externa sem esse metodo", "Bitmap.compress");
        FileOutputStream_close(fos);
    }
    Bitmap_recycle(bmp);
}

/* completo: 0 TODO */
int32_t * IndexedImageHelper_loadPalette__0(File * dir, int32_t index) {
    return IndexedImageHelper_loadPalette__1(dir, J2C_concat("_", Str_valueOfI(index)));
}

/* completo: 0 TODO */
int32_t * IndexedImageHelper_loadPalette__1(File * dir, const char * index) {
    File * txt = File_new2(dir, J2C_concat(J2C_concat("palette", index), ".txt"));
    if (File_exists(txt)) {
        return IndexedImageHelper_loadTextPalette(txt);
    }
    File * png = File_new2(dir, J2C_concat(J2C_concat("palette", index), ".png"));
    if (File_exists(png)) {
        return IndexedImageHelper_loadPaletteFromPng(dir, index, "");
    }
    File * act = File_new2(dir, J2C_concat(J2C_concat("palette", index), ".act"));
    if (File_exists(act)) {
        {
        int32_t * pal = IndexedImageHelper_loadActPalette(act);
        IndexedImageHelper_saveActAsText(pal, txt);
        return pal;
        }
    }
    return NULL;
}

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

/* completo: 0 TODO */
Bitmap * IndexedImageHelper_applyPalette(Bitmap * indexMap, int32_t * palette, int32_t * basePalette) {
    int32_t w = Bitmap_getWidth(indexMap);
    int32_t h = Bitmap_getHeight(indexMap);
    int32_t * pixels = J2C_NEWARR(int32_t, (w * h));
    Bitmap_getPixels(indexMap, pixels, 0, w, 0, 0, w, h);
    for (int32_t i = 0; (i < J2C_ALEN(pixels)); (i++)) {
        {
        int32_t pixel = pixels[i];
        int32_t alpha = (((uint32_t)(intptr_t)(pixel) >> (24)) & 0xFF);
        int32_t idx = IndexedImageHelper_decodeIndex(pixel);
        if ((idx < J2C_ALEN(palette))) {
            {
            (pixels[i] = ((alpha << 24) | (palette[idx] & 0x00FFFFFF)));
            }
        } else if ((basePalette != NULL)) {
            {
            int32_t base = basePalette[J2C_minI(idx, (J2C_ALEN(basePalette) - 1))];
            (pixels[i] = ((alpha << 24) | (base & 0x00FFFFFF)));
            }
        }
        }
    }
    Bitmap * out = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    Bitmap_setPixels(out, pixels, 0, w, 0, 0, w, h);
    return out;
}

/* completo: 0 TODO */
Bitmap * IndexedImageHelper_applyActPalette(int32_t * indices, int32_t w, int32_t h, int32_t * actPalette) {
    int32_t * pixels = J2C_NEWARR(int32_t, (w * h));
    for (int32_t i = 0; (i < J2C_ALEN(pixels)); (i++)) {
        {
        int32_t idx = indices[i];
        if (((idx <= 0) || (idx >= J2C_ALEN(actPalette)))) {
            {
            (pixels[i] = 0x00000000);
            }
        } else {
            {
            (pixels[i] = (0xFF000000 | (actPalette[idx] & 0x00FFFFFF)));
            }
        }
        }
    }
    Bitmap * bmp = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    Bitmap_setPixels(bmp, pixels, 0, w, 0, 0, w, h);
    return bmp;
}

/* parcial: 3 TODO */
void IndexedImageHelper_saveActAsText(int32_t * palette, File * txtFile) {
    if ((!File_exists(File_getParentFile(txtFile)))) {
        File_mkdirs(File_getParentFile(txtFile));
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * pw = J2C_TODO("new de classe externa", "PrintWriter");
        for (int32_t i = 0; (i < J2C_ALEN(palette)); (i++)) {
            {
            int32_t c = palette[i];
            int32_t r = ((c >> 16) & 0xFF);
            int32_t g = ((c >> 8) & 0xFF);
            int32_t b = (c & 0xFF);
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            }
        }
        J2C_TODO("close de recurso sem stub", "PrintWriter");
    }
}

/* completo: 0 TODO */
int32_t * IndexedImageHelper_loadTextPalette(File * txtFile) {
    J2CList * list = J2CList_new();
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txtFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(br)) != NULL)) {
            {
            (line = Str_trim(line));
            if ((Str_isEmpty(line) || Str_startsWith(line, "#"))) {
                continue;
            }
            const char * * parts = Str_split(line, ":");
            if ((J2C_ALEN(parts) != 2)) {
                continue;
            }
            const char * hex = Str_trim(parts[1]);
            int32_t rgb = ((int32_t)(J2C_parseIntRadix((const char *)(hex), (int32_t)(16))));
            J2CList_add(list, J2C_box((0xFF000000 | rgb)));
            }
        }
        BufferedReader_close(br);
    }
    int32_t * palette = J2C_NEWARR(int32_t, J2CList_size(list));
    for (int32_t i = 0; (i < J2C_ALEN(palette)); (i++)) {
        (palette[i] = J2C_unboxi(J2CList_get(list, i)));
    }
    return palette;
}

/* completo: 0 TODO */
int32_t * IndexedImageHelper_loadPaletteFromPng(File * dir, const char * index, const char * str) {
    File * f = File_new2(dir, J2C_concat(J2C_concat(J2C_concat(str, "palette"), index), ".png"));
    if ((!File_exists(f))) {
        return NULL;
    }
    Bitmap * bmp = BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL);
    if ((bmp == NULL)) {
        return NULL;
    }
    int32_t w = Bitmap_getWidth(bmp);
    int32_t h = Bitmap_getHeight(bmp);
    int32_t * pal = J2C_NEWARR(int32_t, (w * h));
    Bitmap_getPixels(bmp, pal, 0, w, 0, 0, w, h);
    Bitmap_recycle(bmp);
    for (int32_t i = 0; (i < J2C_ALEN(pal)); (i++)) {
        (pal[i] |= 0xFF000000);
    }
    return pal;
}

/* parcial: 1 TODO */
void IndexedImageHelper_savePreview(const char * prefix, Bitmap * bmp, File * paletteDir, int32_t paletteIndex) {
    if ((!File_exists(paletteDir))) {
        File_mkdirs(paletteDir);
    }
    File * f = File_new2(paletteDir, J2C_concat(J2C_concat(J2C_concat(prefix, "preview_"), Str_valueOfI((int32_t)(paletteIndex))), ".png"));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(f);
        J2C_TODO("API externa sem esse metodo", "Bitmap.compress");
        FileOutputStream_close(fos);
    }
}

/* completo: 0 TODO */
int32_t IndexedImageHelper_encodeIndex(int32_t idx) {
    int32_t r = ((idx >> 16) & 0xFF);
    int32_t g = ((idx >> 8) & 0xFF);
    int32_t b = (idx & 0xFF);
    return (((r << 16) | (g << 8)) | b);
}

/* completo: 0 TODO */
int32_t IndexedImageHelper_decodeIndex(int32_t pixel) {
    return (((((pixel >> 16) & 0xFF) << 16) | (((pixel >> 8) & 0xFF) << 8)) | (pixel & 0xFF));
}

/* completo: 0 TODO */
PaletteConfig * IndexedImageHelper_loadPaletteConfig(File * paletteDir) {
    PaletteConfig * cfg = PaletteConfig_new();
    File * f = File_new2(paletteDir, "palette_config.ini");
    if ((!File_exists(f))) {
        {
        Utility_createFileIfNotExists(paletteDir, "palette_config.ini", J2C_concat("use_global_palette=false\n", "exclude=1,-1"));
        return cfg;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(f));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if ((Str_isEmpty(line) || Str_startsWith(line, "#"))) {
                    continue;
                }
                const char * * kv = Str_splitMax(line, "=", 2);
                if ((J2C_ALEN(kv) != 2)) {
                    continue;
                }
                const char * key = Str_trim(kv[0]);
                const char * value = Str_trim(kv[1]);
                if (Str_eqIC(key, "use_global_palette")) {
                    {
                    (cfg->useGlobal = Str_eqIC(value, "true"));
                    }
                } else if (Str_eqIC(key, "exclude")) {
                    {
                    const char * * names = Str_split(value, ",");
                    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(names); j2c_iNone++) {
                        const char * name = names[j2c_iNone];
                        J2CList_addUniqueK(cfg->excluded, (void *)(J2C_strkeep(Str_trim(name))), J2C_K_STR);
                    }
                    }
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
    return cfg;
}

