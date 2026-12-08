/* j2c v4: NetSync */
#include "j2c_all.h"

int32_t NetSync_CHARS;
int32_t NetSync_CARDS;
int32_t NetSync_MAX_FILE;
const char * * NetSync_SIM_FILES;
File * NetSync_overlay;
bool NetSync_iAmReference;
int32_t NetSync_weakestMemMB;
int32_t NetSync_HEADER;
int32_t NetSync_HASHES;
void NetSync___init(NetSync *self) {
    if (!self) return;
}

NetSync *NetSync_new(void) {
    NetSync *self = (NetSync *)J2C_OBJECT_CALLOC(1, sizeof(NetSync));
    if (!self) return NULL;
    self->__cls = NetSync_CLSID;
    NetSync___init(self);
    return self;
}

/* completo: 0 TODO */
File * NetSync_overlayFile(const char * filename, File * current) {
    File * o = NetSync_overlay;
    if (((o == NULL) || (filename == NULL))) {
        return current;
    }
    const char * n = Str_replace(filename, "\\", "/");
    for (int32_t i = 0; (i < J2C_ALEN(NetSync_SIM_FILES)); (i++)) {
        {
        if (Str_eq(NetSync_SIM_FILES[i], n)) {
            {
            File * f = File_new2(o, n);
            return (File_isFile(f) ? f : current);
            }
        }
        }
    }
    return current;
}

/* completo: 0 TODO */
void NetSync_clear(void) {
    (NetSync_overlay = NULL);
    (NetSync_iAmReference = true);
    (NetSync_weakestMemMB = 0);
}

/* parcial: 2 TODO */
int32_t NetSync_memoryMB(void) {
    int64_t mb = Runtime_maxMemory() / (1024 * 1024);
    return (int32_t)(mb < 1 ? 1 : mb > 1000000 ? 1000000 : mb);
}

/* completo: 0 TODO */
int8_t * NetSync_readSmall(File * f) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((((f == NULL) || (!File_isFile(f))) || (File_length(f) > NetSync_MAX_FILE))) {
                int8_t * j2c_return_2 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            int8_t * j2c_return_3 = Utility_getBytes(FileInputStream_new(f));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
bool NetSync_isLogicType(int32_t t) {
    return ((((t == 0x62696E00) || (t == 0x636E7600)) || (t == 0x64616300)) || (t == 0x61637400));
}

/* completo: 0 TODO */
int32_t NetSync_getIntLE(int8_t * b, int32_t at) {
    return ((((b[at] & 255) | ((b[(at + 1)] & 255) << 8)) | ((b[(at + 2)] & 255) << 16)) | ((b[(at + 3)] & 255) << 24));
}

/* completo: 0 TODO */
int32_t NetSync_mix(int32_t h, int8_t * b, int32_t n) {
    for (int32_t i = 0; (i < n); (i++)) {
        (h = ((h * 16777619) ^ (b[i] & 255)));
    }
    return h;
}

/* completo: 0 TODO */
int32_t NetSync_fingerprint(File * f) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((f == NULL) || (!File_isFile(f)))) {
                int32_t j2c_return_2 = 0;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            int64_t len = File_length(f);
            if ((len <= 0)) {
                int32_t j2c_return_3 = 0;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            int32_t logic = NetSync_logicFingerprint(f, len);
            if ((logic != 0)) {
                int32_t j2c_return_4 = logic;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
            }
            int32_t volatile h = ((((int32_t)(len)) * 31) + 7);
            FileInputStream * in = FileInputStream_new(f);
            {
                J2CExFrame j2c_tf5;
                volatile int j2c_tr5 = 0;
                static const int32_t j2c_tc5[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
                if (setjmp(j2c_tf5.jb) == 0) {
                    int8_t * buf = J2C_NEWARR(int8_t, 4096);
                    int32_t n = InputStream_readBuf(((InputStream *)(in)), buf, 0, J2C_ALEN(buf));
                    (h = NetSync_mix(h, buf, n));
                    J2C_ex_pop(&j2c_tf5);
                } else {
                    void *j2c_te5 = j2c_tf5.exc;
                    {
                        FileInputStream_close(in);
                        j2c_tr5 = 1;
                        J2C_throw(j2c_te5);
                    }
                }
                if (!j2c_tr5) {
                    FileInputStream_close(in);
                }
            }
            int32_t j2c_return_6 = ((h == 0) ? 1 : h);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_6;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return 1;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t NetSync_logicFingerprint(File * f, int64_t len) {
    FileInputStream * in = FileInputStream_new(f);
    int8_t * volatile table;
    int32_t volatile count;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * head = J2C_NEWARR(int8_t, 2);
            if ((InputStream_readBuf(((InputStream *)(in)), head, 0, 2) != 2)) {
                int32_t j2c_return_2 = 0;
                J2C_ex_pop(&j2c_tf1);
                FileInputStream_close(in);
                return j2c_return_2;
            }
            (count = ((head[0] & 255) + ((head[1] & 255) << 8)));
            if ((((count <= 0) || (count > 4096)) || (((((int64_t)(count)) * 16) + 2) > len))) {
                int32_t j2c_return_3 = 0;
                J2C_ex_pop(&j2c_tf1);
                FileInputStream_close(in);
                return j2c_return_3;
            }
            (table = J2C_NEWARR(int8_t, (count * 16)));
            NetSync_readFully(in, table, J2C_ALEN(table));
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
    int64_t base = ((((int64_t)(count)) * 16) + 2);
    int32_t volatile h = 17;
    int32_t blocks = 0;
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t at = (i * 16);
        int64_t off = (NetSync_getIntLE(table, at) & 0xFFFFFFFF);
        int64_t size = (NetSync_getIntLE(table, (at + 4)) & 0xFFFFFFFF);
        int32_t type = (((((table[(at + 8)] & 255) << 24) | ((table[(at + 9)] & 255) << 16)) | ((table[(at + 10)] & 255) << 8)) | (table[(at + 11)] & 255));
        if ((((off + size) + base) > len)) {
            return 0;
        }
        if ((!NetSync_isLogicType(type))) {
            continue;
        }
        (h = ((h * 31) + type));
        (h = ((h * 31) + ((int32_t)(size))));
        int32_t take = ((int32_t)(J2C_minL(size, 1024LL)));
        if ((take > 0)) {
            {
            FileInputStream * r = FileInputStream_new(f);
            {
                J2CExFrame j2c_tf4;
                volatile int j2c_tr4 = 0;
                static const int32_t j2c_tc4[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                if (setjmp(j2c_tf4.jb) == 0) {
                    InputStream_skip(((InputStream *)(r)), (base + off));
                    int8_t * buf = J2C_NEWARR(int8_t, take);
                    NetSync_readFully(r, buf, take);
                    (h = NetSync_mix(h, buf, take));
                    J2C_ex_pop(&j2c_tf4);
                } else {
                    void *j2c_te4 = j2c_tf4.exc;
                    {
                        FileInputStream_close(r);
                        j2c_tr4 = 1;
                        J2C_throw(j2c_te4);
                    }
                }
                if (!j2c_tr4) {
                    FileInputStream_close(r);
                }
            }
            }
        }
        (blocks++);
        }
    }
    if ((blocks == 0)) {
        return 0;
    }
    return ((h == 0) ? 1 : h);
}

/* completo: 0 TODO */
int32_t NetSync_hashFiles(Context * ctx, const char * * names) {
    int32_t h = 17;
    for (int32_t i = 0; (i < J2C_ALEN(names)); (i++)) {
        {
        if (AndroidData_privatem) {
            {
            if ((!Utility_checkFile(ctx, names[i]))) {
                return 0;
            }
            (h = ((h * 31) + 1));
            continue;
            }
        }
        int32_t f = NetSync_fingerprint(AndroidData_getFile(ctx, names[i]));
        if ((f == 0)) {
            return 0;
        }
        (h = ((h * 31) + f));
        }
    }
    return ((h == 0) ? 1 : h);
}

/* completo: 0 TODO */
void NetSync_putByte(ByteArrayOutputStream * o, int32_t v) {
    int8_t * b = J2C_NEWARR(int8_t, 1);
    (b[0] = ((int8_t)(v)));
    ByteArrayOutputStream_write(o, b, 0, 1);
}

/* completo: 0 TODO */
void NetSync_putInt(ByteArrayOutputStream * o, int32_t v) {
    int8_t * b = J2C_NEWARR(int8_t, 4);
    (b[0] = ((int8_t)(((uint32_t)(intptr_t)(v) >> (24)))));
    (b[1] = ((int8_t)(((uint32_t)(intptr_t)(v) >> (16)))));
    (b[2] = ((int8_t)(((uint32_t)(intptr_t)(v) >> (8)))));
    (b[3] = ((int8_t)(v)));
    ByteArrayOutputStream_write(o, b, 0, 4);
}

/* completo: 0 TODO */
int32_t NetSync_getInt(int8_t * b, int32_t at) {
    return (((((b[at] & 255) << 24) | ((b[(at + 1)] & 255) << 16)) | ((b[(at + 2)] & 255) << 8)) | (b[(at + 3)] & 255));
}

/* completo: 0 TODO */
void NetSync_readFully(InputStream * in, int8_t * b, int32_t len) {
    int32_t n = 0;
    while ((n < len)) {
        {
        int32_t k = InputStream_readBuf(in, b, n, (len - n));
        if ((k < 0)) {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("TCB2: conexao fechada no handshake"))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
        }
        (n += k);
        }
    }
}

/* completo: 0 TODO */
int8_t * NetSync_buildHello(Context * ctx, bool server, int32_t mem) {
    ByteArrayOutputStream * files = ByteArrayOutputStream_new();
    int32_t count = 0;
    for (int32_t i = 0; (i < J2C_ALEN(NetSync_SIM_FILES)); (i++)) {
        {
        int8_t * d = NetSync_readSmall(AndroidData_getFile(ctx, NetSync_SIM_FILES[i]));
        if ((d == NULL)) {
            continue;
        }
        NetSync_putByte(files, i);
        NetSync_putInt(files, J2C_ALEN(d));
        ByteArrayOutputStream_write(files, d, 0, J2C_ALEN(d));
        (count++);
        }
    }
    int8_t * fb = ByteArrayOutputStream_toByteArray(files);
    ByteArrayOutputStream * o = ByteArrayOutputStream_new();
    NetSync_putByte(o, 'T');
    NetSync_putByte(o, 'C');
    NetSync_putByte(o, 'B');
    NetSync_putByte(o, '2');
    NetSync_putInt(o, mem);
    NetSync_putByte(o, (server ? 1 : 0));
    NetSync_putByte(o, count);
    NetSync_putInt(o, J2C_ALEN(fb));
    for (int32_t i = 0; (i < NetSync_CHARS); (i++)) {
        {
        const char * n = Utility_InttoString(2, i);
        NetSync_putInt(o, NetSync_hashFiles(ctx, J2C_ARRLIT(const char *, 3, J2C_strkeep(J2C_concat(J2C_concat("char", n), ".pac")), J2C_strkeep(J2C_concat(J2C_concat("chardemo", n), ".pac")), J2C_strkeep(J2C_concat(J2C_concat("charf00", n), ".pac")))));
        }
    }
    for (int32_t i = 0; (i < NetSync_CARDS); (i++)) {
        {
        NetSync_putInt(o, ((i < 1000) ? NetSync_hashFiles(ctx, J2C_ARRLIT(const char *, 1, J2C_strkeep(J2C_concat(J2C_concat("card", Utility_InttoString(3, i)), ".pac")))) : 0));
        }
    }
    ByteArrayOutputStream_write(o, fb, 0, J2C_ALEN(fb));
    return ByteArrayOutputStream_toByteArray(o);
}

/* completo: 0 TODO */
bool NetSync_peerIsReference(int32_t mine, int32_t peer, bool iAmServer, bool peerIsServer) {
    if ((peer != mine)) {
        return (peer < mine);
    }
    return (peerIsServer && (!iAmServer));
}

/* completo: 0 TODO */
int8_t * NetSync_handshake(Context * ctx, InputStream * in, OutputStream * out, bool server, File * cacheDir) {
    NetSync_clear();
    int32_t mymem = NetSync_memoryMB();
    int8_t * mine = NetSync_buildHello(ctx, server, mymem);
    OutputStream_write(out, mine, 0, J2C_ALEN(mine));
    OutputStream_flush(out);
    int8_t * head = J2C_NEWARR(int8_t, NetSync_HEADER);
    NetSync_readFully(in, head, NetSync_HEADER);
    if (((((head[0] != 'T') || (head[1] != 'C')) || (head[2] != 'B')) || (head[3] != '2'))) {
        return NULL;
    }
    int32_t peerMem = NetSync_getInt(head, 4);
    bool peerServer = (head[8] != 0);
    int32_t count = (head[9] & 255);
    int32_t fileBytes = NetSync_getInt(head, 10);
    if (((fileBytes < 0) || (fileBytes > (J2C_ALEN(NetSync_SIM_FILES) * (NetSync_MAX_FILE + 8))))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("TCB2: tamanho invalido"))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    int8_t * hashes = J2C_NEWARR(int8_t, NetSync_HASHES);
    NetSync_readFully(in, hashes, NetSync_HASHES);
    int8_t * fb = J2C_NEWARR(int8_t, fileBytes);
    NetSync_readFully(in, fb, fileBytes);
    int8_t * common = J2C_NEWARR(int8_t, ((4 + 32) + 128));
    (common[0] = 'T');
    (common[1] = 'C');
    (common[2] = 'B');
    (common[3] = '1');
    for (int32_t i = 0; (i < (NetSync_CHARS + NetSync_CARDS)); (i++)) {
        {
        int32_t theirs = NetSync_getInt(hashes, (i * 4));
        int32_t mineH = NetSync_getInt(mine, (NetSync_HEADER + (i * 4)));
        if (((mineH == 0) || (mineH != theirs))) {
            continue;
        }
        if ((i < NetSync_CHARS)) {
            (common[(4 + (i / 8))] |= (1 << (i & 7)));
        } else if (((i - NetSync_CHARS) < 1000)) {
            (common[(36 + ((i - NetSync_CHARS) / 8))] |= (1 << ((i - NetSync_CHARS) & 7)));
        }
        }
    }
    bool peerRef = NetSync_peerIsReference(mymem, peerMem, server, peerServer);
    (NetSync_weakestMemMB = J2C_minI(mymem, peerMem));
    (NetSync_iAmReference = (!peerRef));
    if ((peerRef && (cacheDir != NULL))) {
        {
        File * root = File_new2(cacheDir, "netsync");
        int32_t at = 0;
        for (int32_t k = 0; ((k < count) && ((at + 5) <= J2C_ALEN(fb))); (k++)) {
            {
            int32_t idx = (fb[at] & 255);
            int32_t len = NetSync_getInt(fb, (at + 1));
            (at += 5);
            if (((len < 0) || ((at + len) > J2C_ALEN(fb)))) {
                break;
            }
            if ((idx < J2C_ALEN(NetSync_SIM_FILES))) {
                {
                File * f = File_new2(root, NetSync_SIM_FILES[idx]);
                File_mkdirs(File_getParentFile(f));
                FileOutputStream * fo = FileOutputStream_new(f);
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                OutputStream_write(((OutputStream *)(fo)), fb, at, len);
                FileOutputStream_close(fo);
                }
            }
            (at += len);
            }
        }
        (NetSync_overlay = root);
        }
    }
    LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("NetSync: referencia = ", (NetSync_iAmReference ? "este aparelho" : "o outro")), ", memoria "), Str_valueOfI((int32_t)(mymem))), "/"), Str_valueOfI((int32_t)(peerMem))), " MB"));
    return common;
}

void NetSync__clinit(void) {
    NetSync_CHARS = 256;
    NetSync_CARDS = 1024;
    NetSync_MAX_FILE = (16 * 1024);
    NetSync_SIM_FILES = J2C_ARRLIT(const char *, 4, "Config/BackDestruction.dac", "Config/StageLimit.dac", "Config/CharTransformation.dac", "Config/SwapChar.dac");
    NetSync_iAmReference = true;
    NetSync_HEADER = ((((4 + 4) + 1) + 1) + 4);
    NetSync_HASHES = ((NetSync_CHARS + NetSync_CARDS) * 4);
}

