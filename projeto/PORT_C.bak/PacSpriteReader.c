/* j2c v4: PacSpriteReader */
#include "j2c_all.h"

J2CMap * PacSpriteReader_cache;
void PacSpriteReader___init(PacSpriteReader *self) {
    if (!self) return;
}

PacSpriteReader *PacSpriteReader_new(void) {
    PacSpriteReader *self = (PacSpriteReader *)J2C_OBJECT_CALLOC(1, sizeof(PacSpriteReader));
    if (!self) return NULL;
    self->__cls = PacSpriteReader_CLSID;
    PacSpriteReader___init(self);
    return self;
}

/* completo: 0 TODO */
Bitmap * PacSpriteReader_getSpriteForSlot(int32_t slot, int32_t sprIndex, int32_t ano, int32_t pat) {
    GlobalWork * gw = Utility_GetGlobalWork();
    TCBManajer * t = GlobalWork_getTCBM(gw);
    int32_t type = t->IDList[slot];
    int32_t id = TCBManajer_LoadData[slot];
    const char * name = j2c_virt_GetResName2_3((void *)(t), gw, type, id);
    const char * key = J2C_concat("slot:", name);
    PacData * d = ((PacData *)(J2CMap_get(PacSpriteReader_cache, ((const void *)(key)))));
    if ((d == NULL)) {
        {
        int8_t * raw = j2c_virt_GetResData2_3((void *)(t), gw, type, id);
        (d = PacSpriteReader_parsePac(raw, true));
        if (((d == NULL) || ((d->cnv == NULL) && (d->dumpSprites == NULL)))) {
            (d = PacSpriteReader_fromDump(J2C_concat(name, ".pac"), d));
        }
        if ((d == NULL)) {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalStateException, (const char *)(J2C_concat(J2C_concat("pac nao encontrado: ", name), ".pac")))))) return (Bitmap *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
        if ((J2CMap_size(PacSpriteReader_cache) > 6)) {
            J2CMap_clear(PacSpriteReader_cache);
        }
        J2CMap_putK(PacSpriteReader_cache, ((const void *)((void *)(J2C_strkeep(key)))), (void *)((void *)(d)), J2C_K_STR);
        }
    }
    return PacSpriteReader_crop(d, sprIndex, ano, pat);
}

/* completo: 0 TODO */
Bitmap * PacSpriteReader_getSpriteForPac(const char * pacName, int32_t sprIndex, int32_t ano, int32_t pat) {
    const char * key = J2C_concat("pac:", pacName);
    PacData * d = ((PacData *)(J2CMap_get(PacSpriteReader_cache, ((const void *)(key)))));
    if ((d == NULL)) {
        {
        int8_t * raw = Utility_readDataRaw(Utility_activ, J2C_concat(pacName, ".pac"));
        bool isChar = Str_matches(pacName, "(?i).*char\\d+$");
        (d = PacSpriteReader_parsePac(raw, isChar));
        if (((d == NULL) || ((d->cnv == NULL) && (d->dumpSprites == NULL)))) {
            (d = PacSpriteReader_fromDump(J2C_concat(pacName, ".pac"), d));
        }
        if ((d == NULL)) {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalStateException, (const char *)(J2C_concat(J2C_concat("pac nao encontrado: ", pacName), ".pac")))))) return (Bitmap *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
        if ((J2CMap_size(PacSpriteReader_cache) > 6)) {
            J2CMap_clear(PacSpriteReader_cache);
        }
        J2CMap_putK(PacSpriteReader_cache, ((const void *)((void *)(J2C_strkeep(key)))), (void *)((void *)(d)), J2C_K_STR);
        }
    }
    return PacSpriteReader_crop(d, sprIndex, ano, pat);
}

/* completo: 0 TODO */
Bitmap * PacSpriteReader_getSprite(const char * pacPath, int32_t index) {
    const char * n = File_getName(File_new(pacPath));
    if (Str_endsWith(Str_toLower(n), ".pac")) {
        (n = Str_sub2(n, 0, (Str_len(n) - 4)));
    }
    return PacSpriteReader_getSpriteForPac(n, index, (-1), 0);
}

/* completo: 0 TODO */
int32_t PacSpriteReader_s16be(int8_t * b, int32_t p) {
    return ((int16_t)((((b[p] & 0xFF) << 8) | (b[(p + 1)] & 0xFF))));
}

/* completo: 0 TODO */
int32_t PacSpriteReader_s16le(int8_t * b, int32_t p) {
    return ((int16_t)((((b[(p + 1)] & 0xFF) << 8) | (b[p] & 0xFF))));
}

/* completo: 0 TODO */
Bitmap * PacSpriteReader_crop(PacData * d, int32_t index, int32_t ano, int32_t pat) {
    if ((ano >= 0)) {
        {
        (index = PacSpriteReader_imgOfAno(d->dac, ano, pat));
        if ((index < 0)) {
            return NULL;
        }
        }
    }
    if ((d->dumpSprites != NULL)) {
        return (((index >= 0) && (index < J2CList_size(d->dumpSprites))) ? ((Bitmap *)(J2CList_get(d->dumpSprites, index))) : NULL);
    }
    if (((d->cnv == NULL) || (index < 0))) {
        return NULL;
    }
    int32_t p = (index * 9);
    if (((p + 8) >= J2C_ALEN(d->cnv))) {
        return NULL;
    }
    int32_t src = (d->cnv[p] & 0xFF);
    int32_t x = PacSpriteReader_s16be(d->cnv, (p + 1));
    int32_t y = PacSpriteReader_s16be(d->cnv, (p + 3));
    int32_t w = PacSpriteReader_s16be(d->cnv, (p + 5));
    int32_t h = PacSpriteReader_s16be(d->cnv, (p + 7));
    if (d->isChar) {
        {
        (x <<= 1);
        (y <<= 1);
        (w <<= 1);
        (h <<= 1);
        }
    }
    if ((src >= J2CList_size(d->images))) {
        return NULL;
    }
    Bitmap * base = ((Bitmap *)(J2CList_get(d->images, src)));
    if ((((base == NULL) || (w <= 0)) || (h <= 0))) {
        return NULL;
    }
    if ((x < 0)) {
        {
        (w += x);
        (x = 0);
        }
    }
    if ((y < 0)) {
        {
        (h += y);
        (y = 0);
        }
    }
    if (((x + w) > Bitmap_getWidth(base))) {
        (w = (Bitmap_getWidth(base) - x));
    }
    if (((y + h) > Bitmap_getHeight(base))) {
        (h = (Bitmap_getHeight(base) - y));
    }
    if (((w <= 0) || (h <= 0))) {
        return NULL;
    }
    return Bitmap_createBitmapSub(base, x, y, w, h);
}

/* completo: 0 TODO */
int32_t PacSpriteReader_imgOfAno(int8_t * dac, int32_t ano, int32_t pat) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((dac == NULL) || (J2C_ALEN(dac) < 8))) {
        return (-1);
    }
    int32_t nAno = PacSpriteReader_s16le(dac, 2);
    int32_t tbl = PacSpriteReader_s16le(dac, 4);
    int32_t base = PacSpriteReader_s16le(dac, 6);
    if (((ano < 0) || (ano >= nAno))) {
        return (-1);
    }
    int32_t v = PacSpriteReader_s16le(dac, ((ano * 2) + tbl));
    if ((v == (-1))) {
        return (-1);
    }
    int32_t p = ((v << 2) + base);
    int32_t flags = (dac[p] & 0xFF);
    (p++);
    int32_t mpt = (dac[p] & 0xFF);
    (p++);
    if (((flags & 4) != 0)) {
        (p++);
    }
    int32_t apt = p;
    if (((flags & 2) != 0)) {
        (apt = ((p + ((dac[p] & 0xFF) * 6)) + 1));
    }
    if (((pat < 0) || (pat >= mpt))) {
        (pat = 0);
    }
    int32_t q = (apt + (pat << 1));
    int32_t off = (((((dac[(q + 1)] & 0xFF) << 8) | (dac[q] & 0xFF)) + apt) + (mpt << 1));
    int32_t f2 = (dac[off] & 0xFF);
    (off++);
    if (((f2 & 32) != 0)) {
        (off += (((dac[off] & 0x80) == 0) ? 1 : 2));
    }
    return PacSpriteReader_s16le(dac, off);
}

/* completo: 0 TODO */
int8_t * PacSpriteReader_decrypt(int8_t * bytes) {
    int8_t * marker = Str_getBytes("gdgohan");
    if (((bytes == NULL) || (!GameData_startsWith(bytes, marker)))) {
        return bytes;
    }
    if ((GameData_key1 == NULL)) {
        (GameData_key1 = GameData_hexStringToByteArray("EFC12001DCF7BB72FACBF201"));
    }
    if ((GameData_key2 == NULL)) {
        (GameData_key2 = GameData_hexStringToByteArray("7A7565206D6F64736D6F6473"));
    }
    (bytes = J2C_arrcopyOf(bytes, (int32_t)J2C_ALEN(bytes), sizeof(*(bytes))));
    for (int32_t i = 0; (i < J2C_ALEN(bytes)); (i++)) {
        {
        if ((bytes[i] == 1)) {
            (bytes[i] = 5);
        } else if ((bytes[i] == 5)) {
            (bytes[i] = 1);
        }
        }
    }
    int8_t * out = J2C_NEWARR(int8_t, (J2C_ALEN(bytes) - J2C_ALEN(marker)));
    J2C_arraycopy(bytes, J2C_ALEN(marker), out, 0, J2C_ALEN(out), sizeof(*(out)));
    GameData_xorInPlace(out, GameData_key1);
    GameData_xorInPlace(out, GameData_key2);
    return out;
}

/* completo: 0 TODO */
PacData * PacSpriteReader_parsePac(int8_t * raw, bool isChar) {
    if (((raw == NULL) || (J2C_ALEN(raw) < 4))) {
        return NULL;
    }
    int8_t * bytes = PacSpriteReader_decrypt(raw);
    PacData * d = PacData_new();
    (d->isChar = isChar);
    if (GameData_isZip(bytes)) {
        PacSpriteReader_parseZip(bytes, d);
    } else {
        PacSpriteReader_parseTable(bytes, d);
    }
    return d;
}

/* completo: 0 TODO */
Bitmap * PacSpriteReader_decode(int8_t * b, int32_t off, int32_t len) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return BitmapFactory_decodeByteArray(b, off, len, NULL);
}

void PacSpriteReader_parseTable(int8_t * src, PacData * d) {
    int32_t count = ((src[0] & 0xFF) | ((src[1] & 0xFF) << 8));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t tp = ((i << 4) + 2);
        if (((tp + 11) >= J2C_ALEN(src))) {
            break;
        }
        int32_t rel = ((((src[tp] & 0xFF) | ((src[(tp + 1)] & 0xFF) << 8)) | ((src[(tp + 2)] & 0xFF) << 16)) | ((src[(tp + 3)] & 0xFF) << 24));
        int32_t size = ((((src[(tp + 4)] & 0xFF) | ((src[(tp + 5)] & 0xFF) << 8)) | ((src[(tp + 6)] & 0xFF) << 16)) | ((src[(tp + 7)] & 0xFF) << 24));
        int32_t tag = (tp + 8);
        int32_t pos = (((count << 4) + 2) + rel);
        if ((((pos < 0) || (size < 0)) || ((pos + size) > J2C_ALEN(src)))) {
            continue;
        }
        bool png = (((src[tag] == 112) && (src[(tag + 1)] == 110)) && (src[(tag + 2)] == 103));
        if ((png || FormatDetector_isTexture__2(src, pos, size))) {
            {
            J2CList_add(d->images, (void *)(PacSpriteReader_decode(src, pos, size)));
            }
        } else if ((((src[tag] == 99) && (src[(tag + 1)] == 110)) && (src[(tag + 2)] == 118))) {
            {
            (d->cnv = (int8_t *)J2C_arrcopyRange(src, pos, (pos + size), sizeof(int8_t)));
            }
        } else if ((((src[tag] == 100) && (src[(tag + 1)] == 97)) && (src[(tag + 2)] == 99))) {
            {
            (d->dac = (int8_t *)J2C_arrcopyRange(src, pos, (pos + size), sizeof(int8_t)));
            }
        }
        }
    }
}

/* parcial: 13 TODO */
void PacSpriteReader_parseZip(int8_t * zip, PacData * d) {
    J2CList * names = J2CList_new();
    J2CMap * data = J2CMap_new();
    ZipInputStream * zis = J2C_TODO("new de classe externa", "ZipInputStream");
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile en;
            while (((en = J2C_TODO("metodo de objeto externo", "ZipInputStream.getNextEntry")) != NULL)) {
                {
                if (J2C_TODO("metodo de objeto externo", "ZipEntry.isDirectory")) {
                    continue;
                }
                ByteArrayOutputStream * bo = ByteArrayOutputStream_new();
                int8_t * buf = J2C_NEWARR(int8_t, 8192);
                int32_t volatile n;
                while (((n = J2C_TODO("metodo de objeto externo", "ZipInputStream.read")) > 0)) {
                    ByteArrayOutputStream_write(bo, buf, 0, n);
                }
                J2CList_add(names, (void *)(J2C_TODO("metodo de objeto externo", "ZipEntry.getName")));
                J2CMap_putK(data, ((const void *)((void *)(J2C_TODO("metodo de objeto externo", "ZipEntry.getName")))), (void *)((void *)(ByteArrayOutputStream_toByteArray(bo))), J2C_K_STR);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                j2c_virt_close_0((void *)(zis));
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            j2c_virt_close_0((void *)(zis));
        }
    }
    J2CList_sortCmp(names, (J2CCmpFn)PacSpriteReader_anon1_compare, (void *)PacSpriteReader_anon1_new(), J2C_K_STR);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(names); j2c_iNone++) {
        const char * en = (const char *)J2CList_get(names, j2c_iNone);
        {
        const char * name = Str_toLower(Str_replace(en, '\\', '/'));
        int32_t slash = Str_indexOfC(name, '/');
        const char * first = ((slash > 0) ? Str_sub2(name, 0, slash) : NULL);
        if (((first != NULL) && CharT_isSubFolder(first))) {
            continue;
        }
        if ((((first == NULL) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
            continue;
        }
        int8_t * b = ((int8_t *)(J2CMap_get(data, ((const void *)(en)))));
        if (Str_endsWith(name, ".dac.txt")) {
            {
            (d->dac = J2C_TODO("metodo de objeto sem tipo", "buildDacBinary"));
            }
        } else if ((((Str_endsWith(name, ".cnv.txt") || Str_endsWith(name, ".bin.txt")) || Str_endsWith(name, ".act")) || Str_endsWith(name, ".bin"))) {
            {
            continue;
            }
        } else if (Str_endsWith(name, ".cnv")) {
            {
            (d->cnv = b);
            }
        } else if (Str_endsWith(name, ".dac")) {
            {
            (d->dac = b);
            }
        } else if (FormatDetector_isTexture__1(b)) {
            {
            J2CList_add(d->images, (void *)(PacSpriteReader_decode(b, 0, J2C_ALEN(b))));
            }
        }
        }
    }
}

/* parcial: 4 TODO */
PacData * PacSpriteReader_fromDump(const char * pacFileName, PacData * fallback) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * volatile dumpDir = Utility_getFile(J2C_concat("Dump/", pacFileName));
            if ((!File_exists(dumpDir))) {
                (dumpDir = File_new(J2C_concat("Dump/", pacFileName)));
            }
            if ((!File_exists(dumpDir))) {
                PacData * j2c_return_2 = fallback;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            File * cnvFile = PacSpriteReader_findCnvFile(dumpDir);
            if ((cnvFile == NULL)) {
                PacData * j2c_return_3 = fallback;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            PacData * d = PacData_new();
            (d->dumpSprites = J2CList_new());
            int32_t * * sp = PacSpriteReader_parseCnvTxt(cnvFile);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(sp); j2c_iNone++) {
                int32_t * e = sp[j2c_iNone];
                {
                File * img = File_new2(dumpDir, J2C_concat(Utility_InttoString(3, e[0]), ".png"));
                Bitmap * base = (File_exists(img) ? BitmapFactory_decodeFile(File_getAbsolutePath(img), NULL) : NULL);
                Bitmap * volatile piece = NULL;
                if ((((((base != NULL) && (e[3] > 0)) && (e[4] > 0)) && ((e[1] + e[3]) <= Bitmap_getWidth(base))) && ((e[2] + e[4]) <= Bitmap_getHeight(base)))) {
                    (piece = Bitmap_createBitmapSub(base, e[1], e[2], e[3], e[4]));
                }
                J2CList_add(d->dumpSprites, (void *)(piece));
                }
            }
            PacData * j2c_return_4 = d;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                J2C_TODO("metodo de objeto sem tipo", "e");
                return fallback;
            }
        }
    }
}

/* completo: 0 TODO */
File * PacSpriteReader_findCnvFile(File * dir) {
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return NULL;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        if (Str_endsWith(File_getName(f), ".cnv.txt")) {
            return f;
        }
    }
    return NULL;
}

int32_t * * PacSpriteReader_parseCnvTxt(File * file) {
    J2CList * list = J2CList_new();
    BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
    const char * line = NULL;
    while (((line = BufferedReader_readLine(reader)) != NULL)) {
        {
        (line = Str_trim(line));
        if ((!Str_startsWith(line, "$SPR_"))) {
            continue;
        }
        J2CList_add(list, (void *)(J2C_ARRLIT(int32_t, 5, PacSpriteReader_extractValue(line, "$src:"), PacSpriteReader_extractValue(line, "$x:"), PacSpriteReader_extractValue(line, "$y:"), PacSpriteReader_extractValue(line, "$w:"), PacSpriteReader_extractValue(line, "$h:"))));
        }
    }
    BufferedReader_close(reader);
    return list;
}

/* completo: 0 TODO */
int32_t PacSpriteReader_extractValue(const char * line, const char * key) {
    int32_t start = Str_indexOf(line, key);
    if ((start == (-1))) {
        return 0;
    }
    (start += Str_len(key));
    int32_t end = Str_indexOfFrom(line, ",", start);
    if ((end == (-1))) {
        (end = Str_indexOfFrom(line, "}", start));
    }
    return ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub2(line, start, end))), (int32_t)(10))));
}

void PacSpriteReader__clinit(void) {
    PacSpriteReader_cache = J2CMap_new();
}

