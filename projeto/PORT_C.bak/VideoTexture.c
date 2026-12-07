/* j2c v4: VideoTexture */
#include "j2c_all.h"

const char * VideoTexture_TAG;
bool VideoTexture_ALPHA_ENABLED;
int64_t VideoTexture_ALPHA_TOLERANCE_US;
int64_t VideoTexture_ALPHA_OFFSET_US;
int64_t VideoTexture_ALPHA_WAIT_MS;
bool VideoTexture_PREMULTIPLY;
const char * VideoTexture_VERTEX;
const char * VideoTexture_FRAGMENT;
float * VideoTexture_QUAD;
bool VideoTexture_FORCE_NORMAL_BLEND;
J2CList * VideoTexture_ALPHA_TEXTURES;
J2CList * VideoTexture_ALL;
bool VideoTexture_appPaused;
int32_t VideoTexture_qCount;
int32_t VideoTexture_qTintMin;
int32_t VideoTexture_qTintMax;
int32_t VideoTexture_qModes;
int32_t VideoTexture_IDLE_FRAMES_BEFORE_PAUSE;
int64_t VideoTexture_SEEK_TIMEOUT_MS;
void VideoTexture___init(VideoTexture *self) {
    if (!self) return;
    (self->quad = ByteBuffer_asFloatBuffer(ByteBuffer_order(ByteBuffer_allocateDirect((J2C_ALEN(VideoTexture_QUAD) * 4)), J2C_TODO("metodo de objeto sem tipo", "nativeOrder"))));
    FloatBuffer_positionSet(FloatBuffer_putArray(self->quad, VideoTexture_QUAD), 0);
}

VideoTexture *VideoTexture_new(void) {
    VideoTexture *self = (VideoTexture *)J2C_OBJECT_CALLOC(1, sizeof(VideoTexture));
    if (!self) return NULL;
    self->__cls = VideoTexture_CLSID;
    self->targetTexId = 0;
    self->avgLuma = (-1.0f);
    self->avgAlpha = (-1.0f);
    self->probeN = 0;
    self->probeEvents = 0;
    self->stLmin = 999;
    self->stLmax = (-1);
    self->stAmin = 999;
    self->stAmax = (-1);
    self->stGlErr = 0;
    self->alphaValid = false;
    self->stMatrix = J2C_NEWARR(float, 16);
    self->pending = J2C_TODO("new de classe externa", "AtomicInteger");
    self->failed = false;
    self->released = false;
    self->active = false;
    self->seeking = false;
    self->seekStartMs = 0;
    self->idleFrames = 0;
    self->colorOrd = (-1);
    self->ordDiffs = J2C_NEWARR(int32_t, 15);
    self->ordDn = 0;
    self->ordLogLeft = 0;
    self->stDmin = 99;
    self->stDmax = (-99);
    self->stT = 0;
    self->lastPosLog = (-1);
    self->stPos = 0;
    self->lastMean = (-1);
    VideoTexture___init(self);
    return self;
}

/* completo: 0 TODO */
bool VideoTexture_isAlphaTexture(int32_t texId) {
    if (((!VideoTexture_FORCE_NORMAL_BLEND) || (J2CList_size(VideoTexture_ALPHA_TEXTURES) == 0))) {
        return false;
    }
    return J2CList_containsK(VideoTexture_ALPHA_TEXTURES, ((const void *)&(int32_t){(int32_t)(texId)}), J2C_K_INT);
}

VideoTexture * * VideoTexture_snapshotAll(void) {
    return (VideoTexture * *)J2CList_toArray(VideoTexture_ALL);
}

/* completo: 0 TODO */
void VideoTexture_pauseAll(void) {
    (VideoTexture_appPaused = true);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(VideoTexture_snapshotAll()); j2c_iNone++) {
        VideoTexture * v = VideoTexture_snapshotAll()[j2c_iNone];
        VideoTexture_pause(v);
    }
}

/* completo: 0 TODO */
void VideoTexture_resumeAll(void) {
    (VideoTexture_appPaused = false);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(VideoTexture_snapshotAll()); j2c_iNone++) {
        VideoTexture * v = VideoTexture_snapshotAll()[j2c_iNone];
        VideoTexture_resume(v);
    }
}

/* completo: 0 TODO */
void VideoTexture_releaseAll(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(VideoTexture_snapshotAll()); j2c_iNone++) {
        VideoTexture * v = VideoTexture_snapshotAll()[j2c_iNone];
        VideoTexture_release(v, false);
    }
    J2CList_clear(VideoTexture_ALL);
}

/* completo: 0 TODO */
void VideoTexture_noteQuad(int32_t drawMode, int32_t tintAlpha) {
    (VideoTexture_qCount++);
    if ((tintAlpha < VideoTexture_qTintMin)) {
        (VideoTexture_qTintMin = tintAlpha);
    }
    if ((tintAlpha > VideoTexture_qTintMax)) {
        (VideoTexture_qTintMax = tintAlpha);
    }
    if (((drawMode >= 0) && (drawMode < 31))) {
        (VideoTexture_qModes |= (1 << drawMode));
    }
}

/* parcial: 12 TODO */
void VideoTexture_probeFbo(VideoTexture *self) {
    if ((!VideoLog_DEBUG)) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((self->probeBuf == NULL)) {
                (self->probeBuf = J2C_TODO("metodo de objeto sem tipo", "allocateDirect"));
            }
            ByteBuffer_clear(self->probeBuf);
            J2C_TODO("metodo de objeto sem tipo", "glReadPixels");
            int32_t err = J2C_TODO("metodo de objeto sem tipo", "glGetError");
            if ((err != 0)) {
                {
                (self->stGlErr++);
                if ((self->stGlErr < 5)) {
                    VideoLog_log(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " glError=0x"), Str_hexI(err)));
                }
                }
            }
            int64_t volatile l = 0;
            int64_t volatile a = 0;
            int32_t volatile n = 0;
            for (int32_t x = 0; (x < self->width); (x += 4)) {
                {
                int32_t o = (x * 4);
                int32_t r = (ByteBuffer_getAt(self->probeBuf, o) & 255);
                int32_t g = (ByteBuffer_getAt(self->probeBuf, (o + 1)) & 255);
                int32_t b = (ByteBuffer_getAt(self->probeBuf, (o + 2)) & 255);
                (l += ((((r * 3) + (g * 6)) + b) / 10));
                (a += (ByteBuffer_getAt(self->probeBuf, (o + 3)) & 255));
                (n++);
                }
            }
            int32_t luma = ((int32_t)((l / n)));
            int32_t al = ((int32_t)((a / n)));
            if ((luma < self->stLmin)) {
                (self->stLmin = luma);
            }
            if ((luma > self->stLmax)) {
                (self->stLmax = luma);
            }
            if ((al < self->stAmin)) {
                (self->stAmin = al);
            }
            if ((al > self->stAmax)) {
                (self->stAmax = al);
            }
            (self->probeN++);
            if ((self->avgLuma < 0)) {
                {
                (self->avgLuma = luma);
                (self->avgAlpha = al);
                }
            }
            if ((((self->probeN > 20) && (self->probeEvents < 60)) && ((fabsf((luma - self->avgLuma)) > 25) || (fabsf((al - self->avgAlpha)) > 25)))) {
                {
                (self->probeEvents++);
                VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " TEXTURA MUDOU BRUSCO: luma "), Str_valueOfI((int32_t)(luma))), " (media "), Str_valueOfI((int32_t)(((int32_t)(self->avgLuma))))), ") alpha "), Str_valueOfI((int32_t)(al))), " (media "), Str_valueOfI((int32_t)(((int32_t)(self->avgAlpha))))), ") ord="), Str_valueOfL((int64_t)(self->colorOrd))));
                }
            }
            (self->avgLuma = ((self->avgLuma * 0.9f) + (luma * 0.1f)));
            (self->avgAlpha = ((self->avgAlpha * 0.9f) + (al * 0.1f)));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
            }
        }
    }
}

/* completo: 0 TODO */
void VideoTexture_stats(VideoTexture *self) {
    if ((!VideoLog_DEBUG)) {
        return;
    }
    int64_t now = J2C_millis();
    if (((now - self->stT) < 1000)) {
        return;
    }
    (self->stT = now);
    VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " draw="), Str_valueOfI((int32_t)(self->stDraws))), " drain="), Str_valueOfI((int32_t)(self->stDrain))), " semFrame="), Str_valueOfI((int32_t)(self->stNoFrame))), " aguardaSeek="), Str_valueOfI((int32_t)(self->stSeekWait))), " transparentePorAlpha="), Str_valueOfI((int32_t)(self->stWait))), " uploadsAlpha="), Str_valueOfI((int32_t)(self->stUp))), " alphaVazio="), Str_valueOfI((int32_t)(self->stBlank))), " alphaMedio="), Str_valueOfI((int32_t)(self->lastMean))), " pos="), Str_valueOfL((int64_t)((self->stPos / 1000)))), "ms pedido(s/n)="), Str_valueOfI((int32_t)(self->stWantY))), "/"), Str_valueOfI((int32_t)(self->stWantN))), " alphaValido="), Str_valueOfB((bool)(self->alphaValid))), " ord="), Str_valueOfL((int64_t)(self->colorOrd))), " dif(pos-ord)="), Str_valueOfI((int32_t)(self->stDmin))), ".."), Str_valueOfI((int32_t)(self->stDmax))), " | TEXTURA luma="), Str_valueOfI((int32_t)(self->stLmin))), ".."), Str_valueOfI((int32_t)(self->stLmax))), " alpha="), Str_valueOfI((int32_t)(self->stAmin))), ".."), Str_valueOfI((int32_t)(self->stAmax))), " glErr="), Str_valueOfI((int32_t)(self->stGlErr))), " | JOGO desenhou="), Str_valueOfI((int32_t)(VideoTexture_qCount))), "x tintAlpha="), Str_valueOfI((int32_t)(VideoTexture_qTintMin))), ".."), Str_valueOfI((int32_t)(VideoTexture_qTintMax))), " modos=0x"), Str_hexI(VideoTexture_qModes)));
    (self->stDraws = (self->stDrain = (self->stNoFrame = (self->stSeekWait = (self->stWait = (self->stUp = (self->stBlank = (self->stWantY = (self->stWantN = 0)))))))));
    (self->stDmin = 99);
    (self->stDmax = (-99));
    (self->stLmin = 999);
    (self->stLmax = (-1));
    (self->stAmin = 999);
    (self->stAmax = (-1));
    (VideoTexture_qCount = 0);
    (VideoTexture_qTintMin = 999);
    (VideoTexture_qTintMax = (-1));
    (VideoTexture_qModes = 0);
}

/* completo: 0 TODO */
VideoTexture * VideoTexture_open(File * cacheDir, int8_t * data, int32_t off, int32_t len, const char * ext, int32_t targetTex, bool smooth) {
    VideoTexture * v = VideoTexture_new();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (VideoTexture_init(v, cacheDir, data, off, len, ext, targetTex, smooth)) {
                {
                J2CList_addUniqueK(VideoTexture_ALL, (void *)(v), J2C_K_PTR);
                VideoTexture * j2c_return_2 = v;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_e(VideoTexture_TAG, J2C_concat("open falhou: ", J2C_ex_toString(t)));
            }
        }
    }
    VideoTexture_release(v, true);
    return NULL;
}

/* completo: 0 TODO */
int32_t VideoTexture_getWidth(VideoTexture *self) {
    return self->width;
}

/* completo: 0 TODO */
int32_t VideoTexture_getHeight(VideoTexture *self) {
    return self->height;
}

/* parcial: 222 TODO */
bool VideoTexture_init(VideoTexture *self, File * cacheDir, int8_t * data, int32_t off, int32_t len, const char * ext, int32_t targetTex, bool smooth) {
    int32_t * s = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevFbo = s[0];
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevTex = s[0];
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->program = VideoTexture_buildProgram());
            if ((self->program == 0)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
                J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                return j2c_return_2;
            }
            (self->aPos = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
            (self->aTex = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
            (self->uMatrix = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
            (self->uSampler = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
            (self->uAlphaSampler = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
            (self->uUseAlpha = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
            J2C_TODO("metodo de objeto sem tipo", "glGenTextures");
            (self->oesTex = s[0]);
            J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            (self->surfaceTexture = J2C_TODO("new de classe externa", "SurfaceTexture"));
            J2C_TODO("metodo de objeto externo", "SurfaceTexture.setOnFrameAvailableListener");
            (self->surface = J2C_TODO("new de classe externa", "Surface"));
            (self->player = MediaPlayer_new());
            MediaPlayer_setOnErrorListener(self->player, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(VideoTexture_anon2_new(self)));
            MediaPlayer_setSurface(self->player, self->surface);
            MediaPlayer_setOnSeekCompleteListener(self->player, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onSeekComplete_1, (void *)(VideoTexture_anon3_new(self)));
            if ((cacheDir == NULL)) {
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
                J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                return j2c_return_3;
            }
            File * tmp = File_new2(cacheDir, J2C_concat(J2C_concat("vtex_", Str_valueOfI((int32_t)(J2C_nanos()))), ext));
            FileOutputStream * fos = FileOutputStream_new(tmp);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            OutputStream_write(((OutputStream *)(fos)), data, off, len);
            FileOutputStream_close(fos);
            {
                J2CExFrame j2c_tf4;
                volatile int j2c_tr4 = 0;
                static const int32_t j2c_tc4[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                if (setjmp(j2c_tf4.jb) == 0) {
                    FileInputStream * fis = FileInputStream_new(tmp);
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    MediaPlayer_setDataSource(self->player, J2C_TODO("API externa sem esse metodo", "FileInputStream.getFD"));
                    FileInputStream_close(fis);
                    MediaPlayer_prepare(self->player);
                    J2C_ex_pop(&j2c_tf4);
                } else {
                    void *j2c_te4 = j2c_tf4.exc;
                    {
                        File_delete(tmp);
                        j2c_tr4 = 1;
                        J2C_throw(j2c_te4);
                    }
                }
                if (!j2c_tr4) {
                    File_delete(tmp);
                }
            }
            (self->width = MediaPlayer_getVideoWidth(self->player));
            (self->height = MediaPlayer_getVideoHeight(self->player));
            if (((self->width <= 0) || (self->height <= 0))) {
                bool j2c_return_5 = false;
                J2C_ex_pop(&j2c_tf1);
                J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
                J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                return j2c_return_5;
            }
            VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("open ", Str_valueOfI((int32_t)(self->width))), "x"), Str_valueOfI((int32_t)(self->height))), " dur="), Str_valueOfI((int32_t)(MediaPlayer_getDuration(self->player)))), "ms"));
            if (((VideoTexture_ALPHA_ENABLED && (30 >= 21)) && (FormatDetector_detect__1(data, off, len) == FormatDetector_WEBM))) {
                {
                {
                    J2CExFrame j2c_tf6;
                    static const int32_t j2c_tc6[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf6, j2c_tc6, 1);
                    if (setjmp(j2c_tf6.jb) == 0) {
                        (self->alpha = AlphaDecoder_open(data, off, len));
                        J2C_ex_pop(&j2c_tf6);
                    } else {
                        void *j2c_te6 = j2c_tf6.exc;
                        if (J2C_ex_is(j2c_te6, J2C_EX_Throwable)) {
                            void * t = j2c_te6;
                            (void)t;
                            Log_e(VideoTexture_TAG, J2C_concat("alpha indisponivel: ", J2C_ex_toString(t)));
                            (self->alpha = NULL);
                        }
                    }
                }
                if ((self->alpha != NULL)) {
                    {
                    J2C_TODO("metodo de objeto sem tipo", "glGenTextures");
                    (self->alphaTex = s[0]);
                    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                    int32_t af = (smooth ? J2C_TODO("campo de objeto sem tipo", "GL_LINEAR") : J2C_TODO("campo de objeto sem tipo", "GL_NEAREST"));
                    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
                    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
                    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
                    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
                    }
                }
                }
            }
            (self->targetTexId = targetTex);
            if ((self->alpha != NULL)) {
                J2CList_addUniqueK(VideoTexture_ALPHA_TEXTURES, J2C_box(targetTex), J2C_K_INT);
            }
            VideoLog_log(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(targetTex))), " alpha="), Str_valueOfB((bool)((self->alpha != NULL)))));
            int32_t filter = (smooth ? J2C_TODO("campo de objeto sem tipo", "GL_LINEAR") : J2C_TODO("campo de objeto sem tipo", "GL_NEAREST"));
            J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
            J2C_TODO("metodo de objeto sem tipo", "glTexImage2D");
            J2C_TODO("metodo de objeto sem tipo", "glGenFramebuffers");
            (self->fbo = s[0]);
            J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
            J2C_TODO("metodo de objeto sem tipo", "glFramebufferTexture2D");
            if ((J2C_TODO("metodo de objeto sem tipo", "glCheckFramebufferStatus") != J2C_TODO("campo de objeto sem tipo", "GL_FRAMEBUFFER_COMPLETE"))) {
                {
                Log_e(VideoTexture_TAG, "FBO incompleto");
                bool j2c_return_7 = false;
                J2C_ex_pop(&j2c_tf1);
                J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
                J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                return j2c_return_7;
                }
            }
            MediaPlayer_setLooping(self->player, true);
            MediaPlayer_setVolume(self->player, 1.0f, 1.0f);
            VideoTexture_clearTarget(self);
            bool j2c_return_8 = true;
            J2C_ex_pop(&j2c_tf1);
            J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
            J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
            return j2c_return_8;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
                J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
            J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
        }
    }
}

/* completo: 0 TODO */
void VideoTexture_setWanted(VideoTexture *self, bool wanted) {
    if ((self->released || self->failed)) {
        return;
    }
    if (wanted) {
        (self->stWantY++);
    } else {
        (self->stWantN++);
    }
    if (wanted) {
        {
        (self->idleFrames = 0);
        if ((!self->active)) {
            VideoTexture_activate(self);
        }
        }
    } else if ((self->active && ((++self->idleFrames) > VideoTexture_IDLE_FRAMES_BEFORE_PAUSE))) {
        {
        VideoTexture_deactivate(self);
        }
    }
}

/* completo: 0 TODO */
void VideoTexture_activate(VideoTexture *self) {
    if ((self->player == NULL)) {
        return;
    }
    (self->active = true);
    (self->idleFrames = 0);
    VideoLog_log(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " ATIVA (restart do inicio)"));
    (self->colorOrd = (-1));
    (self->ordDn = 0);
    (self->ordLogLeft = 10);
    VideoTexture_drainFrames(self);
    (self->alphaValid = false);
    if ((self->alpha != NULL)) {
        AlphaDecoder_restart(self->alpha);
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->seeking = true);
    (self->seekStartMs = J2C_millis());
    MediaPlayer_seekTo(self->player, 0);
}

/* parcial: 2 TODO */
int32_t VideoTexture_drainFrames(VideoTexture *self) {
    int32_t n = J2C_TODO("API externa sem esse metodo", "AtomicInteger.getAndSet");
    for (int32_t k = 0; (k < n); (k++)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo de objeto externo", "SurfaceTexture.updateTexImage");
        }
    }
    return n;
}

/* completo: 0 TODO */
void VideoTexture_deactivate(VideoTexture *self) {
    VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " PAUSA (sem pedido por "), Str_valueOfI((int32_t)(VideoTexture_IDLE_FRAMES_BEFORE_PAUSE))), " quadros)"));
    (self->active = false);
    (self->seeking = false);
    (self->idleFrames = 0);
    (self->alphaValid = false);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((self->player != NULL) && MediaPlayer_isPlaying(self->player))) {
        MediaPlayer_pause(self->player);
    }
    VideoTexture_clearTarget(self);
}

/* parcial: 36 TODO */
void VideoTexture_clearTarget(VideoTexture *self) {
    if ((self->fbo == 0)) {
        return;
    }
    float * cc = J2C_NEWARR(float, 4);
    int32_t * i = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevFbo = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glGetFloatv");
    bool scissor = J2C_TODO("metodo de objeto sem tipo", "glIsEnabled");
    J2C_TODO("metodo de objeto sem tipo", "glDisable");
    J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
    J2C_TODO("metodo de objeto sem tipo", "glClearColor");
    J2C_TODO("metodo de objeto sem tipo", "glClear");
    J2C_TODO("metodo de objeto sem tipo", "glClearColor");
    if (scissor) {
        J2C_TODO("metodo de objeto sem tipo", "glEnable");
    }
    J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
}

/* parcial: 1 TODO */
bool VideoTexture_update(VideoTexture *self) {
    if ((self->released || self->failed)) {
        return false;
    }
    if (VideoTexture_appPaused) {
        return true;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((!self->active)) {
                {
                VideoTexture_drainFrames(self);
                bool j2c_return_2 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            if ((self->seeking && (((intptr_t)(J2C_millis()) - (intptr_t)(self->seekStartMs)) > VideoTexture_SEEK_TIMEOUT_MS))) {
                {
                (self->seeking = false);
                VideoLog_log(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " seek sem aviso, play por timeout"));
                {
                    J2CExFrame j2c_tf3;
                    static const int32_t j2c_tc3[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                    if (setjmp(j2c_tf3.jb) == 0) {
                        MediaPlayer_start(self->player);
                        J2C_ex_pop(&j2c_tf3);
                    } else {
                        void *j2c_te3 = j2c_tf3.exc;
                        if (J2C_ex_is(j2c_te3, J2C_EX_Throwable)) {
                            void * ignored = j2c_te3;
                            (void)ignored;
                        }
                    }
                }
                }
            }
            if (self->seeking) {
                {
                (self->stSeekWait++);
                VideoTexture_stats(self);
                bool j2c_return_4 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
                }
            }
            int32_t got = VideoTexture_drainFrames(self);
            if ((got == 0)) {
                {
                (self->stNoFrame++);
                VideoTexture_stats(self);
                bool j2c_return_5 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_5;
                }
            }
            (self->stDrain += got);
            (self->colorOrd += got);
            J2C_TODO("metodo de objeto externo", "SurfaceTexture.getTransformMatrix");
            VideoTexture_draw(self);
            (self->stDraws++);
            VideoTexture_stats(self);
            bool j2c_return_6 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_6;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_e(VideoTexture_TAG, J2C_concat("update falhou: ", J2C_ex_toString(t)));
                (self->failed = true);
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void VideoTexture_pause(VideoTexture *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((self->player != NULL) && MediaPlayer_isPlaying(self->player))) {
        MediaPlayer_pause(self->player);
    }
}

/* completo: 0 TODO */
void VideoTexture_resume(VideoTexture *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((((self->active && (!self->seeking)) && (self->player != NULL)) && (!MediaPlayer_isPlaying(self->player)))) {
                MediaPlayer_start(self->player);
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

/* parcial: 186 TODO */
void VideoTexture_draw(VideoTexture *self) {
    int32_t * i = J2C_NEWARR(int32_t, 1);
    int32_t * vp = J2C_NEWARR(int32_t, 4);
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevFbo = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevProg = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevArr = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevActive = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevTex2d = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevTex1 = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    bool blend = J2C_TODO("metodo de objeto sem tipo", "glIsEnabled");
    bool depth = J2C_TODO("metodo de objeto sem tipo", "glIsEnabled");
    bool scissor = J2C_TODO("metodo de objeto sem tipo", "glIsEnabled");
    bool cull = J2C_TODO("metodo de objeto sem tipo", "glIsEnabled");
    J2C_TODO("metodo de objeto sem tipo", "glGetVertexAttribiv");
    bool posWas = (i[0] != 0);
    J2C_TODO("metodo de objeto sem tipo", "glGetVertexAttribiv");
    bool texWas = (i[0] != 0);
    J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
    J2C_TODO("metodo de objeto sem tipo", "glViewport");
    J2C_TODO("metodo de objeto sem tipo", "glDisable");
    J2C_TODO("metodo de objeto sem tipo", "glDisable");
    J2C_TODO("metodo de objeto sem tipo", "glDisable");
    J2C_TODO("metodo de objeto sem tipo", "glDisable");
    J2C_TODO("metodo de objeto sem tipo", "glUseProgram");
    bool useAlpha = VideoTexture_updateAlpha(self);
    bool waitAlpha = (((self->alpha != NULL) && (!AlphaDecoder_isFailed(self->alpha))) && (!useAlpha));
    if (waitAlpha) {
        {
        (self->stWait++);
        float * cc = J2C_NEWARR(float, 4);
        J2C_TODO("metodo de objeto sem tipo", "glGetFloatv");
        J2C_TODO("metodo de objeto sem tipo", "glClearColor");
        J2C_TODO("metodo de objeto sem tipo", "glClear");
        J2C_TODO("metodo de objeto sem tipo", "glClearColor");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1i");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1i");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    J2C_TODO("metodo de objeto sem tipo", "glUniformMatrix4fv");
    J2C_TODO("metodo de objeto sem tipo", "glBindBuffer");
    FloatBuffer_positionSet(self->quad, 0);
    J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
    J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
    FloatBuffer_positionSet(self->quad, 2);
    J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
    J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
    if ((!waitAlpha)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "glDrawArrays");
        VideoTexture_probeFbo(self);
        }
    }
    if ((!posWas)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    if ((!texWas)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    if (blend) {
        J2C_TODO("metodo de objeto sem tipo", "glEnable");
    }
    if (depth) {
        J2C_TODO("metodo de objeto sem tipo", "glEnable");
    }
    if (scissor) {
        J2C_TODO("metodo de objeto sem tipo", "glEnable");
    }
    if (cull) {
        J2C_TODO("metodo de objeto sem tipo", "glEnable");
    }
    J2C_TODO("metodo de objeto sem tipo", "glBindBuffer");
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glUseProgram");
    J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
    J2C_TODO("metodo de objeto sem tipo", "glViewport");
}

/* parcial: 4 TODO */
int64_t VideoTexture_alphaTarget(VideoTexture *self, AlphaDecoder * a, int64_t posUs) {
    int64_t target = J2C_maxL(0LL, self->colorOrd);
    int32_t cnt = AlphaDecoder_frameCount(a);
    if ((cnt > 1)) {
        {
        int32_t posIdx = AlphaDecoder_indexAt(a, posUs);
        int32_t diff = (posIdx - ((int32_t)((target % cnt))));
        if ((diff > (cnt / 2))) {
            (diff -= cnt);
        } else if ((diff < ((-cnt) / 2))) {
            (diff += cnt);
        }
        if ((diff < self->stDmin)) {
            (self->stDmin = diff);
        }
        if ((diff > self->stDmax)) {
            (self->stDmax = diff);
        }
        if ((self->ordLogLeft > 0)) {
            {
            (self->ordLogLeft--);
            VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " sync: ord="), Str_valueOfL((int64_t)(self->colorOrd))), " idxPos="), Str_valueOfI((int32_t)(posIdx))), " dif="), Str_valueOfI((int32_t)(diff))));
            }
        }
        (self->ordDiffs[(self->ordDn++)] = diff);
        if ((self->ordDn == J2C_ALEN(self->ordDiffs))) {
            {
            (self->ordDn = 0);
            int32_t * c = J2C_arrcopyOf(self->ordDiffs, (int32_t)J2C_ALEN(self->ordDiffs), sizeof(*(self->ordDiffs)));
            J2C_TODO("metodo de objeto sem tipo", "sort");
            int32_t med = c[(J2C_ALEN(c) / 2)];
            if ((J2C_absI(med) >= 2)) {
                {
                (self->colorOrd = J2C_maxL(0LL, (self->colorOrd + med)));
                (target = J2C_maxL(0LL, self->colorOrd));
                VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " ressincroniza alpha: "), ((med > 0) ? "+" : "")), Str_valueOfI((int32_t)(med))), " frames"));
                }
            }
            }
        }
        }
    }
    return target;
}

/* completo: 0 TODO */
bool VideoTexture_updateAlpha(VideoTexture *self) {
    AlphaDecoder * a = self->alpha;
    if (((a == NULL) || AlphaDecoder_isFailed(a))) {
        return false;
    }
    MediaPlayer * p = self->player;
    if ((p == NULL)) {
        return self->alphaValid;
    }
    int64_t posUs;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (posUs = ((MediaPlayer_getCurrentPosition(p) * 1000LL) + VideoTexture_ALPHA_OFFSET_US));
    if (((self->lastPosLog >= 0) && ((posUs + 300000LL) < self->lastPosLog))) {
        {
        VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " loop: pos "), Str_valueOfL((int64_t)((self->lastPosLog / 1000)))), "->"), Str_valueOfL((int64_t)((posUs / 1000)))), "ms"));
        }
    }
    (self->lastPosLog = posUs);
    (self->stPos = posUs);
    int64_t target = VideoTexture_alphaTarget(self, a, posUs);
    Frame * f = AlphaDecoder_pickAbs(a, target);
    if ((f != NULL)) {
        {
        (self->stUp++);
        (self->lastMean = AlphaDecoder_meanAlpha(f));
        if ((self->lastMean < 3)) {
            (self->stBlank++);
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        VideoTexture_uploadAlpha(self, f);
        (self->alphaValid = true);
        AlphaDecoder_recycle(a, f);
        }
    }
    return self->alphaValid;
}

/* parcial: 38 TODO */
void VideoTexture_uploadAlpha(VideoTexture *self, Frame * f) {
    int32_t * i = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    int32_t prevAlign = i[0];
    J2C_TODO("metodo de objeto sem tipo", "glPixelStorei");
    ByteBuffer_positionSet(f->buf, 0);
    if (((f->w != self->alphaW) || (f->h != self->alphaH))) {
        {
        J2C_TODO("metodo de objeto sem tipo", "glTexImage2D");
        (self->alphaW = f->w);
        (self->alphaH = f->h);
        }
    } else {
        {
        J2C_TODO("metodo de objeto sem tipo", "glTexSubImage2D");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "glPixelStorei");
}

/* parcial: 8 TODO */
void VideoTexture_release(VideoTexture *self, bool glValid) {
    if (self->released) {
        return;
    }
    (self->released = true);
    J2CList_removeObjK(VideoTexture_ALL, ((const void *)(self)), J2C_K_PTR);
    VideoLog_log(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->targetTexId))), " release glValid="), Str_valueOfB((bool)(glValid))));
    VideoLog_flush();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((self->player != NULL)) {
                {
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        MediaPlayer_stop(self->player);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_Throwable)) {
                            void * ignored = j2c_te2;
                            (void)ignored;
                        }
                    }
                }
                MediaPlayer_release(self->player);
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
    (self->player = NULL);
    if ((self->targetTexId != 0)) {
        {
        J2CList_removeAt(VideoTexture_ALPHA_TEXTURES, self->targetTexId);
        (self->targetTexId = 0);
        }
    }
    {
        J2CExFrame j2c_tf3;
        static const int32_t j2c_tc3[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
        if (setjmp(j2c_tf3.jb) == 0) {
            if ((self->alpha != NULL)) {
                AlphaDecoder_release(self->alpha);
            }
            J2C_ex_pop(&j2c_tf3);
        } else {
            void *j2c_te3 = j2c_tf3.exc;
            if (J2C_ex_is(j2c_te3, J2C_EX_Throwable)) {
                void * ignored = j2c_te3;
                (void)ignored;
            }
        }
    }
    (self->alpha = NULL);
    (self->alphaValid = false);
    {
        J2CExFrame j2c_tf4;
        static const int32_t j2c_tc4[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
        if (setjmp(j2c_tf4.jb) == 0) {
            if ((self->surface != NULL)) {
                j2c_virt_release_0((void *)(self->surface));
            }
            J2C_ex_pop(&j2c_tf4);
        } else {
            void *j2c_te4 = j2c_tf4.exc;
            if (J2C_ex_is(j2c_te4, J2C_EX_Throwable)) {
                void * ignored = j2c_te4;
                (void)ignored;
            }
        }
    }
    (self->surface = NULL);
    {
        J2CExFrame j2c_tf5;
        static const int32_t j2c_tc5[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
        if (setjmp(j2c_tf5.jb) == 0) {
            if ((self->surfaceTexture != NULL)) {
                j2c_virt_release_0((void *)(self->surfaceTexture));
            }
            J2C_ex_pop(&j2c_tf5);
        } else {
            void *j2c_te5 = j2c_tf5.exc;
            if (J2C_ex_is(j2c_te5, J2C_EX_Throwable)) {
                void * ignored = j2c_te5;
                (void)ignored;
            }
        }
    }
    (self->surfaceTexture = NULL);
    if (glValid) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        int32_t * a = J2C_NEWARR(int32_t, 1);
        if ((self->oesTex != 0)) {
            {
            (a[0] = self->oesTex);
            J2C_TODO("metodo de objeto sem tipo", "glDeleteTextures");
            }
        }
        if ((self->alphaTex != 0)) {
            {
            (a[0] = self->alphaTex);
            J2C_TODO("metodo de objeto sem tipo", "glDeleteTextures");
            }
        }
        if ((self->fbo != 0)) {
            {
            (a[0] = self->fbo);
            J2C_TODO("metodo de objeto sem tipo", "glDeleteFramebuffers");
            }
        }
        if ((self->program != 0)) {
            J2C_TODO("metodo de objeto sem tipo", "glDeleteProgram");
        }
        }
    }
    (self->oesTex = 0);
    (self->fbo = 0);
    (self->program = 0);
    (self->alphaTex = 0);
    (self->alphaW = 0);
    (self->alphaH = 0);
}

/* parcial: 24 TODO */
int32_t VideoTexture_buildProgram(void) {
    int32_t vs = VideoTexture_compile(J2C_TODO("campo de objeto sem tipo", "GL_VERTEX_SHADER"), VideoTexture_VERTEX);
    int32_t fs = VideoTexture_compile(J2C_TODO("campo de objeto sem tipo", "GL_FRAGMENT_SHADER"), VideoTexture_FRAGMENT);
    if (((vs == 0) || (fs == 0))) {
        return 0;
    }
    int32_t p = J2C_TODO("metodo de objeto sem tipo", "glCreateProgram");
    J2C_TODO("metodo de objeto sem tipo", "glAttachShader");
    J2C_TODO("metodo de objeto sem tipo", "glAttachShader");
    J2C_TODO("metodo de objeto sem tipo", "glLinkProgram");
    int32_t * ok = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetProgramiv");
    J2C_TODO("metodo de objeto sem tipo", "glDeleteShader");
    J2C_TODO("metodo de objeto sem tipo", "glDeleteShader");
    if ((ok[0] == 0)) {
        {
        Log_e(VideoTexture_TAG, J2C_concat("link: ", Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "glGetProgramInfoLog")))));
        J2C_TODO("metodo de objeto sem tipo", "glDeleteProgram");
        return 0;
        }
    }
    return p;
}

/* parcial: 14 TODO */
int32_t VideoTexture_compile(int32_t type, const char * src) {
    int32_t sh = J2C_TODO("metodo de objeto sem tipo", "glCreateShader");
    J2C_TODO("metodo de objeto sem tipo", "glShaderSource");
    J2C_TODO("metodo de objeto sem tipo", "glCompileShader");
    int32_t * ok = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetShaderiv");
    if ((ok[0] == 0)) {
        {
        Log_e(VideoTexture_TAG, J2C_concat("shader: ", Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "glGetShaderInfoLog")))));
        J2C_TODO("metodo de objeto sem tipo", "glDeleteShader");
        return 0;
        }
    }
    return sh;
}

void VideoTexture__clinit(void) {
    VideoTexture_TAG = "VideoTexture";
    VideoTexture_ALPHA_ENABLED = true;
    VideoTexture_ALPHA_TOLERANCE_US = 8000LL;
    VideoTexture_ALPHA_OFFSET_US = 0LL;
    VideoTexture_ALPHA_WAIT_MS = 600LL;
    VideoTexture_PREMULTIPLY = false;
    VideoTexture_VERTEX = J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("uniform mat4 uSTMatrix;\n", "attribute vec4 aPosition;\n"), "attribute vec4 aTexCoord;\n"), "varying vec2 vTexCoord;\n"), "varying vec2 vAlphaCoord;\n"), "void main() {\n"), "  gl_Position = aPosition;\n"), "  vTexCoord = (uSTMatrix * aTexCoord).xy;\n"), "  vAlphaCoord = aPosition.xy * 0.5 + 0.5;\n"), "}\n"));
    VideoTexture_FRAGMENT = J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("#extension GL_OES_EGL_image_external : require\n", "precision mediump float;\n"), "varying vec2 vTexCoord;\n"), "varying vec2 vAlphaCoord;\n"), "uniform samplerExternalOES sTexture;\n"), "uniform sampler2D sAlpha;\n"), "uniform float uUseAlpha;\n"), "void main() {\n"), "  vec4 c = texture2D(sTexture, vTexCoord);\n"), "  float a = mix(c.a, texture2D(sAlpha, vAlphaCoord).r, uUseAlpha);\n"), (VideoTexture_PREMULTIPLY ? "  gl_FragColor = vec4(c.rgb * a, a);\n" : "  gl_FragColor = vec4(c.rgb, a);\n")), "}\n"));
    VideoTexture_QUAD = J2C_ARRLIT(float, 16, (-1.0f), (-1.0f), 0.0f, 1.0f, 1.0f, (-1.0f), 1.0f, 1.0f, (-1.0f), 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    VideoTexture_FORCE_NORMAL_BLEND = true;
    VideoTexture_ALPHA_TEXTURES = J2C_TODO("metodo de objeto sem tipo", "synchronizedSet");
    VideoTexture_ALL = J2C_TODO("metodo de objeto sem tipo", "synchronizedSet");
    VideoTexture_appPaused = false;
    VideoTexture_qCount = 0;
    VideoTexture_qTintMin = 999;
    VideoTexture_qTintMax = (-1);
    VideoTexture_qModes = 0;
    VideoTexture_IDLE_FRAMES_BEFORE_PAUSE = 8;
    VideoTexture_SEEK_TIMEOUT_MS = 600LL;
}

