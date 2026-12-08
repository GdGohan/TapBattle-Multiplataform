/* j2c v4: PacBuilder */
#include "j2c_all.h"

bool PacBuilder_isApp;
int32_t PacBuilder_IO_BUFFER;
void PacBuilder___init(PacBuilder *self) {
    if (!self) return;
}

PacBuilder *PacBuilder_new(void) {
    PacBuilder *self = (PacBuilder *)J2C_OBJECT_CALLOC(1, sizeof(PacBuilder));
    if (!self) return NULL;
    self->__cls = PacBuilder_CLSID;
    PacBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
void PacBuilder_build__0(const char * folderPath) {
    PacBuilder_build__1(folderPath, NULL, NULL);
}

/* completo: 0 TODO */
void PacBuilder_build__1(const char * folderPath, ProgressCallback * cb, File * pacOutRoot) {
    PacBuilder_build__2(folderPath, cb, pacOutRoot, NULL);
}

/* parcial: 6 TODO */
void PacBuilder_build__2(const char * folderPath, ProgressCallback * cb, File * pacOutRoot, ErrorReporter * reporter) {
    File * pacFolder = File_new(folderPath);
    if (((!File_exists(pacFolder)) || (!File_isDirectory(pacFolder)))) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_FileNotFoundException, (const char *)(J2C_concat("Diretório não encontrado: ", folderPath)))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    if (HelpFolder_isHelp(pacFolder)) {
        return;
    }
    PacBuilder_promoteTextualBins(pacFolder);
    File * * spriteDirs = File_listFiles(pacFolder);
    if ((spriteDirs != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(spriteDirs); j2c_iNone++) {
            File * s = spriteDirs[j2c_iNone];
            {
            if ((File_isDirectory(s) && Str_endsWith(Str_toLower(File_getName(s)), ".spr"))) {
                {
                PacBuilder_promoteTextualBins(s);
                }
            }
            }
        }
        }
    }
    const char * packName = Str_toLower(File_getName(pacFolder));
    File * * files = File_listFiles(pacFolder);
    if ((files == NULL)) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)PacBuilder_anon1_compare, (void *)PacBuilder_anon1_new(), J2C_K_STR);
    int32_t total = PacBuilder_countBuildableItems(files);
    int32_t index = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        const char * fileName = Str_toLower(File_getName(f));
        if (((Str_endsWith(fileName, ".png") || Str_endsWith(fileName, ".wav")) || Str_endsWith(fileName, ".act"))) {
            {
            continue;
            }
        }
        if ((File_isDirectory(f) && Str_endsWith(fileName, ".spr"))) {
            {
            if ((cb != NULL)) {
                J2C_TODO("metodo de objeto externo", "ProgressCallback.onItemStart");
            }
            SprBuilder_build__1(f, reporter);
            if ((cb != NULL)) {
                J2C_TODO("metodo de objeto externo", "ProgressCallback.onItemBuilt");
            }
            (index++);
            continue;
            }
        }
        if (((!File_isFile(f)) || (!Str_endsWith(fileName, ".txt")))) {
            {
            continue;
            }
        }
        if ((cb != NULL)) {
            J2C_TODO("metodo de objeto externo", "ProgressCallback.onItemStart");
        }
        int8_t * output = NULL;
        if (Str_endsWith(fileName, ".bin.txt")) {
            {
            (output = BinBuilder_build__1(f, reporter));
            }
        } else if (Str_endsWith(fileName, ".cnv.txt")) {
            {
            (output = CnvBuilder_build__1(packName, f, reporter));
            }
        } else if (Str_endsWith(fileName, ".dac.txt")) {
            {
            if (Str_eq("gamedata", packName)) {
                {
                (output = BinBuilder_build__1(f, reporter));
                }
            } else if (Str_eq("text00", packName)) {
                {
                (output = Text00Builder_build__0(f));
                }
            } else {
                {
                (output = PacBuilder_buildDacBinary__2(f, reporter, packName));
                }
            }
            }
        }
        if ((output != NULL)) {
            {
            File * outFile = File_new2(pacFolder, PacBuilder_stripTxtExtension(File_getName(f)));
            PacBuilder_writeFile(outFile, output);
            }
        }
        if ((cb != NULL)) {
            J2C_TODO("metodo de objeto externo", "ProgressCallback.onItemBuilt");
        }
        (index++);
        }
    }
    if (PacBuilder_isApp) {
        {
        if ((pacOutRoot == NULL)) {
            {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("isApp=true requer pacOutRoot (pasta de destino do .pac final)"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
            }
        }
        const char * * errorHolder = J2C_NEWARR(const char *, 1);
        RealPacBuilder_buildSingle(pacFolder, pacOutRoot, PacBuilder_anon2_new(errorHolder));
        if ((errorHolder[0] != NULL)) {
            {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, (const char *)(J2C_concat(J2C_concat(J2C_concat("Falha ao empacotar ", packName), ".pac: "), errorHolder[0])))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
            }
        }
        const char * pacFileName = (Str_endsWith(Str_toLower(packName), ".pac") ? packName : J2C_concat(packName, ".pac"));
        File * expectedPac = File_new2(pacOutRoot, pacFileName);
        if (((!File_exists(expectedPac)) || (File_length(expectedPac) == 0))) {
            {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, (const char *)(J2C_concat(".pac não foi gravado em ", File_getAbsolutePath(expectedPac))))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t PacBuilder_countBuildableItems(File * * files) {
    int32_t count = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        const char * fileName = Str_toLower(File_getName(f));
        if ((File_isDirectory(f) && Str_endsWith(fileName, ".spr"))) {
            {
            (count++);
            }
        } else if ((File_isFile(f) && Str_endsWith(fileName, ".txt"))) {
            {
            (count++);
            }
        }
        }
    }
    return count;
}

/* completo: 0 TODO */
void PacBuilder_cleanProjectFolder(File * pacFolder) {
    if (((pacFolder == NULL) || (!File_isDirectory(pacFolder)))) {
        return;
    }
    PacBuilder_cleanGeneratedBinaries(pacFolder);
    File * * subs = File_listFiles(pacFolder);
    if ((subs == NULL)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(subs); j2c_iNone++) {
        File * f = subs[j2c_iNone];
        {
        if ((File_isDirectory(f) && Str_endsWith(Str_toLower(File_getName(f)), ".spr"))) {
            {
            PacBuilder_cleanGeneratedBinaries(f);
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool PacBuilder_isTextualBin(File * f) {
    if (((f == NULL) || (!File_isFile(f)))) {
        return false;
    }
    int8_t * head = J2C_NEWARR(int8_t, 64);
    int32_t volatile n;
    InputStream * volatile in = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (in = FileInputStream_new(f));
            (n = InputStream_readArray(in, head));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                bool j2c_return_2 = false;
                if ((in != NULL)) {
                    {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    InputStream_close(in);
                    }
                }
                return j2c_return_2;
            } else {
                if ((in != NULL)) {
                    {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    InputStream_close(in);
                    }
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((in != NULL)) {
                {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                InputStream_close(in);
                }
            }
        }
    }
    if ((n <= 0)) {
        return false;
    }
    int32_t p = 0;
    if (((((n >= 3) && ((head[0] & 0xFF) == 0xEF)) && ((head[1] & 0xFF) == 0xBB)) && ((head[2] & 0xFF) == 0xBF))) {
        (p = 3);
    }
    while (((p < n) && ((((head[p] == ' ') || (head[p] == '\t')) || (head[p] == '\r')) || (head[p] == '\n')))) {
        (p++);
    }
    const char * magic = "BIN_CNV_";
    if (((n - p) < Str_len(magic))) {
        return false;
    }
    for (int32_t i = 0; (i < Str_len(magic)); (i++)) {
        {
        if ((head[(p + i)] != ((int8_t)(Str_charAt(magic, i))))) {
            return false;
        }
        }
    }
    return true;
}

/* parcial: 2 TODO */
void PacBuilder_promoteTextualBins(File * dir) {
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        if (((!File_isFile(f)) || (!Str_endsWith(Str_toLower(File_getName(f)), ".bin")))) {
            continue;
        }
        if ((!PacBuilder_isTextualBin(f))) {
            continue;
        }
        if (PacBuilder_hasSiblingIgnoreCase(files, J2C_concat(File_getName(f), ".txt"))) {
            continue;
        }
        PacBuilder_copyFile(f, File_new2(dir, J2C_concat(File_getName(f), ".txt")));
        }
    }
}

/* completo: 0 TODO */
bool PacBuilder_hasSiblingIgnoreCase(File * * files, const char * name) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * g = files[j2c_iNone];
        {
        if (Str_eqIC(File_getName(g), name)) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void PacBuilder_copyFile(File * from, File * to) {
    InputStream * in = FileInputStream_new(from);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            OutputStream * out = FileOutputStream_new(to);
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    int8_t * buf = J2C_NEWARR(int8_t, (64 * 1024));
                    int32_t volatile n;
                    while (((n = InputStream_readArray(in, buf)) > 0)) {
                        OutputStream_write(out, buf, 0, n);
                    }
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    {
                        OutputStream_close(out);
                        j2c_tr2 = 1;
                        J2C_throw(j2c_te2);
                    }
                }
                if (!j2c_tr2) {
                    OutputStream_close(out);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                InputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            InputStream_close(in);
        }
    }
}

/* completo: 0 TODO */
void PacBuilder_cleanGeneratedBinaries(File * dir) {
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        if (((!File_isFile(f)) || (!Str_endsWith(Str_toLower(File_getName(f)), ".txt")))) {
            continue;
        }
        const char * target = PacBuilder_stripTxtExtension(File_getName(f));
        const char * t = Str_toLower(target);
        if (((Str_endsWith(t, ".bin") || Str_endsWith(t, ".cnv")) || Str_endsWith(t, ".dac"))) {
            {
            File * out = File_new2(dir, target);
            if (File_isFile(out)) {
                File_delete(out);
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
const char * PacBuilder_stripTxtExtension(const char * name) {
    int32_t idx = Str_lastIndexOf(Str_toLower(name), ".txt");
    return ((idx > 0) ? Str_sub2(name, 0, idx) : name);
}

/* completo: 0 TODO */
void PacBuilder_writeFile(File * target, int8_t * data) {
    FileOutputStream * out = FileOutputStream_new(target);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(((OutputStream *)(out)), data);
    FileOutputStream_close(out);
}

/* completo: 0 TODO */
int8_t * PacBuilder_buildDacBinary__0(int8_t * dump) {
    return PacBuilder_buildDacBinary__3(dump, NULL, "(zip)", "(zip)");
}

/* completo: 0 TODO */
int8_t * PacBuilder_buildDacBinary__1(File * dumpFile) {
    return PacBuilder_buildDacBinary__3(PacBuilder_readFast(dumpFile), NULL, File_getName(dumpFile), "");
}

/* completo: 0 TODO */
int8_t * PacBuilder_buildDacBinary__2(File * dumpFile, ErrorReporter * reporter, const char * packName) {
    return PacBuilder_buildDacBinary__3(PacBuilder_readFast(dumpFile), reporter, File_getName(dumpFile), packName);
}

/* completo: 0 TODO */
int8_t * PacBuilder_buildDacBinary__3(int8_t * dump, ErrorReporter * reporter, const char * fileName, const char * packName) {
    int32_t anoCount = PacBuilder_descobrirAnoCount(dump);
    if ((anoCount <= 0)) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, (const char *)(J2C_concat("DAC sem $ANO_: ", fileName)))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    ByteArrayInputStream * in = ByteArrayInputStream_new(dump);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            DacParser * parser = DacParser_new__1(in, anoCount, reporter, fileName, packName);
            int8_t * j2c_return_2 = DacRebuilder_build(DacParser_parse(parser));
            J2C_ex_pop(&j2c_tf1);
            ExtrasParser_reset();
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                ExtrasParser_reset();
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            ExtrasParser_reset();
        }
    }
}

/* parcial: 1 TODO */
const char * PacBuilder_readFastText(InputStream * in) {
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, PacBuilder_IO_BUFFER);
            int32_t volatile r;
            while (((r = InputStream_readArray(in, buf)) != (-1))) {
                ByteArrayOutputStream_write(out, buf, 0, r);
            }
            const char * j2c_return_2 = J2C_TODO("new de classe externa", "String");
            J2C_ex_pop(&j2c_tf1);
            InputStream_close(in);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                const char * j2c_return_3 = NULL;
                InputStream_close(in);
                return j2c_return_3;
            } else {
                InputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            InputStream_close(in);
        }
    }
}

/* completo: 0 TODO */
int8_t * PacBuilder_readFast(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, PacBuilder_IO_BUFFER);
            int32_t volatile r;
            while (((r = InputStream_readArray(((InputStream *)(in)), buf)) != (-1))) {
                {
                ByteArrayOutputStream_write(out, buf, 0, r);
                }
            }
            int8_t * j2c_return_2 = ByteArrayOutputStream_toByteArray(out);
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

/* parcial: 6 TODO */
int32_t PacBuilder_descobrirAnoCount(int8_t * bytes) {
    if (bytes == NULL) return 0;
    const char * text = Str_fromBytes(bytes);
    if (text == NULL) return 0;
    const char * p = text;
    int32_t max = -1;
    while ((p = strstr(p, "$ANO_")) != NULL) {
        p += 5;
        while ((*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v')) p++;
        if (*p < '0' || *p > '9') continue;
        int64_t value = 0;
        bool tooLarge = false;
        while (*p >= '0' && *p <= '9') {
            int32_t digit = *p - '0';
            if (value > (32766 - digit) / 10) tooLarge = true;
            if (!tooLarge) value = value * 10 + digit;
            p++;
        }
        if (!tooLarge && value > max) max = (int32_t)value;
    }
    return max < 0 ? 0 : max + 1;
}

void PacBuilder__clinit(void) {
    PacBuilder_isApp = false;
    PacBuilder_IO_BUFFER = (64 * 1024);
}

