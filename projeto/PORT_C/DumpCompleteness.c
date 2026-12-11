/* j2c v4: DumpCompleteness */
#include "j2c_all.h"

const char * DumpCompleteness_MANIFEST;
const char * DumpCompleteness_FORMAT_MARKER;
void DumpCompleteness___init(DumpCompleteness *self) {
    if (!self) return;
}

DumpCompleteness *DumpCompleteness_new(void) {
    DumpCompleteness *self = (DumpCompleteness *)J2C_OBJECT_CALLOC(1, sizeof(DumpCompleteness));
    if (!self) return NULL;
    self->__cls = DumpCompleteness_CLSID;
    DumpCompleteness___init(self);
    return self;
}

/* completo: 0 TODO */
bool DumpCompleteness_isComplete(File * folder) {
    if (((folder == NULL) || (!File_isDirectory(folder)))) {
        return false;
    }
    J2CList * expected = DumpCompleteness_readManifest(File_new2(folder, DumpCompleteness_MANIFEST));
    if ((J2CList_size(expected) == 0)) {
        {
        return (DumpMigrator_isCurrent(folder) && DumpCompleteness_hasPayloadFiles(folder));
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(expected); j2c_iNone++) {
        const char * rel = (const char *)J2CList_get(expected, j2c_iNone);
        {
        if ((!File_isFile(File_new2(folder, rel)))) {
            return false;
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool DumpCompleteness_hasPayloadFiles(File * folder) {
    File * * kids = File_listFiles(folder);
    if ((kids == NULL)) {
        return false;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
        File * kid = kids[j2c_iNone];
        {
        if (File_isDirectory(kid)) {
            {
            const char * name = File_getName(kid);
            if ((Str_startsWith(name, "#") || Str_startsWith(name, "_"))) {
                continue;
            }
            if (DumpCompleteness_hasPayloadFiles(kid)) {
                return true;
            }
            }
        } else if (((File_isFile(kid) && (!Str_eqIC(File_getName(kid), DumpCompleteness_FORMAT_MARKER))) && (!Str_eqIC(File_getName(kid), DumpCompleteness_MANIFEST)))) {
            {
            return true;
            }
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
J2CList * DumpCompleteness_fillMissing(File * projectFolder, File * tmpFolder, Extractor * extractor) {
    DumpCompleteness_deleteTree(tmpFolder);
    if (((!File_mkdirs(tmpFolder)) && (!File_isDirectory(tmpFolder)))) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Não foi possível criar a pasta temporária: ", ((const char *)(tmpFolder)))))))) return (J2CList *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            j2c_virt_run_0((void *)(extractor));
            J2CList * produced = J2CList_new();
            DumpCompleteness_collect(tmpFolder, "", produced);
            if ((J2CList_size(produced) == 0)) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("A extração não gerou arquivos para ", ((const char *)(projectFolder)))))))) { J2C_ex_pop(&j2c_tf1); DumpCompleteness_deleteTree(tmpFolder); return (J2CList *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            if (((!File_isDirectory(projectFolder)) && (!File_mkdirs(projectFolder)))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Não foi possível criar a pasta do Dump: ", ((const char *)(projectFolder)))))))) { J2C_ex_pop(&j2c_tf1); DumpCompleteness_deleteTree(tmpFolder); return (J2CList *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(produced); j2c_iNone++) {
                const char * rel = (const char *)J2CList_get(produced, j2c_iNone);
                {
                File * target = File_new2(projectFolder, rel);
                if (File_exists(target)) {
                    continue;
                }
                File * src = File_new2(tmpFolder, rel);
                File * parent = File_getParentFile(target);
                if ((((parent != NULL) && (!File_isDirectory(parent))) && (!File_mkdirs(parent)))) {
                    {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Não foi possível criar: ", ((const char *)(parent)))))))) { J2C_ex_pop(&j2c_tf1); DumpCompleteness_deleteTree(tmpFolder); return (J2CList *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                    }
                }
                DumpCompleteness_copy(src, target);
                }
            }
            DumpCompleteness_writeManifest(File_new2(projectFolder, DumpCompleteness_MANIFEST), produced);
            J2CList * j2c_return_2 = produced;
            J2C_ex_pop(&j2c_tf1);
            DumpCompleteness_deleteTree(tmpFolder);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                DumpCompleteness_deleteTree(tmpFolder);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            DumpCompleteness_deleteTree(tmpFolder);
        }
    }
}

/* completo: 0 TODO */
void DumpCompleteness_collect(File * dir, const char * prefix, J2CList * out) {
    File * * kids = File_listFiles(dir);
    if ((kids == NULL)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
        File * kid = kids[j2c_iNone];
        {
        const char * name = File_getName(kid);
        if (File_isDirectory(kid)) {
            {
            DumpCompleteness_collect(kid, J2C_concat(J2C_concat(prefix, name), "/"), out);
            }
        } else if (((File_isFile(kid) && (!Str_eqIC(name, DumpCompleteness_FORMAT_MARKER))) && (!Str_eqIC(name, DumpCompleteness_MANIFEST)))) {
            {
            J2CList_add(out, (void *)(J2C_strkeep(J2C_concat(prefix, name))));
            }
        }
        }
    }
}

/* completo: 0 TODO */
J2CList * DumpCompleteness_readManifest(File * manifest) {
    J2CList * out = J2CList_new();
    if ((!File_isFile(manifest))) {
        return out;
    }
    BufferedReader * volatile r = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (r = BufferedReader_new(InputStreamReader_new(FileInputStream_new(manifest), "UTF-8")));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(r)) != NULL)) {
                {
                (line = Str_trim(line));
                if (((Str_len(line) == 0) || Str_startsWith(line, "#"))) {
                    continue;
                }
                if ((Str_contains(line, "..") || Str_startsWith(line, "/"))) {
                    J2CList * j2c_return_2 = J2CList_new();
                    J2C_ex_pop(&j2c_tf1);
                    DumpCompleteness_closeQuietly(r);
                    return j2c_return_2;
                }
                J2CList_add(out, (void *)(J2C_strkeep(line)));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2CList * j2c_return_3 = J2CList_new();
                DumpCompleteness_closeQuietly(r);
                return j2c_return_3;
            } else {
                DumpCompleteness_closeQuietly(r);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            DumpCompleteness_closeQuietly(r);
        }
    }
    return out;
}

/* corrigido: grava o manifesto direto no arquivo (BufferedWriter_newFile), como o Java */
void DumpCompleteness_writeManifest(File * manifest, J2CList * names) {
    BufferedWriter * w = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (w = BufferedWriter_newFile(manifest));
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(names); j2c_iNone++) {
        const char * n = (const char *)J2CList_get(names, j2c_iNone);
        {
        BufferedWriter_write(w, n);
        BufferedWriter_writeChar(w, '\n');
        }
    }
    if ((w != NULL)) {
        BufferedWriter_close(w);
    }
}

/* completo: 0 TODO */
void DumpCompleteness_copy(File * src, File * dst) {
    InputStream * volatile in = NULL;
    OutputStream * volatile out = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (in = FileInputStream_new(src));
            (out = FileOutputStream_new(dst));
            int8_t * buf = J2C_NEWARR(int8_t, (64 * 1024));
            int32_t volatile n;
            while (((n = InputStream_readArray(in, buf)) > 0)) {
                OutputStream_write(out, buf, 0, n);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                DumpCompleteness_closeQuietly(in);
                DumpCompleteness_closeQuietly(out);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            DumpCompleteness_closeQuietly(in);
            DumpCompleteness_closeQuietly(out);
        }
    }
}

/* completo: 0 TODO */
void DumpCompleteness_deleteTree(File * f) {
    if (((f == NULL) || (!File_exists(f)))) {
        return;
    }
    File * * kids = File_listFiles(f);
    if ((kids != NULL)) {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
            File * kid = kids[j2c_iNone];
            DumpCompleteness_deleteTree(kid);
        }
    }
    File_delete(f);
}

/* completo: 0 TODO */
void DumpCompleteness_closeQuietly(Closeable * c) {
    if ((c == NULL)) {
        return;
    }
    /* j2c_virt_close_0 despacha por ID de classe e ignora os streams do shim: o close virava no-op e o ultimo buffer
       do copy() so ia para o disco na saida do processo (o build lia o .dac.txt cortado). fp e o 1o membro de
       InputStream/OutputStream/BufferedWriter. */
    FILE * * fp = (FILE * *)c;
    if (*fp != NULL) {
        fclose(*fp);
        *fp = NULL;
    }
}

void DumpCompleteness__clinit(void) {
    DumpCompleteness_MANIFEST = ".dumpfiles";
    DumpCompleteness_FORMAT_MARKER = ".dumpfmt";
}

