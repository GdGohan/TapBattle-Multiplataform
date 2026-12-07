/* j2c v4: DbExtractor */
#include "j2c_all.h"

void DbExtractor___init(DbExtractor *self) {
    if (!self) return;
}

DbExtractor *DbExtractor_new(void) {
    DbExtractor *self = (DbExtractor *)J2C_OBJECT_CALLOC(1, sizeof(DbExtractor));
    if (!self) return NULL;
    self->__cls = DbExtractor_CLSID;
    DbExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void DbExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    DbExtractor_extractDb(data, File_new2(outDir, J2C_concat(index, ".db")));
}

/* parcial: 5 TODO */
void DbExtractor_extractDb(int8_t * data, File * baseOut) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayInputStream * bais = J2C_TODO("new de classe externa", "ByteArrayInputStream");
            POIFSFileSystem * fs = J2C_TODO("new de classe externa", "POIFSFileSystem");
            DirectoryNode * root = J2C_TODO("metodo de objeto externo", "POIFSFileSystem.getRoot");
            File * rootDir = File_new(J2C_concat(File_getAbsolutePath(baseOut), "_streams"));
            if ((!File_exists(rootDir))) {
                File_mkdirs(rootDir);
            }
            DbExtractor_dumpDirectory(root, rootDir);
            J2C_TODO("close de recurso sem stub", "POIFSFileSystem");
            J2C_TODO("close de recurso sem stub", "ByteArrayInputStream");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
}

/* parcial: 2 TODO */
void DbExtractor_dumpDirectory(DirectoryNode * dir, File * outDir) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(dir); j2c_iNone++) {
        Entry * entry = (Entry *)J2CList_get(dir, j2c_iNone);
        {
        if (J2C_isinst((const void *)(entry), (int32_t)(0))) {
            {
            DirectoryNode * sub = ((DirectoryNode *)(entry));
            File * subDir = File_new2(outDir, DbExtractor_sanitize(J2C_TODO("metodo de objeto externo", "DirectoryNode.getName")));
            if ((!File_exists(subDir))) {
                File_mkdirs(subDir);
            }
            DbExtractor_dumpDirectory(sub, subDir);
            }
        } else if (J2C_isinst((const void *)(entry), (int32_t)(0))) {
            {
            DocumentNode * doc = ((DocumentNode *)(entry));
            File * outFile = File_new2(outDir, DbExtractor_sanitize(J2C_TODO("metodo de objeto externo", "DocumentNode.getName")));
            DbExtractor_extractDocument(doc, outFile);
            }
        }
        }
    }
}

/* parcial: 4 TODO */
void DbExtractor_extractDocument(DocumentNode * doc, File * outFile) {
    int8_t * volatile data;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            DocumentInputStream * dis = J2C_TODO("new de classe externa", "DocumentInputStream");
            (data = J2C_NEWARR(int8_t, J2C_TODO("metodo de objeto externo", "DocumentNode.getSize")));
            J2C_TODO("metodo de objeto externo", "DocumentInputStream.readFully");
            J2C_TODO("close de recurso sem stub", "DocumentInputStream");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(outFile);
        OutputStream_writeArray(((OutputStream *)(fos)), data);
        FileOutputStream_close(fos);
    }
    DbExtractor_extractEmbeddedAssets(data, File_getParentFile(outFile), File_getName(outFile));
    DbExtractor_tryGenerateTxt(data, outFile);
}

/* completo: 0 TODO */
void DbExtractor_extractEmbeddedAssets(int8_t * data, File * dir, const char * baseName) {
    int32_t off;
    (off = DbExtractor_findSignature(data, J2C_ARRLIT(int8_t, 2, ((int8_t)(0xFF)), ((int8_t)(0xD8)))));
    if ((off >= 0)) {
        {
        DbExtractor_saveSlice(data, off, (J2C_ALEN(data) - off), File_new2(dir, J2C_concat(baseName, ".jpg")));
        return;
        }
    }
    (off = DbExtractor_findSignature(data, J2C_ARRLIT(int8_t, 4, ((int8_t)(0x89)), 0x50, 0x4E, 0x47)));
    if ((off >= 0)) {
        {
        DbExtractor_saveSlice(data, off, (J2C_ALEN(data) - off), File_new2(dir, J2C_concat(baseName, ".png")));
        return;
        }
    }
    (off = DbExtractor_findSignature(data, J2C_ARRLIT(int8_t, 2, 0x42, 0x4D)));
    if ((off >= 0)) {
        {
        DbExtractor_saveSlice(data, off, (J2C_ALEN(data) - off), File_new2(dir, J2C_concat(baseName, ".bmp")));
        return;
        }
    }
    (off = DbExtractor_findSignature(data, J2C_ARRLIT(int8_t, 4, 0x38, 0x42, 0x50, 0x53)));
    if ((off >= 0)) {
        {
        DbExtractor_saveSlice(data, off, (J2C_ALEN(data) - off), File_new2(dir, J2C_concat(baseName, ".psd")));
        }
    }
}

/* parcial: 6 TODO */
void DbExtractor_tryGenerateTxt(int8_t * data, File * binFile) {
    int32_t printable = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(data); j2c_iNone++) {
        int8_t b = data[j2c_iNone];
        {
        int32_t c = (b & 0xFF);
        if (((((c == 0x09) || (c == 0x0A)) || (c == 0x0D)) || ((c >= 0x20) && (c <= 0x7E)))) {
            (printable++);
        }
        }
    }
    if ((printable < (J2C_ALEN(data) * 0.6))) {
        return;
    }
    File * txt = File_new2(File_getParentFile(binFile), J2C_concat(File_getName(binFile), ".txt"));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        OutputStreamWriter * w = J2C_TODO("new de classe externa", "OutputStreamWriter");
        j2c_virt_write_1((void *)(w), Str_fromBytes(data));
        J2C_TODO("close de recurso sem stub", "OutputStreamWriter");
    }
}

/* completo: 0 TODO */
int32_t DbExtractor_findSignature(int8_t * data, int8_t * sig) {
    for (int32_t i = 0; (i <= (J2C_ALEN(data) - J2C_ALEN(sig))); (i++)) {
        {
        for (int32_t j = 0; (j < J2C_ALEN(sig)); (j++)) {
            {
            if ((data[(i + j)] != sig[j])) {
                goto J2C_CONT_1;
            }
            }
        }
        return i;
        }
    J2C_CONT_1:;
    }
    J2C_BRK_1:;
    return (-1);
}

/* completo: 0 TODO */
void DbExtractor_saveSlice(int8_t * data, int32_t off, int32_t len, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(out);
        OutputStream_write(((OutputStream *)(fos)), data, off, len);
        FileOutputStream_close(fos);
    }
}

/* completo: 0 TODO */
const char * DbExtractor_sanitize(const char * s) {
    return Str_replaceAll(s, "[\\\\/:*?\"<>|]", "_");
}

