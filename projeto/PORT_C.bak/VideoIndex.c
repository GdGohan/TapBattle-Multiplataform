/* j2c v4: VideoIndex */
#include "j2c_all.h"

int64_t VideoIndex_stamp;
J2CList * VideoIndex_sepv;
J2CList * VideoIndex_bgpv;
J2CList * VideoIndex_bgpvSepv;
void VideoIndex___init(VideoIndex *self) {
    if (!self) return;
}

VideoIndex *VideoIndex_new(void) {
    VideoIndex *self = (VideoIndex *)J2C_OBJECT_CALLOC(1, sizeof(VideoIndex));
    if (!self) return NULL;
    self->__cls = VideoIndex_CLSID;
    VideoIndex___init(self);
    return self;
}

/* completo: 0 TODO */
void VideoIndex_refresh(Context * ctx) {
    File * f = AndroidData_getFile(ctx, "Config/Video.dac");
    int64_t m = (File_isFile(f) ? File_lastModified(f) : (-1LL));
    if ((m == VideoIndex_stamp)) {
        return;
    }
    (VideoIndex_stamp = m);
    J2CList_clear(VideoIndex_sepv);
    J2CList_clear(VideoIndex_bgpv);
    J2CList_clear(VideoIndex_bgpvSepv);
    if ((m == (-1LL))) {
        return;
    }
    BufferedReader * volatile r = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (r = BufferedReader_newFileReader(FileReader_new(f)));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(r)) != NULL)) {
                {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if (Str_startsWith(line, "SEPV:")) {
                    {
                    J2CList_addUniqueK(VideoIndex_sepv, (void *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "SEPV:")[1], "PLAYER:")[0]), "\\s+", "")), J2C_K_STR);
                    }
                }
                if (Str_startsWith(line, "BGPV:")) {
                    {
                    J2CList_addUniqueK(VideoIndex_bgpv, (void *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BGPV:")[1], "PLAYER:")[0]), "\\s+", "")), J2C_K_STR);
                    if (Str_contains(line, "SEPV:")) {
                        {
                        J2CList_addUniqueK(VideoIndex_bgpvSepv, (void *)(J2C_strkeep(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "BGPV:")[1], "SEPV:")[0]), "\\s+", ""))), "|"), Str_valueOfI((int32_t)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "SEPV:")[1], "PLAYER:")[0]), "\\s+", "")))))), J2C_K_STR);
                        }
                    }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            } else {
                if ((r != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(r);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((r != NULL)) {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                BufferedReader_close(r);
            }
        }
    }
}

/* completo: 0 TODO */
bool VideoIndex_hasSe(Context * c, int32_t se) {
    VideoIndex_refresh(c);
    return J2CList_containsK(VideoIndex_sepv, ((const void *)(Str_valueOfI(se))), J2C_K_STR);
}

/* completo: 0 TODO */
bool VideoIndex_hasBg(Context * c, const char * bg) {
    VideoIndex_refresh(c);
    return ((bg != NULL) && J2CList_containsK(VideoIndex_bgpv, ((const void *)(bg)), J2C_K_STR));
}

/* completo: 0 TODO */
bool VideoIndex_hasBgSe(Context * c, const char * bg, int32_t se) {
    VideoIndex_refresh(c);
    return ((bg != NULL) && J2CList_containsK(VideoIndex_bgpvSepv, ((const void *)(J2C_concat(J2C_concat(bg, "|"), Str_valueOfI((int32_t)(se))))), J2C_K_STR));
}

void VideoIndex__clinit(void) {
    VideoIndex_stamp = INT64_MIN;
    VideoIndex_sepv = J2CList_new();
    VideoIndex_bgpv = J2CList_new();
    VideoIndex_bgpvSepv = J2CList_new();
}

