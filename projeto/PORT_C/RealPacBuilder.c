/* j2c v4: RealPacBuilder */
#include "j2c_all.h"

int32_t RealPacBuilder_TYPE_PNG;
int32_t RealPacBuilder_TYPE_ACT;
int32_t RealPacBuilder_TYPE_BIN;
int32_t RealPacBuilder_TYPE_CNV;
int32_t RealPacBuilder_TYPE_DAC;
int32_t RealPacBuilder_TYPE_GDT;
int32_t RealPacBuilder_TYPE_SPR;
int32_t RealPacBuilder_TYPE_WAV;
int32_t RealPacBuilder_TYPE_VID;
int32_t RealPacBuilder_TYPE_WEBP;
Comparator * RealPacBuilder_BY_NAME;
void RealPacBuilder___init(RealPacBuilder *self) {
    if (!self) return;
}

RealPacBuilder *RealPacBuilder_new(void) {
    RealPacBuilder *self = (RealPacBuilder *)J2C_OBJECT_CALLOC(1, sizeof(RealPacBuilder));
    if (!self) return NULL;
    self->__cls = RealPacBuilder_CLSID;
    RealPacBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
void RealPacBuilder_buildSingle(File * packDir, File * outRoot, ProgressCallback * cb) {
    if (HelpFolder_isHelp(packDir)) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * packName = File_getName(packDir);
            const char * pacFileName = (Str_endsWith(Str_toLower(packName), ".pac") ? packName : J2C_concat(packName, ".pac"));
            if ((cb != NULL)) {
                j2c_virt_onBuildStart_3((void *)(cb), pacFileName, 0, 1);
            }
            int8_t * pacData = RealPacBuilder_packFolderToBytes(packDir, pacFileName, cb);
            RealPacBuilder_saveBytes(File_new2(outRoot, pacFileName), pacData);
            if ((cb != NULL)) {
                j2c_virt_onBuildDone_1((void *)(cb), pacFileName);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                if ((cb != NULL)) {
                    j2c_virt_onError_1((void *)(cb), J2C_ex_getMessage(e));
                }
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * RealPacBuilder_packFolder(File * folder) {
    return RealPacBuilder_packFolderToBytes(folder, File_getName(folder), NULL);
}

/* completo: 0 TODO */
int32_t RealPacBuilder_detectType(const char * lowerName) {
    if (Str_endsWith(lowerName, ".png")) {
        return RealPacBuilder_TYPE_PNG;
    }
    if (Str_endsWith(lowerName, ".wav")) {
        return RealPacBuilder_TYPE_WAV;
    }
    if (Str_endsWith(lowerName, ".act")) {
        return RealPacBuilder_TYPE_ACT;
    }
    if (Str_endsWith(lowerName, ".bin")) {
        return RealPacBuilder_TYPE_BIN;
    }
    if (Str_endsWith(lowerName, ".cnv")) {
        return RealPacBuilder_TYPE_CNV;
    }
    if (Str_endsWith(lowerName, ".dac")) {
        return RealPacBuilder_TYPE_DAC;
    }
    if (Str_endsWith(lowerName, ".gdt")) {
        return RealPacBuilder_TYPE_GDT;
    }
    if (Str_endsWith(lowerName, ".mp4")) {
        return RealPacBuilder_TYPE_VID;
    }
    if (Str_endsWith(lowerName, ".webp")) {
        return RealPacBuilder_TYPE_WEBP;
    }
    return (-1);
}

/* completo: 0 TODO */
int8_t * RealPacBuilder_packFolderToBytes(File * folder, const char * currentPacName, ProgressCallback * cb) {
    File * * files = File_listFiles(folder);
    if ((files == NULL)) {
        return J2C_ARRLIT(int8_t, 2, 0, 0);
    }
    /* sort: comparator nao resolvido */ (void)(RealPacBuilder_BY_NAME);
    J2CList * segments = J2CList_new();
    J2CList * types = J2CList_new();
    for (int32_t i = 0; (i < J2C_ALEN(files)); (i++)) {
        {
        File * f = files[i];
        const char * name = Str_toLower(File_getName(f));
        int8_t * seg;
        int32_t type;
        if (File_isDirectory(f)) {
            {
            if ((!Str_endsWith(name, ".spr"))) {
                continue;
            }
            (seg = RealPacBuilder_packSpr(f));
            (type = RealPacBuilder_TYPE_SPR);
            }
        } else {
            {
            (type = RealPacBuilder_detectType(name));
            if ((type == (-1))) {
                continue;
            }
            if (((type == RealPacBuilder_TYPE_BIN) && PacBuilder_isTextualBin(f))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat(J2C_concat("BIN textual sem compilação: ", File_getName(f)), " (rode PacBuilder.build antes de empacotar)")))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            (seg = RealPacBuilder_readBytes(f));
            }
        }
        J2CList_add(segments, (void *)(seg));
        J2CList_add(types, J2C_box(type));
        if ((cb != NULL)) {
            j2c_virt_onSegmentPacked_4((void *)(cb), currentPacName, i, File_getName(f), J2C_ALEN(seg));
        }
        }
    }
    return RealPacBuilder_assemble(segments, types);
}

/* completo: 0 TODO */
int8_t * RealPacBuilder_packSpr(File * dir) {
    File * * files = File_listFiles(dir);
    J2CList * segments = J2CList_new();
    J2CList * types = J2CList_new();
    if ((files != NULL)) {
        {
        /* sort: comparator nao resolvido */ (void)(RealPacBuilder_BY_NAME);
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
            File * f = files[j2c_iNone];
            {
            if ((!File_isFile(f))) {
                continue;
            }
            const char * n = Str_toLower(File_getName(f));
            int32_t t = (Str_endsWith(n, ".bin") ? RealPacBuilder_TYPE_BIN : (Str_endsWith(n, ".png") ? RealPacBuilder_TYPE_PNG : (Str_endsWith(n, ".webp") ? RealPacBuilder_TYPE_WEBP : (-1))));
            if ((t == (-1))) {
                continue;
            }
            if (((t == RealPacBuilder_TYPE_BIN) && PacBuilder_isTextualBin(f))) {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat(J2C_concat("BIN textual sem compilação em .spr: ", File_getName(f)), " (rode PacBuilder.build antes de empacotar)")))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            J2CList_add(segments, (void *)(RealPacBuilder_readBytes(f)));
            J2CList_add(types, J2C_box(t));
            }
        }
        }
    }
    return RealPacBuilder_assemble(segments, types);
}

/* completo: 0 TODO */
int8_t * RealPacBuilder_assemble(J2CList * segments, J2CList * types) {
    ByteArrayOutputStream * header = ByteArrayOutputStream_new();
    ByteArrayOutputStream * data = ByteArrayOutputStream_new();
    int32_t count = J2CList_size(segments);
    ByteArrayOutputStream_writeArray(header, (count & 0xFF));
    ByteArrayOutputStream_writeArray(header, ((count >> 8) & 0xFF));
    int32_t currentOffset = 0;
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int8_t * segData = ((int8_t *)(J2CList_get(segments, i)));
        int32_t type = J2C_unboxi(J2CList_get(types, i));
        RealPacBuilder_writeUint32LE(header, currentOffset);
        RealPacBuilder_writeUint32LE(header, J2C_ALEN(segData));
        ByteArrayOutputStream_writeArray(header, ((type >> 24) & 0xFF));
        ByteArrayOutputStream_writeArray(header, ((type >> 16) & 0xFF));
        ByteArrayOutputStream_writeArray(header, ((type >> 8) & 0xFF));
        ByteArrayOutputStream_writeArray(header, (type & 0xFF));
        RealPacBuilder_writeUint32LE(header, 0);
        ByteArrayOutputStream_writeArray(data, segData);
        (currentOffset += J2C_ALEN(segData));
        }
    }
    ByteArrayOutputStream_writeArray(header, ByteArrayOutputStream_toByteArray(data));
    return ByteArrayOutputStream_toByteArray(header);
}

/* completo: 0 TODO */
void RealPacBuilder_writeUint32LE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, ((v >> 8) & 0xFF));
    OutputStream_writeArray(os, ((v >> 16) & 0xFF));
    OutputStream_writeArray(os, ((v >> 24) & 0xFF));
}

/* completo: 0 TODO */
int8_t * RealPacBuilder_readBytes(File * f) {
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

/* completo: 0 TODO */
void RealPacBuilder_saveBytes(File * f, int8_t * data) {
    if ((!File_exists(File_getParentFile(f)))) {
        File_mkdirs(File_getParentFile(f));
    }
    FileOutputStream * fos = FileOutputStream_new(f);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(((OutputStream *)(fos)), data);
    FileOutputStream_close(fos);
}

void RealPacBuilder__clinit(void) {
    RealPacBuilder_TYPE_PNG = 0x706E6700;
    RealPacBuilder_TYPE_ACT = 0x61637400;
    RealPacBuilder_TYPE_BIN = 0x62696E00;
    RealPacBuilder_TYPE_CNV = 0x636E7600;
    RealPacBuilder_TYPE_DAC = 0x64616300;
    RealPacBuilder_TYPE_GDT = 0x67647400;
    RealPacBuilder_TYPE_SPR = 0x73707200;
    RealPacBuilder_TYPE_WAV = 0x77617600;
    RealPacBuilder_TYPE_VID = 0x76696400;
    RealPacBuilder_TYPE_WEBP = 0x77656200;
    RealPacBuilder_BY_NAME = RealPacBuilder_anon1_new();
}

