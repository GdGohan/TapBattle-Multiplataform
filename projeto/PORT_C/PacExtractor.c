/* j2c v4: PacExtractor */
#include "j2c_all.h"

int32_t PacExtractor_TYPE_PNG;
int32_t PacExtractor_TYPE_ACT;
int32_t PacExtractor_TYPE_BIN;
int32_t PacExtractor_TYPE_CNV;
int32_t PacExtractor_TYPE_DAC;
int32_t PacExtractor_TYPE_SPR;
int32_t PacExtractor_TYPE_WAV;
int32_t PacExtractor_TYPE_GDT;
int32_t PacExtractor_TYPE_DAT;
int32_t PacExtractor_TYPE_DB;
int32_t PacExtractor_TYPE_VID;
int32_t PacExtractor_TYPE_WEBP;
void PacExtractor___init(PacExtractor *self) {
    if (!self) return;
}

PacExtractor *PacExtractor_new(void) {
    PacExtractor *self = (PacExtractor *)J2C_OBJECT_CALLOC(1, sizeof(PacExtractor));
    if (!self) return NULL;
    self->__cls = PacExtractor_CLSID;
    PacExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void PacExtractor_extract__0(const char * pacPath, const char * pacFileName) {
    PacExtractor_extract__1(pacPath, pacFileName, NULL);
}

/* completo: 0 TODO */
void PacExtractor_extract__1(const char * pacPath, const char * pacFileName, ProgressCallback * cb) {
    PacExtractor_extractCore(pacPath, pacPath, pacFileName, NULL, cb);
}

/* completo: 0 TODO */
void PacExtractor_extract__2(const char * sufix, const char * pacPath, const char * pacFileName, int8_t * src) {
    PacExtractor_extractCore(pacPath, J2C_concat(pacPath, sufix), pacFileName, src, NULL);
}

/* parcial: 2 TODO */
void PacExtractor_extractCore(const char * pacPath, const char * outBase, const char * pacFileName, int8_t * srcIn, ProgressCallback * cb) {
    File * pacFile = File_new2(pacPath, pacFileName);
    if ((((!File_exists(pacFile)) || (!File_isFile(pacFile))) && (!Str_eqIC(pacFileName, "font00.pac")))) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_FileNotFoundException, (const char *)(J2C_concat("PAC não encontrado: ", pacFileName)))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    if ((!File_exists(pacFile))) {
        {
        return;
        }
    }
    const char * folderName = (Str_endsWith(Str_toLower(pacFileName), ".pac") ? Str_sub2(pacFileName, 0, (Str_len(pacFileName) - 4)) : J2C_concat(pacFileName, "_extracted"));
    File * outDir;
    if (PacBuilder_isApp) {
        {
        const char * category = PacExtractor_decideCategory(pacFileName);
        (outDir = File_new2(File_new2(outBase, category), folderName));
        }
    } else {
        {
        (outDir = File_new2(outBase, folderName));
        }
    }
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    HelpFolder_garantir(File_new(outBase));
    int8_t * src = ((srcIn != NULL) ? srcIn : PacExtractor_readAllBytes(pacFile));
    if ((J2C_ALEN(src) < 2)) {
        return;
    }
    if (GameData_isZip(src)) {
        {
        PacExtractor_extractZipPack(pacFileName, src, PacExtractor_decideCnvType(pacFileName), outDir);
        DumpMigrator_markCurrent(outDir);
        return;
        }
    }
    int32_t count = ((src[0] & 0xFF) | ((src[1] & 0xFF) << 8));
    int32_t cnvType = PacExtractor_decideCnvType(pacFileName);
    int32_t totalPngs = 0;
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t typePos = (((i << 4) + 2) + 8);
        int32_t type = (((((src[typePos] & 0xFF) << 24) | ((src[(typePos + 1)] & 0xFF) << 16)) | ((src[(typePos + 2)] & 0xFF) << 8)) | (src[(typePos + 3)] & 0xFF));
        if ((type == PacExtractor_TYPE_PNG)) {
            (totalPngs++);
        }
        }
    }
    int32_t pngCounter = 0;
    int32_t wavCounter = totalPngs;
    int32_t vidCounter = 0;
    int32_t webpCounter = 0;
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t tablePos = ((i << 4) + 2);
        int32_t relOffset = ((((src[tablePos] & 0xFF) | ((src[(tablePos + 1)] & 0xFF) << 8)) | ((src[(tablePos + 2)] & 0xFF) << 16)) | ((src[(tablePos + 3)] & 0xFF) << 24));
        int32_t size = ((((src[(tablePos + 4)] & 0xFF) | ((src[(tablePos + 5)] & 0xFF) << 8)) | ((src[(tablePos + 6)] & 0xFF) << 16)) | ((src[(tablePos + 7)] & 0xFF) << 24));
        int32_t type = (((((src[(tablePos + 8)] & 0xFF) << 24) | ((src[(tablePos + 9)] & 0xFF) << 16)) | ((src[(tablePos + 10)] & 0xFF) << 8)) | (src[(tablePos + 11)] & 255));
        int32_t dataPos = (((count << 4) + 2) + relOffset);
        const char * finalIdx = NULL;
        if ((type == PacExtractor_TYPE_PNG)) {
            {
            (finalIdx = Str_format("%03d", (int64_t)((pngCounter++))));
            }
        } else if ((type == PacExtractor_TYPE_WAV)) {
            {
            (finalIdx = Str_format("%03d", (int64_t)((wavCounter++))));
            }
        } else if ((type == PacExtractor_TYPE_VID)) {
            {
            (finalIdx = Str_format("%03d", (int64_t)((vidCounter++))));
            }
        } else if ((type == PacExtractor_TYPE_WEBP)) {
            {
            (finalIdx = Str_format("%03d", (int64_t)((webpCounter++))));
            }
        } else {
            {
            (finalIdx = "000");
            }
        }
        const char * segmentName = J2C_concat(finalIdx, PacExtractor_guessExt(type));
        if ((cb != NULL)) {
            J2C_TODO("metodo de objeto externo", "ProgressCallback.onSegmentStart");
        }
        PacExtractor_processEntryWithIndex(pacFileName, finalIdx, src, dataPos, size, type, cnvType, outDir);
        if ((cb != NULL)) {
            J2C_TODO("metodo de objeto externo", "ProgressCallback.onSegmentExtracted");
        }
        }
    }
    DumpMigrator_markCurrent(outDir);
}

/* completo: 0 TODO */
void PacExtractor_extractZipPack(const char * pacFileName, int8_t * src, int32_t cnvType, File * outDir) {
    ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(src));
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile entry;
            while (((entry = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                File * outFile = File_new2(outDir, ZipEntry_getName(entry));
                if (ZipEntry_isDirectory(entry)) {
                    {
                    if (((!File_exists(outFile)) && (!File_mkdirs(outFile)))) {
                        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Could not create folder: ", File_getAbsolutePath(outFile))))))) { J2C_ex_pop(&j2c_tf1); ZipInputStream_close(zis); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                    }
                    continue;
                    }
                }
                File * parent = File_getParentFile(outFile);
                if (((!File_exists(parent)) && (!File_mkdirs(parent)))) {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Could not create folder: ", File_getAbsolutePath(parent))))))) { J2C_ex_pop(&j2c_tf1); ZipInputStream_close(zis); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
                ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
                int8_t * buffer = J2C_NEWARR(int8_t, 4096);
                int32_t volatile len;
                while (((len = InputStream_readArray(((InputStream *)(zis)), buffer)) > 0)) {
                    ByteArrayOutputStream_write(baos, buffer, 0, len);
                }
                int8_t * fileBytes = ByteArrayOutputStream_toByteArray(baos);
                int32_t dataPos = 0;
                int32_t size = J2C_ALEN(fileBytes);
                const char * ext = PacExtractor_getFileExtension(ZipEntry_getName(entry));
                int32_t volatile type;
                if (Str_eq(ext, "act")) {
                    (type = PacExtractor_TYPE_ACT);
                } else if (Str_eq(ext, "bin")) {
                    (type = PacExtractor_TYPE_BIN);
                } else if (Str_eq(ext, "cnv")) {
                    (type = PacExtractor_TYPE_CNV);
                } else if (Str_eq(ext, "dac")) {
                    (type = PacExtractor_TYPE_DAC);
                } else if (Str_eq(ext, "spr")) {
                    (type = PacExtractor_TYPE_SPR);
                } else if (Str_eq(ext, "gdt")) {
                    (type = PacExtractor_TYPE_GDT);
                } else if (Str_eq(ext, "db")) {
                    (type = PacExtractor_TYPE_DB);
                } else if (Str_eq(ext, "dat")) {
                    (type = PacExtractor_TYPE_DAT);
                } else {
                    (type = (-1));
                }
                const char * idx = Str_replaceFirst(ZipEntry_getName(entry), J2C_concat(J2C_concat("\\.", ext), "$"), "");
                if ((type == PacExtractor_TYPE_SPR)) {
                    {
                    SprExtractor_processZipAsSpr(idx, fileBytes, dataPos, size, outDir);
                    }
                } else if (((((((type == PacExtractor_TYPE_BIN) || (type == PacExtractor_TYPE_CNV)) || (type == PacExtractor_TYPE_DAC)) || (type == PacExtractor_TYPE_ACT)) || (type == PacExtractor_TYPE_GDT)) || (type == PacExtractor_TYPE_DB))) {
                    {
                    PacExtractor_processEntryWithIndex(pacFileName, idx, fileBytes, dataPos, size, type, cnvType, outDir);
                    }
                } else {
                    {
                    PacExtractor_save(outDir, J2C_concat(J2C_concat(idx, "."), ext), fileBytes, dataPos, size);
                    }
                }
                ZipInputStream_closeEntry(zis);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                ZipInputStream_close(zis);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            ZipInputStream_close(zis);
        }
    }
}

/* completo: 0 TODO */
const char * PacExtractor_getFileExtension(const char * fileName) {
    if ((fileName == NULL)) {
        return "";
    }
    int32_t dotIndex = Str_lastIndexOfCharFrom(fileName, '.', Str_len(fileName) - 1);
    if (((dotIndex == (-1)) || (dotIndex == (Str_len(fileName) - 1)))) {
        return "";
    }
    return Str_toLower(Str_sub(fileName, (dotIndex + 1)));
}

/* completo: 0 TODO */
const char * PacExtractor_guessExt(int32_t type) {
    if ((type == PacExtractor_TYPE_PNG)) {
        return ".png";
    }
    if ((type == PacExtractor_TYPE_WAV)) {
        return ".wav";
    }
    if ((type == PacExtractor_TYPE_VID)) {
        return ".mp4";
    }
    if ((type == PacExtractor_TYPE_WEBP)) {
        return ".webp";
    }
    if ((type == PacExtractor_TYPE_ACT)) {
        return ".act";
    }
    if ((type == PacExtractor_TYPE_BIN)) {
        return ".bin.txt";
    }
    if ((type == PacExtractor_TYPE_CNV)) {
        return ".cnv.txt";
    }
    if ((type == PacExtractor_TYPE_DAC)) {
        return ".dac.txt";
    }
    if ((type == PacExtractor_TYPE_SPR)) {
        return ".spr";
    }
    return "";
}

/* completo: preserve GDT e o DAC especial de gamedata como binario exato no port C. */
void PacExtractor_processEntryWithIndex(const char * packName, const char * idx, int8_t * src, int32_t dataPos, int32_t size, int32_t type, int32_t cnvType, File * outDir) {
    switch (type) {
    case 0x706E6700:
        PacExtractor_save(outDir, J2C_concat(idx, ".png"), src, dataPos, size);
        break;
    case 0x77617600:
        PacExtractor_save(outDir, J2C_concat(idx, ".wav"), src, dataPos, size);
        break;
    case 0x76696400:
        PacExtractor_save(outDir, J2C_concat(idx, ".mp4"), src, dataPos, size);
        break;
    case 0x77656200:
        PacExtractor_save(outDir, J2C_concat(idx, ".webp"), src, dataPos, size);
        break;
    case 0x61637400:
        ActExtractor_process(packName, idx, src, dataPos, size, outDir);
        PacExtractor_save(outDir, J2C_concat(idx, ".act"), src, dataPos, size);
        break;
    case 0x67647400:
        /* GDT e carregado como binario; evitar o OutputStreamWriter TODO do C. */
        PacExtractor_save(outDir, J2C_concat(idx, ".gdt"), src, dataPos, size);
        break;
    case 0x64620000:
        DbExtractor_process(packName, idx, src, dataPos, size, outDir);
        PacExtractor_save(outDir, J2C_concat(idx, ".db"), src, dataPos, size);
        break;
    case 0x64617400:
        PacExtractor_save(outDir, J2C_concat(idx, ".dat"), src, dataPos, size);
        break;
    case 0x62696E00:
        BinExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        break;
    case 0x636E7600:
        CnvExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        break;
    case 0x64616300:
        if (((cnvType == 3) && Str_eqIC(packName, "gamedata.pac"))) {
            /* Neste PAC o segmento DAC e a tabela BIN global lida por binCnv; copiar sem parse/rebuild. */
            PacExtractor_save(outDir, J2C_concat(idx, ".dac"), src, dataPos, size);
        } else if (((cnvType == 3) && Str_eqIC(packName, "text00.pac"))) {
            Text00Extractor_process(packName, idx, src, dataPos, size, outDir);
        } else {
            DacExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        }
        break;
    case 0x73707200:
        SprExtractor_process(packName, idx, src, dataPos, size, outDir);
        break;
    }
}

/* completo: 0 TODO */
int32_t PacExtractor_decideCnvType(const char * name) {
    const char * n = Str_toLower(name);
    if (Str_eq(n, "gamedata.pac")) {
        return 3;
    }
    if (Str_eq(n, "text00.pac")) {
        return 3;
    }
    return 2;
}

/* completo: 0 TODO */
const char * PacExtractor_decideCategory(const char * packName) {
    const char * n = Str_toLower(packName);
    if ((Str_startsWith(n, "back") || Str_startsWith(n, "bobj"))) {
        return "BACKS";
    }
    if (Str_startsWith(n, "card")) {
        return "CARDS";
    }
    if (Str_startsWith(n, "char")) {
        return "CHARS";
    }
    return "SYSTEM";
}

/* completo: 0 TODO */
void PacExtractor_save(File * dir, const char * name, int8_t * src, int32_t pos, int32_t size) {
    FileOutputStream * out = FileOutputStream_new(File_new2(dir, name));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_write(((OutputStream *)(out)), src, pos, size);
    FileOutputStream_close(out);
}

/* completo: 0 TODO */
int8_t * PacExtractor_readAllBytes(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * b = J2C_NEWARR(int8_t, ((int32_t)(File_length(f))));
            int32_t volatile off = 0;
            while ((off < J2C_ALEN(b))) {
                {
                int32_t r = InputStream_readBuf(((InputStream *)(in)), b, off, (J2C_ALEN(b) - off));
                if ((r <= 0)) {
                    break;
                }
                (off += r);
                }
            }
            int8_t * j2c_return_2 = b;
            J2C_ex_pop(&j2c_tf1);
            FileInputStream_close(in);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                FileInputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            FileInputStream_close(in);
        }
    }
}

void PacExtractor__clinit(void) {
    PacExtractor_TYPE_PNG = 0x706E6700;
    PacExtractor_TYPE_ACT = 0x61637400;
    PacExtractor_TYPE_BIN = 0x62696E00;
    PacExtractor_TYPE_CNV = 0x636E7600;
    PacExtractor_TYPE_DAC = 0x64616300;
    PacExtractor_TYPE_SPR = 0x73707200;
    PacExtractor_TYPE_WAV = 0x77617600;
    PacExtractor_TYPE_GDT = 0x67647400;
    PacExtractor_TYPE_DAT = 0x64617400;
    PacExtractor_TYPE_DB = 0x64620000;
    PacExtractor_TYPE_VID = 0x76696400;
    PacExtractor_TYPE_WEBP = 0x77656200;
}
