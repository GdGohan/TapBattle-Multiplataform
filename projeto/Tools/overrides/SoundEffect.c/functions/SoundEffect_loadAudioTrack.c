int32_t SoundEffect_loadAudioTrack(SoundEffect *self, Context * ctx, int8_t * bArr) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((bArr == NULL) || (self->audio_count >= SoundEffect_CLIP_MAX))) {
                int32_t j2c_return_2 = (-1);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            SoundEffect_ensureVoices(self);
            int32_t idx = self->audio_count;
            if ((ext_o_a || GlobalH_isPriv)) {
                {
                (self->wave[idx] = bArr);
                (self->waveRate[idx] = 22050);
                (self->waveCh[idx] = 1);
                }
            } else {
                {
                WavInfo * w = SoundEffect_parseWav(self, bArr);
                if (((w != NULL) && w->pcmOk)) {
                    {
                    int32_t * oc = J2C_NEWARR(int32_t, 1);
                    (self->wave[idx] = SoundEffect_toPcm16(self, bArr, w, oc));
                    if ((self->wave[idx] == NULL)) {   /* port: sem memoria para o PCM: mesmo retorno do catch do Java */
                        Log_e(SoundEffect_TAG, "loadAudioTrack: sem memoria para o PCM");
                        J2C_arrfree(oc); J2C_mem_free(w);
                        J2C_ex_pop(&j2c_tf1);
                        return (-1);
                    }
                    if ((self->wave[idx] == NULL)) {   /* port: sem memoria para o PCM: mesmo retorno do catch do Java */
                        Log_e(SoundEffect_TAG, "loadAudioTrack: sem memoria para o PCM");
                        J2C_arrfree(oc); J2C_mem_free(w);
                        J2C_ex_pop(&j2c_tf1);
                        return (-1);
                    }
                    if ((self->wave[idx] == NULL)) {   /* port: sem memoria para o PCM: mesmo retorno do catch do Java */
                        Log_e(SoundEffect_TAG, "loadAudioTrack: sem memoria para o PCM");
                        J2C_arrfree(oc); J2C_mem_free(w);
                        J2C_ex_pop(&j2c_tf1);
                        return (-1);
                    }
                    if ((self->wave[idx] == NULL)) {   /* port: sem memoria para o PCM: mesmo retorno do catch do Java */
                        Log_e(SoundEffect_TAG, "loadAudioTrack: sem memoria para o PCM");
                        J2C_arrfree(oc); J2C_mem_free(w);
                        J2C_ex_pop(&j2c_tf1);
                        return (-1);
                    }
                    if ((self->wave[idx] == NULL)) {   /* port: sem memoria para o PCM: mesmo retorno do catch do Java */
                        Log_e(SoundEffect_TAG, "loadAudioTrack: sem memoria para o PCM");
                        J2C_arrfree(oc); J2C_mem_free(w);
                        J2C_ex_pop(&j2c_tf1);
                        return (-1);
                    }
                    (self->waveRate[idx] = w->rate);
                    (self->waveCh[idx] = oc[0]);
                    J2C_arrfree(oc);   /* port: temporario (o Java contava com o GC) */
                    J2C_arrfree(oc);   /* port: temporario (o Java contava com o GC) */
                    J2C_arrfree(oc);   /* port: temporario (o Java contava com o GC) */
                    J2C_arrfree(oc);   /* port: temporario (o Java contava com o GC) */
                    J2C_arrfree(oc);   /* port: temporario (o Java contava com o GC) */
                    }
                } else if (AndroidData_privatem) {
                    {
                    int32_t volatile off = ((w != NULL) ? w->dataOff : 44);
                    if (((off < 0) || (off >= J2C_ALEN(bArr)))) {
                        (off = 0);
                    }
                    (self->wave[idx] = J2C_arrcopyRange(bArr, off, J2C_ALEN(bArr), sizeof(*(bArr))));
                    (self->waveRate[idx] = 22050);
                    (self->waveCh[idx] = 1);
                    }
                } else {
                    {
                    File * temp = File_createTempFileIn("snd_", ".tmp", Context_getCacheDir(ctx));
                    FileOutputStream * fos = FileOutputStream_new(temp);
                    OutputStream_writeArray(((OutputStream *)(fos)), bArr);
                    FileOutputStream_close(fos);
                    (self->waveFile[idx] = temp);
                    (self->wave[idx] = J2C_NEWARR(int8_t, 0));
                    }
                }
                J2C_mem_free(w);   /* port: WavInfo temporario (o Java contava com o GC) */
                J2C_mem_free(w);   /* port: WavInfo temporario (o Java contava com o GC) */
                J2C_mem_free(w);   /* port: WavInfo temporario (o Java contava com o GC) */
                J2C_mem_free(w);   /* port: WavInfo temporario (o Java contava com o GC) */
                J2C_mem_free(w);   /* port: WavInfo temporario (o Java contava com o GC) */
                }
            }
            (self->audio_count++);
            int32_t j2c_return_3 = self->audio_count;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(SoundEffect_TAG, J2C_concat("233:", J2C_ex_toString(e)));
                return (-1);
            }
        }
    }
}
