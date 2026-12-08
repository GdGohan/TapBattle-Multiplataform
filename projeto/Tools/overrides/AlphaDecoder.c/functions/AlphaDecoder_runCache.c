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
                    (lo = J2C_minI(lo, m));
                    (hi = J2C_maxI(hi, m));
                    if ((n <= 150)) {
                        J2CSB_appendI(J2CSB_appendC(sbm, ' '), m);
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
