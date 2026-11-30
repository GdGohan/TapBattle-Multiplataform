/* j2c v4: VideoLog */
#include "j2c_all.h"

bool VideoLog_DEBUG;
J2CSB * VideoLog_sb;
int64_t VideoLog_T0;
int64_t VideoLog_lastFlush;
bool VideoLog_first;
int32_t VideoLog_bytes;
void VideoLog___init(VideoLog *self) {
    if (!self) return;
}

VideoLog *VideoLog_new(void) {
    VideoLog *self = (VideoLog *)J2C_OBJECT_CALLOC(1, sizeof(VideoLog));
    if (!self) return NULL;
    self->__cls = VideoLog_CLSID;
    VideoLog___init(self);
    return self;
}

/* parcial: 4 TODO */
void VideoLog_log(const char * m) {
    if (((!VideoLog_DEBUG) || (VideoLog_bytes > 400000))) {
        return;
    }
    const char * line = J2C_concat(J2C_concat(J2C_concat(Str_valueOfL((int64_t)(((intptr_t)(J2C_millis()) - (intptr_t)(VideoLog_T0)))), " "), m), "\n");
    J2CSB_append(VideoLog_sb, line);
    (VideoLog_bytes += Str_len(line));
    J2C_TODO("metodo de objeto sem tipo", "i");
    if (((((intptr_t)(J2C_millis()) - (intptr_t)(VideoLog_lastFlush)) > 1000) || (J2CSB_len(VideoLog_sb) > 4096))) {
        VideoLog_flush();
    }
}

/* completo: 0 TODO */
void VideoLog_flush(void) {
    (VideoLog_lastFlush = J2C_millis());
    if ((J2CSB_len(VideoLog_sb) == 0)) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = AndroidData_getFile(Utility_activ, "videolog.txt");
            File * dir = File_getParentFile(f);
            if (((dir != NULL) && (!File_exists(dir)))) {
                File_mkdirs(dir);
            }
            FileOutputStream * o = FileOutputStream_newAppend(f, (!VideoLog_first));
            (VideoLog_first = false);
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    OutputStream_writeArray(((OutputStream *)(o)), Str_getBytes(J2CSB_str(VideoLog_sb)));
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
    J2CSB_setLen(VideoLog_sb, 0);
}

void VideoLog__clinit(void) {
    VideoLog_DEBUG = false;
    VideoLog_sb = J2CSB_new();
    VideoLog_T0 = J2C_millis();
    VideoLog_lastFlush = 0;
    VideoLog_first = true;
    VideoLog_bytes = 0;
}

