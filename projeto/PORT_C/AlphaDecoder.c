/* j2c v4: AlphaDecoder */
#include "j2c_all.h"

const char * AlphaDecoder_TAG;
int32_t AlphaDecoder_POOL;
int32_t AlphaDecoder_LOOP_SHIFT;
int64_t AlphaDecoder_PTS_MASK;
int64_t AlphaDecoder_MAX_CACHE_BYTES;
void AlphaDecoder___init(AlphaDecoder *self, WebmAlpha * idx, int8_t * data) {
    if (!self) return;
    (self->idx = idx);
    (self->data = data);
    (self->wrapBackUs = fmax(20000LL, (idx->durationUs / 2)));
    (self->cacheMode = (((((int64_t)(idx->width)) * idx->height) * idx->count) <= AlphaDecoder_MAX_CACHE_BYTES));
    (self->cacheArr = (self->cacheMode ? J2C_NEWARR(Frame *, (idx->count + 16)) : NULL));
    Log_i(AlphaDecoder_TAG, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("alpha ", Str_valueOfI((int32_t)(idx->width))), "x"), Str_valueOfI((int32_t)(idx->height))), " frames="), Str_valueOfI((int32_t)(idx->count))), " modo="), (self->cacheMode ? "cache" : "streaming")));
    for (int32_t i = 0; (i < AlphaDecoder_POOL); (i++)) {
        J2C_TODO("API externa sem esse metodo", "ArrayDeque.add");
    }
}

AlphaDecoder *AlphaDecoder_new(WebmAlpha * idx, int8_t * data) {
    AlphaDecoder *self = (AlphaDecoder *)J2C_OBJECT_CALLOC(1, sizeof(AlphaDecoder));
    if (!self) return NULL;
    self->__cls = AlphaDecoder_CLSID;
    self->cacheCount = 0;
    self->cacheDone = false;
    self->lastIdx = (-1);
    self->restartGen = 0;
    self->lock = J2C_TODO("new de classe externa", "Object");
    self->ready = ArrayDeque_new();
    self->free = ArrayDeque_new();
    self->curLoop = 0;
    self->lastPosUs = (-1);
    AlphaDecoder___init(self, idx, data);
    return self;
}

/* completo: 0 TODO */
AlphaDecoder * AlphaDecoder_open(int8_t * data, int32_t off, int32_t len) {
    WebmAlpha * idx = WebmAlpha_scan(data, off, len);
    if ((idx == NULL)) {
        return NULL;
    }
    AlphaDecoder * d = AlphaDecoder_new(idx, data);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (AlphaDecoder_start(d)) {
                AlphaDecoder * j2c_return_2 = d;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_e(AlphaDecoder_TAG, J2C_concat("open falhou: ", J2C_ex_toString(t)));
            }
        }
    }
    AlphaDecoder_release(d);
    return NULL;
}

/* completo: 0 TODO */
int32_t AlphaDecoder_getWidth(AlphaDecoder *self) {
    return self->idx->width;
}

/* completo: 0 TODO */
int32_t AlphaDecoder_getHeight(AlphaDecoder *self) {
    return self->idx->height;
}

/* completo: 0 TODO */
bool AlphaDecoder_isFailed(AlphaDecoder *self) {
    return self->failed;
}

/* parcial: 14 TODO */
bool AlphaDecoder_start(AlphaDecoder *self) {
    if (((self->idx->width <= 0) || (self->idx->height <= 0))) {
        return false;
    }
    MediaFormat * fmt = J2C_TODO("metodo de objeto sem tipo", "createVideoFormat");
    J2C_TODO("metodo de objeto externo", "MediaFormat.setInteger");
    const char * name = AlphaDecoder_pickSoftwareDecoder(self->idx->mime);
    (self->codec = ((name != NULL) ? J2C_TODO("metodo de objeto sem tipo", "createByCodecName") : J2C_TODO("metodo de objeto sem tipo", "createDecoderByType")));
    J2C_TODO("metodo de objeto externo", "MediaCodec.configure");
    j2c_virt_start_0((void *)(self->codec));
    (self->thread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(self)));
    J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
    Thread_start(self->thread);
    return true;
}

/* parcial: 7 TODO */
const char * AlphaDecoder_pickSoftwareDecoder(const char * mime) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    MediaCodecInfo * * infos = J2C_TODO("metodo de objeto externo", "MediaCodecList.getCodecInfos");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(infos); j2c_iNone++) {
        MediaCodecInfo * ci = infos[j2c_iNone];
        {
        if (J2C_TODO("metodo de objeto externo", "MediaCodecInfo.isEncoder")) {
            continue;
        }
        const char * n = J2C_TODO("metodo de objeto externo", "MediaCodecInfo.getName");
        if ((!(Str_startsWith(n, "OMX.google.") || Str_startsWith(n, "c2.android.")))) {
            continue;
        }
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2C_TODO("metodo de objeto externo", "MediaCodecInfo.getSupportedTypes")); j2c_iNone++) {
            const char * t = (const char *)J2CList_get(J2C_TODO("metodo de objeto externo", "MediaCodecInfo.getSupportedTypes"), j2c_iNone);
            {
            if (Str_eqIC(t, mime)) {
                return n;
            }
            }
        }
        }
    }
    return NULL;
}

/* parcial: 14 TODO */
void AlphaDecoder_run(AlphaDecoder *self) {
    if (self->cacheMode) {
        {
        AlphaDecoder_runCache(self);
        return;
        }
    }
    BufferInfo * info = J2C_TODO("new de classe externa", "BufferInfo");
    int32_t volatile next = 0;
    int32_t volatile loop = 0;
    Frame * volatile cur = NULL;
    int32_t volatile seenGen = 0;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            while ((!self->stop)) {
                {
                int32_t g = self->restartGen;
                if ((g != seenGen)) {
                    {
                    (seenGen = g);
                    J2C_TODO("metodo de objeto externo", "MediaCodec.flush");
                    (next = 0);
                    (loop = 0);
                    }
                }
                for (int32_t guard = 0; (guard < 4); (guard++)) {
                    {
                    int32_t in = J2C_TODO("metodo de objeto externo", "MediaCodec.dequeueInputBuffer");
                    if ((in < 0)) {
                        break;
                    }
                    ByteBuffer * ib = J2C_TODO("metodo de objeto externo", "MediaCodec.getInputBuffer");
                    int32_t n = self->idx->length[next];
                    int64_t ptsTag = ((((int64_t)(loop)) << AlphaDecoder_LOOP_SHIFT) | (self->idx->ptsUs[next] & AlphaDecoder_PTS_MASK));
                    if (((ib != NULL) && (n <= ByteBuffer_capacity(ib)))) {
                        {
                        ByteBuffer_clear(ib);
                        ByteBuffer_putBuf(ib, self->data, self->idx->offset[next], n);
                        J2C_TODO("metodo de objeto externo", "MediaCodec.queueInputBuffer");
                        }
                    } else {
                        {
                        J2C_TODO("metodo de objeto externo", "MediaCodec.queueInputBuffer");
                        }
                    }
                    if (((++next) >= self->idx->count)) {
                        {
                        (next = 0);
                        (loop++);
                        }
                    }
                    }
                }
                if ((cur == NULL)) {
                    {
                    (cur = ArrayDeque_pollFirst(self->free));
                    if ((cur == NULL)) {
                        {
                        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                        J2C_TODO("metodo de objeto externo", "Object.wait");
                        continue;
                        }
                    }
                    }
                }
                int32_t o = J2C_TODO("metodo de objeto externo", "MediaCodec.dequeueOutputBuffer");
                if ((o >= 0)) {
                    {
                    bool volatile ok = false;
                    {
                        J2CExFrame j2c_tf2;
                        volatile int j2c_tr2 = 0;
                        static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            (ok = AlphaDecoder_fill(self, cur, o, J2C_TODO("campo de objeto externo", "BufferInfo.presentationTimeUs")));
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                            {
                                J2C_TODO("metodo de objeto externo", "MediaCodec.releaseOutputBuffer");
                                j2c_tr2 = 1;
                                J2C_throw(j2c_te2);
                            }
                        }
                        if (!j2c_tr2) {
                            J2C_TODO("metodo de objeto externo", "MediaCodec.releaseOutputBuffer");
                        }
                    }
                    if (ok) {
                        {
                        if ((seenGen == self->restartGen)) {
                            ArrayDeque_addLast(self->ready, cur);
                        } else {
                            ArrayDeque_addLast(self->free, cur);
                        }
                        J2C_TODO("metodo de objeto externo", "Object.notifyAll");
                        (cur = NULL);
                        }
                    }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_e(AlphaDecoder_TAG, J2C_concat("thread falhou: ", J2C_ex_toString(t)));
                (self->failed = true);
            } else {
                {
                    J2CExFrame j2c_tf3;
                    static const int32_t j2c_tc3[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                    if (setjmp(j2c_tf3.jb) == 0) {
                        j2c_virt_stop_0((void *)(self->codec));
                        J2C_ex_pop(&j2c_tf3);
                    } else {
                        void *j2c_te3 = j2c_tf3.exc;
                        if (J2C_ex_is(j2c_te3, J2C_EX_Throwable)) {
                            void * ignored = j2c_te3;
                            (void)ignored;
                        }
                    }
                }
                {
                    J2CExFrame j2c_tf4;
                    static const int32_t j2c_tc4[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                    if (setjmp(j2c_tf4.jb) == 0) {
                        j2c_virt_release_0((void *)(self->codec));
                        J2C_ex_pop(&j2c_tf4);
                    } else {
                        void *j2c_te4 = j2c_tf4.exc;
                        if (J2C_ex_is(j2c_te4, J2C_EX_Throwable)) {
                            void * ignored = j2c_te4;
                            (void)ignored;
                        }
                    }
                }
                (self->codec = NULL);
                J2C_TODO("metodo de objeto externo", "Object.notifyAll");
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            {
                J2CExFrame j2c_tf5;
                static const int32_t j2c_tc5[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
                if (setjmp(j2c_tf5.jb) == 0) {
                    j2c_virt_stop_0((void *)(self->codec));
                    J2C_ex_pop(&j2c_tf5);
                } else {
                    void *j2c_te5 = j2c_tf5.exc;
                    if (J2C_ex_is(j2c_te5, J2C_EX_Throwable)) {
                        void * ignored = j2c_te5;
                        (void)ignored;
                    }
                }
            }
            {
                J2CExFrame j2c_tf6;
                static const int32_t j2c_tc6[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf6, j2c_tc6, 1);
                if (setjmp(j2c_tf6.jb) == 0) {
                    j2c_virt_release_0((void *)(self->codec));
                    J2C_ex_pop(&j2c_tf6);
                } else {
                    void *j2c_te6 = j2c_tf6.exc;
                    if (J2C_ex_is(j2c_te6, J2C_EX_Throwable)) {
                        void * ignored = j2c_te6;
                        (void)ignored;
                    }
                }
            }
            (self->codec = NULL);
            J2C_TODO("metodo de objeto externo", "Object.notifyAll");
        }
    }
}

/* parcial: 18 TODO */
void AlphaDecoder_runCache(AlphaDecoder *self) {
    BufferInfo * info = J2C_TODO("new de classe externa", "BufferInfo");
    int32_t volatile fed = 0;
    bool volatile eosSent = false;
    bool volatile outDone = false;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            while (((!self->stop) && (!outDone))) {
                {
                if ((!eosSent)) {
                    {
                    int32_t in = J2C_TODO("metodo de objeto externo", "MediaCodec.dequeueInputBuffer");
                    if ((in >= 0)) {
                        {
                        if ((fed < self->idx->count)) {
                            {
                            ByteBuffer * ib = J2C_TODO("metodo de objeto externo", "MediaCodec.getInputBuffer");
                            int32_t n = self->idx->length[fed];
                            if (((ib != NULL) && (n <= ByteBuffer_capacity(ib)))) {
                                {
                                ByteBuffer_clear(ib);
                                ByteBuffer_putBuf(ib, self->data, self->idx->offset[fed], n);
                                J2C_TODO("metodo de objeto externo", "MediaCodec.queueInputBuffer");
                                }
                            } else {
                                {
                                J2C_TODO("metodo de objeto externo", "MediaCodec.queueInputBuffer");
                                }
                            }
                            (fed++);
                            }
                        } else {
                            {
                            J2C_TODO("metodo de objeto externo", "MediaCodec.queueInputBuffer");
                            (eosSent = true);
                            }
                        }
                        }
                    }
                    }
                }
                int32_t o = J2C_TODO("metodo de objeto externo", "MediaCodec.dequeueOutputBuffer");
                if ((o >= 0)) {
                    {
                    bool eos = (((intptr_t)(J2C_TODO("campo de objeto externo", "BufferInfo.flags")) & (intptr_t)(J2C_TODO("campo de objeto sem tipo", "BUFFER_FLAG_END_OF_STREAM"))) != 0);
                    {
                        J2CExFrame j2c_tf2;
                        volatile int j2c_tr2 = 0;
                        static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            if (((!eos) || (J2C_TODO("campo de objeto externo", "BufferInfo.size") > 0))) {
                                {
                                Frame * f = Frame_new();
                                (f->cached = true);
                                if ((AlphaDecoder_fill(self, f, o, J2C_TODO("campo de objeto externo", "BufferInfo.presentationTimeUs")) && (self->cacheCount < J2C_ALEN(self->cacheArr)))) {
                                    {
                                    (self->cacheArr[self->cacheCount] = f);
                                    (self->cacheCount = (self->cacheCount + 1));
                                    }
                                }
                                }
                            }
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                            {
                                J2C_TODO("metodo de objeto externo", "MediaCodec.releaseOutputBuffer");
                                j2c_tr2 = 1;
                                J2C_throw(j2c_te2);
                            }
                        }
                        if (!j2c_tr2) {
                            J2C_TODO("metodo de objeto externo", "MediaCodec.releaseOutputBuffer");
                        }
                    }
                    if (eos) {
                        (outDone = true);
                    }
                    }
                }
                }
            }
            (self->cacheDone = true);
            Log_i(AlphaDecoder_TAG, J2C_concat(J2C_concat(J2C_concat(J2C_concat("alpha em cache: ", Str_valueOfI((int32_t)(self->cacheCount))), "/"), Str_valueOfI((int32_t)(self->idx->count))), " frames"));
            if (VideoLog_DEBUG) {
                {
                int32_t n = self->cacheCount;
                int32_t volatile blank = 0;
                int32_t volatile lo = 255;
                int32_t volatile hi = 0;
                J2CSB * sbm = J2CSB_new();
                for (int32_t i = 0; (i < n); (i++)) {
                    {
                    int32_t m = AlphaDecoder_meanAlpha(self->cacheArr[i]);
                    if ((m < 3)) {
                        (blank++);
                    }
                    (lo = fmin(lo, m));
                    (hi = fmax(hi, m));
                    if ((n <= 150)) {
                        J2C_TODO("String.append");
                    }
                    }
                }
                VideoLog_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("alpha cache pronto: ", Str_valueOfI((int32_t)(n))), "/"), Str_valueOfI((int32_t)(self->idx->count))), " frames, "), Str_valueOfI((int32_t)(self->idx->width))), "x"), Str_valueOfI((int32_t)(self->idx->height))), ", pts "), Str_valueOfL((int64_t)(((n > 0) ? (self->cacheArr[0]->ptsUs / 1000) : (-1))))), ".."), Str_valueOfL((int64_t)(((n > 0) ? (self->cacheArr[(n - 1)]->ptsUs / 1000) : (-1))))), "ms, vazios(<3)="), Str_valueOfI((int32_t)(blank))), ", media min/max="), Str_valueOfI((int32_t)(lo))), "/"), Str_valueOfI((int32_t)(hi))));
                if ((n <= 150)) {
                    VideoLog_log(J2C_concat("alpha medio por frame:", ((const char *)(sbm))));
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_e(AlphaDecoder_TAG, J2C_concat("thread (cache) falhou: ", J2C_ex_toString(t)));
                if ((self->cacheCount == 0)) {
                    (self->failed = true);
                }
            } else {
                {
                    J2CExFrame j2c_tf3;
                    static const int32_t j2c_tc3[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                    if (setjmp(j2c_tf3.jb) == 0) {
                        j2c_virt_stop_0((void *)(self->codec));
                        J2C_ex_pop(&j2c_tf3);
                    } else {
                        void *j2c_te3 = j2c_tf3.exc;
                        if (J2C_ex_is(j2c_te3, J2C_EX_Throwable)) {
                            void * ignored = j2c_te3;
                            (void)ignored;
                        }
                    }
                }
                {
                    J2CExFrame j2c_tf4;
                    static const int32_t j2c_tc4[] = { J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                    if (setjmp(j2c_tf4.jb) == 0) {
                        j2c_virt_release_0((void *)(self->codec));
                        J2C_ex_pop(&j2c_tf4);
                    } else {
                        void *j2c_te4 = j2c_tf4.exc;
                        if (J2C_ex_is(j2c_te4, J2C_EX_Throwable)) {
                            void * ignored = j2c_te4;
                            (void)ignored;
                        }
                    }
                }
                (self->codec = NULL);
                J2C_TODO("metodo de objeto externo", "Object.notifyAll");
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            {
                J2CExFrame j2c_tf5;
                static const int32_t j2c_tc5[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
                if (setjmp(j2c_tf5.jb) == 0) {
                    j2c_virt_stop_0((void *)(self->codec));
                    J2C_ex_pop(&j2c_tf5);
                } else {
                    void *j2c_te5 = j2c_tf5.exc;
                    if (J2C_ex_is(j2c_te5, J2C_EX_Throwable)) {
                        void * ignored = j2c_te5;
                        (void)ignored;
                    }
                }
            }
            {
                J2CExFrame j2c_tf6;
                static const int32_t j2c_tc6[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf6, j2c_tc6, 1);
                if (setjmp(j2c_tf6.jb) == 0) {
                    j2c_virt_release_0((void *)(self->codec));
                    J2C_ex_pop(&j2c_tf6);
                } else {
                    void *j2c_te6 = j2c_tf6.exc;
                    if (J2C_ex_is(j2c_te6, J2C_EX_Throwable)) {
                        void * ignored = j2c_te6;
                        (void)ignored;
                    }
                }
            }
            (self->codec = NULL);
            J2C_TODO("metodo de objeto externo", "Object.notifyAll");
        }
    }
}

/* parcial: 11 TODO */
bool AlphaDecoder_fill(AlphaDecoder *self, Frame * f, int32_t outIndex, int64_t taggedPts) {
    Image * img = J2C_TODO("metodo de objeto externo", "MediaCodec.getOutputImage");
    if ((img == NULL)) {
        return false;
    }
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Rect * volatile crop = J2C_TODO("metodo de objeto externo", "Image.getCropRect");
            if ((((crop == NULL) || (Rect_width(crop) <= 0)) || (Rect_height(crop) <= 0))) {
                {
                (crop = J2C_TODO("new de classe externa", "Rect"));
                }
            }
            int32_t w = Rect_width(crop);
            int32_t h = Rect_height(crop);
            if (((w <= 0) || (h <= 0))) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                j2c_virt_close_0((void *)(img));
                return j2c_return_2;
            }
            Plane * p = (Plane *)0;
            ByteBuffer * src = J2C_TODO("metodo de objeto externo", "Plane.getBuffer");
            int32_t rs = J2C_TODO("metodo de objeto externo", "Plane.getRowStride");
            int32_t ps = J2C_TODO("metodo de objeto externo", "Plane.getPixelStride");
            if (((f->buf == NULL) || (ByteBuffer_capacity(f->buf) < (w * h)))) {
                (f->buf = ByteBuffer_allocateDirect((w * h)));
            }
            ByteBuffer * dst = f->buf;
            ByteBuffer_clear(dst);
            for (int32_t y = 0; (y < h); (y++)) {
                {
                int32_t row = (((intptr_t)((J2C_TODO("campo de objeto externo", "Rect.top") + y)) * (intptr_t)(rs)) + ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.left")) * (intptr_t)(ps)));
                if ((ps == 1)) {
                    {
                    ByteBuffer_clear(src);
                    J2C_TODO("API externa sem esse metodo", "ByteBuffer.limit");
                    ByteBuffer_positionSet(src, row);
                    ByteBuffer_putBuffer(dst, src);
                    }
                } else {
                    {
                    for (int32_t x = 0; (x < w); (x++)) {
                        ByteBuffer_put(dst, ByteBuffer_getAt(src, (row + (x * ps))));
                    }
                    }
                }
                }
            }
            ByteBuffer_positionSet(dst, 0);
            J2C_TODO("API externa sem esse metodo", "ByteBuffer.limit");
            (f->w = w);
            (f->h = h);
            (f->ptsUs = (taggedPts & AlphaDecoder_PTS_MASK));
            (f->loop = ((int32_t)(((uint32_t)(intptr_t)(taggedPts) >> (AlphaDecoder_LOOP_SHIFT)))));
            (f->abs = ((((int64_t)(f->loop)) * self->idx->count) + AlphaDecoder_indexAt(self, f->ptsUs)));
            bool j2c_return_3 = true;
            J2C_ex_pop(&j2c_tf1);
            j2c_virt_close_0((void *)(img));
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                j2c_virt_close_0((void *)(img));
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            j2c_virt_close_0((void *)(img));
        }
    }
}

/* parcial: 1 TODO */
bool AlphaDecoder_awaitFirstFrame(AlphaDecoder *self, int64_t timeoutMs) {
    int64_t until = (J2C_millis() + timeoutMs);
    if (self->cacheMode) {
        {
        while (((((self->cacheCount == 0) && (!self->failed)) && (!self->stop)) && (J2C_millis() < until))) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(5);
            }
        }
        return (self->cacheCount > 0);
        }
    }
    while (((ArrayDeque_isEmpty(self->ready) && (!self->failed)) && (!self->stop))) {
        {
        int64_t left = ((intptr_t)(until) - (intptr_t)(J2C_millis()));
        if ((left <= 0)) {
            return false;
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo de objeto externo", "Object.wait");
        }
    }
    return (!ArrayDeque_isEmpty(self->ready));
}

/* parcial: 2 TODO */
Frame * AlphaDecoder_pick(AlphaDecoder *self, int64_t posUs, int64_t toleranceUs) {
    if (self->cacheMode) {
        {
        int32_t n = self->cacheCount;
        if ((n == 0)) {
            return NULL;
        }
        int64_t target = (posUs + toleranceUs);
        int32_t lo = 0;
        int32_t hi = (n - 1);
        int32_t best = 0;
        while ((lo <= hi)) {
            {
            int32_t mid = ((uint32_t)(intptr_t)((lo + hi)) >> (1));
            if ((self->cacheArr[mid]->ptsUs <= target)) {
                {
                (best = mid);
                (lo = (mid + 1));
                }
            } else {
                {
                (hi = (mid - 1));
                }
            }
            }
        }
        if ((best == self->lastIdx)) {
            return NULL;
        }
        (self->lastIdx = best);
        return self->cacheArr[best];
        }
    }
    if (((self->lastPosUs >= 0) && ((posUs + self->wrapBackUs) < self->lastPosUs))) {
        (self->curLoop++);
    }
    (self->lastPosUs = posUs);
    Frame * chosen = NULL;
    for (; ; ) {
        {
        Frame * h = J2C_TODO("API externa sem esse metodo", "ArrayDeque.peekFirst");
        if ((h == NULL)) {
            break;
        }
        bool take = ((h->loop < self->curLoop) || ((h->loop == self->curLoop) && (h->ptsUs <= (posUs + toleranceUs))));
        if ((!take)) {
            break;
        }
        ArrayDeque_pollFirst(self->ready);
        if ((chosen != NULL)) {
            ArrayDeque_addLast(self->free, chosen);
        }
        (chosen = h);
        }
    }
    J2C_TODO("metodo de objeto externo", "Object.notifyAll");
    return chosen;
}

/* parcial: 1 TODO */
void AlphaDecoder_restart(AlphaDecoder *self) {
    if (self->cacheMode) {
        {
        (self->lastIdx = (-1));
        return;
        }
    }
    (self->restartGen++);
    Frame * f;
    while (((f = ArrayDeque_pollFirst(self->ready)) != NULL)) {
        ArrayDeque_addLast(self->free, f);
    }
    J2C_TODO("metodo de objeto externo", "Object.notifyAll");
    (self->curLoop = 0);
    (self->lastPosUs = (-1));
}

/* completo: 0 TODO */
int32_t AlphaDecoder_meanAlpha(Frame * f) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    ByteBuffer * b = f->buf;
    int32_t total = (f->w * f->h);
    if (((b == NULL) || (total <= 0))) {
        return (-1);
    }
    int64_t sum = 0;
    int32_t c = 0;
    for (int32_t i = 0; (i < total); (i += 7)) {
        {
        (sum += (ByteBuffer_getAt(b, i) & 0xFF));
        (c++);
        }
    }
    return ((c == 0) ? (-1) : ((int32_t)((sum / c))));
}

/* completo: 0 TODO */
int32_t AlphaDecoder_frameCount(AlphaDecoder *self) {
    return self->idx->count;
}

/* completo: 0 TODO */
int32_t AlphaDecoder_indexAt(AlphaDecoder *self, int64_t posUs) {
    int32_t lo = 0;
    int32_t hi = (self->idx->count - 1);
    int32_t best = 0;
    while ((lo <= hi)) {
        {
        int32_t mid = ((uint32_t)(intptr_t)((lo + hi)) >> (1));
        if ((self->idx->ptsUs[mid] <= posUs)) {
            {
            (best = mid);
            (lo = (mid + 1));
            }
        } else {
            {
            (hi = (mid - 1));
            }
        }
        }
    }
    return best;
}

/* parcial: 2 TODO */
Frame * AlphaDecoder_pickAbs(AlphaDecoder *self, int64_t target) {
    if (self->cacheMode) {
        {
        int32_t n = self->cacheCount;
        if ((n == 0)) {
            return NULL;
        }
        int32_t i = ((int32_t)((target % self->idx->count)));
        if ((i >= n)) {
            (i = (n - 1));
        }
        if ((i == self->lastIdx)) {
            return NULL;
        }
        (self->lastIdx = i);
        return self->cacheArr[i];
        }
    }
    Frame * chosen = NULL;
    while (true) {
        {
        Frame * h = J2C_TODO("API externa sem esse metodo", "ArrayDeque.peekFirst");
        if (((h == NULL) || (h->abs > target))) {
            break;
        }
        ArrayDeque_pollFirst(self->ready);
        if ((chosen != NULL)) {
            ArrayDeque_addLast(self->free, chosen);
        }
        (chosen = h);
        }
    }
    if ((chosen != NULL)) {
        J2C_TODO("metodo de objeto externo", "Object.notifyAll");
    }
    return chosen;
}

/* parcial: 1 TODO */
void AlphaDecoder_recycle(AlphaDecoder *self, Frame * f) {
    if (((f == NULL) || f->cached)) {
        return;
    }
    ArrayDeque_addLast(self->free, f);
    J2C_TODO("metodo de objeto externo", "Object.notifyAll");
}

/* parcial: 2 TODO */
void AlphaDecoder_release(AlphaDecoder *self) {
    (self->stop = true);
    J2C_TODO("metodo de objeto externo", "Object.notifyAll");
    Thread * t = self->thread;
    if (((t != NULL) && (t != J2C_TODO("API externa sem stub", "Thread.currentThread")))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_joinTimeout(t, 400);
        }
    }
    if ((t == NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if ((self->codec != NULL)) {
                    j2c_virt_release_0((void *)(self->codec));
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
        (self->codec = NULL);
        }
    }
}

void AlphaDecoder__clinit(void) {
    AlphaDecoder_TAG = "AlphaDecoder";
    AlphaDecoder_POOL = 8;
    AlphaDecoder_LOOP_SHIFT = 40;
    AlphaDecoder_PTS_MASK = ((1LL << AlphaDecoder_LOOP_SHIFT) - 1);
    AlphaDecoder_MAX_CACHE_BYTES = ((64LL * 1024) * 1024);
}

