/* j2c v4: DumpMigrator */
#include "j2c_all.h"

const char * DumpMigrator_MARKER;
const char * DumpMigrator_CURRENT;
const char * DumpMigrator_BACKUP_DIR;
void DumpMigrator___init(DumpMigrator *self) {
    if (!self) return;
}

DumpMigrator *DumpMigrator_new(void) {
    DumpMigrator *self = (DumpMigrator *)J2C_OBJECT_CALLOC(1, sizeof(DumpMigrator));
    if (!self) return NULL;
    self->__cls = DumpMigrator_CLSID;
    DumpMigrator___init(self);
    return self;
}

/* completo: 0 TODO */
bool DumpMigrator_isCurrent(File * packFolder) {
    return File_isFile(File_new2(packFolder, DumpMigrator_MARKER));
}

/* completo: 0 TODO */
void DumpMigrator_markCurrent(File * packFolder) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileOutputStream * o = FileOutputStream_new(File_new2(packFolder, DumpMigrator_MARKER));
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    OutputStream_writeArray(((OutputStream *)(o)), Str_getBytes(DumpMigrator_CURRENT));
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    {
                        FileOutputStream_close(o);
                        j2c_tr2 = 1;
                        J2C_throw(j2c_te2);
                    }
                }
                if (!j2c_tr2) {
                    FileOutputStream_close(o);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
Result * DumpMigrator_migrateIfNeeded(File * packFolder, const char * pacName) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((packFolder == NULL) || (!File_isDirectory(packFolder)))) {
                Result * j2c_return_2 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            if ((HelpFolder_isHelp(packFolder) || Str_eq(DumpMigrator_BACKUP_DIR, File_getName(packFolder)))) {
                Result * j2c_return_3 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            if (DumpMigrator_isCurrent(packFolder)) {
                Result * j2c_return_4 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
            }
            const char * volatile pac = ((pacName == NULL) ? File_getName(packFolder) : pacName);
            if (Str_endsWith(Str_toLower(pac), ".pac")) {
                (pac = Str_sub2(pac, 0, (Str_len(pac) - 4)));
            }
            File * backupRoot = File_new2(File_new2(File_getParentFile(packFolder), DumpMigrator_BACKUP_DIR), pac);
            Result * r = Result_new();
            DumpMigrator_migrateDir(packFolder, packFolder, pac, backupRoot, r);
            if ((r->failed == 0)) {
                DumpMigrator_markCurrent(packFolder);
            }
            if (((r->converted > 0) || (r->failed > 0))) {
                {
                DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] ", pac), ": "), Result_toString(r)), "  (backup: "), File_getAbsolutePath(backupRoot)), ")"));
                DumpMigrator_writeReport(backupRoot, pac, r);
                }
            }
            Result * j2c_return_5 = r;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                DumpMigrator_log(J2C_concat("[DumpMigrator] erro inesperado: ", J2C_ex_toString(t)));
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
void DumpMigrator_migrateDir(File * dir, File * packRoot, const char * pac, File * backupRoot, Result * r) {
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)DumpMigrator_anon1_compare, (void *)DumpMigrator_anon1_new(), J2C_K_STR);
    const char * folderPack = Str_toLower(File_getName(dir));
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        const char * lower = Str_toLower(File_getName(f));
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if (File_isDirectory(f)) {
                    {
                    if (Str_endsWith(lower, ".spr")) {
                        {
                        DumpMigrator_migrateSpr(f, packRoot, backupRoot, r);
                        }
                    } else if ((((!HelpFolder_isHelp(f)) && (!Str_eq(DumpMigrator_BACKUP_DIR, File_getName(f)))) && (!DumpMigrator_isCurrent(f)))) {
                        {
                        DumpMigrator_migrateDir(f, packRoot, pac, backupRoot, r);
                        }
                    }
                    J2C_ex_pop(&j2c_tf1);
                    continue;
                    }
                }
                if ((!File_isFile(f))) {
                    J2C_ex_pop(&j2c_tf1);
                    continue;
                }
                if (((Str_endsWith(lower, ".dac.txt") || Str_endsWith(lower, ".bin.txt")) || Str_endsWith(lower, ".cnv.txt"))) {
                    {
                    DumpMigrator_migrateText(f, dir, packRoot, pac, folderPack, backupRoot, r);
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                    void * t = j2c_te1;
                    (void)t;
                    (r->failed++);
                    J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(File_getName(f), ": "), J2C_ex_toString(t)))));
                    DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] falhou ", File_getAbsolutePath(f)), ": "), J2C_ex_toString(t)));
                }
            }
        }
        }
    }
}

/* parcial: 28 TODO */
void DumpMigrator_migrateText(File * f, File * dir, File * packRoot, const char * pac, const char * folderPack, File * backupRoot, Result * r) {
    const char * name = File_getName(f);
    const char * lower = Str_toLower(name);
    const char * base = Str_sub2(name, 0, (Str_len(name) - Str_len(".xxx.txt")));
    const char * text = J2C_strFromBytesCS(DumpMigrator_readAll(f), 0, 0x7FFFFFFF, "UTF-8");
    const char * pacFile = J2C_concat(pac, ".pac");
    int8_t * legacyBin;
    int32_t segKind;
    int32_t cnvType = 2;
    if (Str_endsWith(lower, ".dac.txt")) {
        {
        if (Str_eq("gamedata", folderPack)) {
            {
            (legacyBin = BinBuilder_2_build__1(text));
            (segKind = 0);
            (cnvType = 3);
            }
        } else if (Str_eq("text00", folderPack)) {
            {
            (legacyBin = Text00Builder_2_build__1(text));
            (segKind = 1);
            (cnvType = 3);
            }
        } else {
            {
            if (DumpMigrator_looksLikeNewDac(text)) {
                {
                DumpMigrator_markSkipped(r, name, "já parece estar no formato novo");
                return;
                }
            }
            (legacyBin = DumpMigrator_buildLegacyDac(text));
            (segKind = 2);
            }
        }
        }
    } else if (Str_endsWith(lower, ".bin.txt")) {
        {
        (legacyBin = BinBuilder_2_build__1(text));
        (segKind = 0);
        if ((Str_eq("gamedata", Str_toLower(pac)) || Str_eq("text00", Str_toLower(pac)))) {
            (cnvType = 3);
        }
        }
    } else {
        {
        (legacyBin = CnvBuilder_2_build__1(DumpMigrator_folderPackForCnv(folderPack, pac), text));
        (segKind = 3);
        }
    }
    File * tmp = File_new2(dir, ".migrar_tmp");
    DumpMigrator_deleteTree(tmp);
    File_mkdirs(tmp);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            switch (segKind) {
            case 0:
                BinExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                break;
            case 1:
                Text00Extractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), tmp);
                break;
            case 2:
                (DacExtractor_legacyExpanded = true);
                {
                    J2CExFrame j2c_tf2;
                    volatile int j2c_tr2 = 0;
                    static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        DacExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        {
                            (DacExtractor_legacyExpanded = false);
                            j2c_tr2 = 1;
                            J2C_throw(j2c_te2);
                        }
                    }
                    if (!j2c_tr2) {
                        (DacExtractor_legacyExpanded = false);
                    }
                }
                break;
            default:
                CnvExtractor_process(pacFile, base, legacyBin, 0, J2C_ALEN(legacyBin), cnvType, tmp);
                break;
            }
            File * volatile produced = File_new2(tmp, name);
            if ((!File_isFile(produced))) {
                {
                File * * outs = File_listFiles(tmp);
                if ((((outs != NULL) && (J2C_ALEN(outs) == 1)) && File_isFile(outs[0]))) {
                    (produced = outs[0]);
                } else {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("extrator não gerou ", name)))))) { J2C_ex_pop(&j2c_tf1); DumpMigrator_deleteTree(tmp); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
                }
            }
            int8_t * newText = DumpMigrator_readAll(produced);
            DumpMigrator_backupFile(f, packRoot, backupRoot);
            DumpMigrator_backupCompiledSiblings(f, packRoot, backupRoot);
            File * target = File_new2(dir, File_getName(produced));
            DumpMigrator_writeAll(target, newText);
            if ((!Str_eq(File_getName(target), name))) {
                File_delete(f);
            }
            const char * warn = DumpMigrator_verify(segKind, folderPack, File_getName(target), newText, legacyBin);
            (r->converted++);
            if ((warn != NULL)) {
                {
                (r->divergent++);
                J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(name, ": "), warn))));
                DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] ", name), ": "), warn));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                DumpMigrator_deleteTree(tmp);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            DumpMigrator_deleteTree(tmp);
        }
    }
}

/* completo: 0 TODO */
const char * DumpMigrator_folderPackForCnv(const char * folderPack, const char * pac) {
    return folderPack;
}

/* parcial: 6 TODO */
int8_t * DumpMigrator_buildLegacyDac(const char * text) {
    int32_t max = -1;
    if (text != NULL) {
        const char * p = text;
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
    }
    int32_t anoCount = max < 0 ? 0 : max + 1;
    if (anoCount <= 0) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, "DAC sem $ANO_")))) return NULL;
    }
    int8_t * bytes = Str_getBytes(text);
    return DacRebuilder_build(DacParser_2_parse(DacParser_2_new(ByteArrayInputStream_new(bytes), anoCount)));
}

/* completo: 0 TODO */
bool DumpMigrator_looksLikeNewDac(const char * t) {
    return ((Str_contains(t, "$SYNC{") || Str_contains(t, "$MPTS:{ }")) || Str_contains(t, "$SYNC {"));
}

/* completo: 0 TODO */
const char * DumpMigrator_verify(int32_t segKind, const char * folderPack, const char * fileName, int8_t * newText, int8_t * legacyBin) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * volatile rebuilt;
            File * tmp = File_createTempFile("mig", ".txt");
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    DumpMigrator_writeAll(tmp, newText);
                    switch (segKind) {
                    case 0:
                    case 1:
                        (rebuilt = BinBuilder_build__0(tmp));
                        break;
                    case 2:
                        (rebuilt = PacBuilder_buildDacBinary__0(newText));
                        break;
                    default:
                        (rebuilt = CnvBuilder_build__0(folderPack, tmp));
                        break;
                    }
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    {
                        File_delete(tmp);
                        j2c_tr2 = 1;
                        J2C_throw(j2c_te2);
                    }
                }
                if (!j2c_tr2) {
                    File_delete(tmp);
                }
            }
            if ((!J2C_arrEquals(rebuilt, legacyBin, sizeof(*(rebuilt))))) {
                {
                const char * j2c_return_3 = J2C_concat(J2C_concat(J2C_concat(J2C_concat("o binário compilado pelo formato novo DIFERE do antigo (", Str_valueOfI((int32_t)(J2C_ALEN(legacyBin)))), " → "), Str_valueOfI((int32_t)(J2C_ALEN(rebuilt)))), " bytes). Confira este arquivo; o original está no backup");
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            const char * j2c_return_4 = NULL;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return J2C_concat("não deu para conferir o round-trip: ", J2C_ex_toString(t));
            }
        }
    }
}

/* parcial: 7 TODO */
void DumpMigrator_migrateSpr(File * sprDir, File * packRoot, File * backupRoot, Result * r) {
    File * * files = File_listFiles(sprDir);
    if ((files == NULL)) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)DumpMigrator_anon2_compare, (void *)DumpMigrator_anon2_new(), J2C_K_STR);
    J2CList * pngs = J2CList_new();
    J2CList * bins = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        const char * l = Str_toLower(File_getName(f));
        if ((File_isFile(f) && Str_endsWith(l, ".png"))) {
            J2CList_add(pngs, (void *)(f));
        } else if ((File_isFile(f) && Str_endsWith(l, ".bin.txt"))) {
            J2CList_add(bins, (void *)(f));
        }
        }
    }
    if ((J2CList_size(bins) == 0)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(bins); j2c_iNone++) {
        File * bin = (File *)J2CList_get(bins, j2c_iNone);
        {
        File * tmp = File_new2(sprDir, ".migrar_tmp");
        {
            J2CExFrame j2c_tf1;
            volatile int j2c_tr1 = 0;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
            if (setjmp(j2c_tf1.jb) == 0) {
                DumpMigrator_deleteTree(tmp);
                File_mkdirs(tmp);
                for (int32_t i = 0; (i < J2CList_size(pngs)); (i++)) {
                    {
                    DumpMigrator_writeAll(File_new2(tmp, Str_format("%03d.png", (int64_t)(i))), DumpMigrator_readAll(((File *)(J2CList_get(pngs, i)))));
                    }
                }
                int8_t * legacyBin = SprBuilder_2_buildBinFromText__0(bin);
                int8_t * newText = SprExtractor_sprBinExtractor(legacyBin, tmp);
                DumpMigrator_backupFile(bin, packRoot, backupRoot);
                DumpMigrator_writeAll(bin, newText);
                (r->converted++);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                    void * t = j2c_te1;
                    (void)t;
                    (r->failed++);
                    J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(File_getName(sprDir), "/"), File_getName(bin)), ": "), J2C_ex_toString(t)))));
                    DumpMigrator_log(J2C_concat(J2C_concat(J2C_concat("[DumpMigrator] falhou spr ", File_getAbsolutePath(bin)), ": "), J2C_ex_toString(t)));
                } else {
                    DumpMigrator_deleteTree(tmp);
                    j2c_tr1 = 1;
                    J2C_throw(j2c_te1);
                }
            }
            if (!j2c_tr1) {
                DumpMigrator_deleteTree(tmp);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void DumpMigrator_backupFile(File * f, File * packRoot, File * backupRoot) {
    File * dst = File_new2(backupRoot, DumpMigrator_relative(packRoot, f));
    if (File_exists(dst)) {
        return;
    }
    File_mkdirs(File_getParentFile(dst));
    DumpMigrator_writeAll(dst, DumpMigrator_readAll(f));
}

/* completo: 0 TODO */
void DumpMigrator_backupCompiledSiblings(File * txt, File * packRoot, File * backupRoot) {
    const char * n = File_getName(txt);
    const char * compiled = Str_sub2(n, 0, (Str_len(n) - 4));
    File * c = File_new2(File_getParentFile(txt), compiled);
    if (File_isFile(c)) {
        DumpMigrator_backupFile(c, packRoot, backupRoot);
    }
}

/* completo: 0 TODO */
const char * DumpMigrator_relative(File * root, File * f) {
    const char * a = File_getAbsolutePath(root);
    const char * b = File_getAbsolutePath(f);
    const char * rel = (Str_startsWith(b, a) ? Str_sub(b, Str_len(a)) : File_getName(f));
    while ((Str_startsWith(rel, "/") || Str_startsWith(rel, "\\"))) {
        (rel = Str_sub(rel, 1));
    }
    return rel;
}

/* completo: 0 TODO */
void DumpMigrator_markSkipped(Result * r, const char * name, const char * why) {
    J2CList_add(r->messages, (void *)(J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(name, ": ignorado ("), why), ")"))));
}

/* completo: 0 TODO */
void DumpMigrator_writeReport(File * backupRoot, const char * pac, Result * r) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File_mkdirs(backupRoot);
            J2CSB * sb = J2CSB_new();
            J2CSB_append(J2CSB_append(J2CSB_append(sb, "Migração do dump '"), pac), "' para o formato novo\n");
            J2CSB_append(J2CSB_append(sb, Result_toString(r)), "\n\n");
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(r->messages); j2c_iNone++) {
                const char * m = (const char *)J2CList_get(r->messages, j2c_iNone);
                J2CSB_appendC(J2CSB_append(sb, m), '\n');
            }
            DumpMigrator_writeAll(File_new2(backupRoot, "_relatorio_migracao.txt"), Str_getBytes(J2CSB_str(sb)));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
void DumpMigrator_log(const char * s) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            LogUtil_log(s);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * DumpMigrator_readAll(File * f) {
    InputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, (64 * 1024));
            int32_t volatile n;
            while (((n = InputStream_readArray(in, buf)) != (-1))) {
                ByteArrayOutputStream_write(out, buf, 0, n);
            }
            int8_t * j2c_return_2 = ByteArrayOutputStream_toByteArray(out);
            J2C_ex_pop(&j2c_tf1);
            InputStream_close(in);
            return j2c_return_2;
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
void DumpMigrator_writeAll(File * f, int8_t * data) {
    FileOutputStream * o = FileOutputStream_new(f);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(((OutputStream *)(o)), data);
    FileOutputStream_close(o);
}

/* completo: 0 TODO */
void DumpMigrator_deleteTree(File * f) {
    if (((f == NULL) || (!File_exists(f)))) {
        return;
    }
    File * * kids = File_listFiles(f);
    if ((kids != NULL)) {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
            File * k = kids[j2c_iNone];
            DumpMigrator_deleteTree(k);
        }
    }
    File_delete(f);
}

void DumpMigrator__clinit(void) {
    DumpMigrator_MARKER = ".dumpfmt";
    DumpMigrator_CURRENT = "2";
    DumpMigrator_BACKUP_DIR = "_backup_formato_antigo";
}

