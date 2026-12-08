/* j2c v4: SoundEffect */
#include "j2c_all.h"
/* Port: liberacao dos PCM dos efeitos/vozes (o Java contava com o GC).
 * SoundEffect_releaseAudio zerava wave[i] e os PCM16 de todas as vozes dos personagens ficavam perdidos a cada
 * SoundLoad (no PSP o heap esgotava e toPcm16 gravava num array NULL). wave[i] e sempre uma copia propria
 * (toPcm16 / J2C_arrcopyRange / array vazio; o ramo que guardaria o bArr do GameData e codigo morto: ext_o_a e
 * GlobalH_isPriv sao false), entao pode ser liberado. Uma voz pode estar copiando o PCM para o AudioTrack nesse
 * instante (thread audioThread): esse array fica pendente e a propria voz o libera ao terminar. */
#define SE_VOICES 3
#define SE_PENDING_MAX 64
static int8_t *se_busy[SE_VOICES];          /* PCM que cada voz esta escrevendo agora (sob ap_plat_audio_lock) */
static int8_t *se_pending[SE_PENDING_MAX];  /* liberados pelo jogo enquanto uma voz os usava */
static int se_npending;
static bool se_in_use(const int8_t *p) { for (int i = 0; i < SE_VOICES; i++) if (se_busy[i] == p) return true; return false; }
/* chamar com ap_plat_audio_lock */
static void se_release_pcm(int8_t *p) {
    if (!p) return;
    if (!se_in_use(p)) { J2C_arrfree(p); return; }
    for (int i = 0; i < se_npending; i++) if (se_pending[i] == p) return;
    if (se_npending < SE_PENDING_MAX) se_pending[se_npending++] = p;   /* cheio: vaza (seguro) em vez de liberar em uso */
}
/* chamar com ap_plat_audio_lock, depois que a voz deixou de usar p */
static void se_collect_pending(int8_t *p) {
    if (!p || se_in_use(p)) return;
    for (int i = 0; i < se_npending; i++) if (se_pending[i] == p) {
        J2C_arrfree(p); se_pending[i] = se_pending[--se_npending]; return;
    }
}

const char * SoundEffect_BGSE;
SoundEffect * SoundEffect_Instance;
int32_t SoundEffect_SEBG;
const char * SoundEffect_TAG;
const char * * SoundEffect_ars;
int32_t SoundEffect_CLIP_MAX;
const char * SoundEffect_lastBgm;
void SoundEffect___init(SoundEffect *self) {
    if (!self) return;
}

SoundEffect *SoundEffect_new(void) {
    SoundEffect *self = (SoundEffect *)J2C_OBJECT_CALLOC(1, sizeof(SoundEffect));
    if (!self) return NULL;
    self->__cls = SoundEffect_CLSID;
    self->AUDIO_MAX = 3;
    self->SE_MAX = 999;
    self->arr = false;
    self->at = NULL;
    self->audio_count = 0;
    self->audio_play_index = 0;
    self->audio_playno = J2C_NEWARR(int32_t, 3);
    self->audio_status = J2C_NEWARR(int32_t, 3);
    self->audio_thread = J2C_NEWARR(audioThread *, 3);
    self->audio_volume = 1.0f;
    self->f2 = 1.0f;
    self->intValue = (-1);
    self->mp = MediaPlayer_new();
    self->mp2 = MediaPlayer_new();
    self->mshow = false;
    self->play_id = (-1);
    self->play_thread = J2C_NEWARR(Thread *, 3);
    self->soundPool = NULL;
    self->soundPoolMap = NULL;
    self->sound_count = 0;
    self->wave = J2C_NEWARR2(int8_t *, SoundEffect_CLIP_MAX, 0);
    self->waveRate = J2C_NEWARR(int32_t, SoundEffect_CLIP_MAX);
    self->waveCh = J2C_NEWARR(int32_t, SoundEffect_CLIP_MAX);
    self->waveFile = J2C_NEWARR(File *, SoundEffect_CLIP_MAX);
    self->trackRate = J2C_NEWARR(int32_t, 3);
    self->trackCh = J2C_NEWARR(int32_t, 3);
    self->mediaFiles = J2CList_new();
    self->seMpSet = J2CList_new();
    self->stopBgmRules = J2CList_new();
    self->audioDacStamp = INT64_MIN;
    self->menuLock = J2C_TODO("new de classe externa", "Object");
    SoundEffect___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t SoundEffect_getAudioIndex(SoundEffect *self) {
    if ((self->at != NULL)) {
        {
        for (int32_t i = 0; (i < J2C_ALEN(self->at)); (i++)) {
            {
            int32_t i2 = ((self->audio_play_index + i) % 3);
            if ((self->audio_status[i2] != 0)) {
                continue;
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            AudioTrack * t = self->at[i2];
            if (((t == NULL) || ((AudioTrack_getPlayState(t) == 1) && ((AudioTrack_getState(t) == 1) || (AudioTrack_getState(t) == 2))))) {
                {
                (self->audio_play_index++);
                return i2;
                }
            }
            }
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
SoundEffect * SoundEffect_getInstance(void) {
    if ((SoundEffect_Instance == NULL)) {
        {
        (SoundEffect_Instance = SoundEffect_new());
        }
    }
    return SoundEffect_Instance;
}

/* completo: 0 TODO */
int32_t SoundEffect_getSound(const char * str) {
    return 0;
}

/* completo: 0 TODO */
void SoundEffect_dispose(SoundEffect *self) {
    if ((self->soundPool != NULL)) {
        {
        SoundPool_release(self->soundPool);
        (self->soundPool = NULL);
        J2CMap_clear(self->soundPoolMap);
        (self->soundPoolMap = NULL);
        }
    }
    (self->sound_count = 0);
    (self->play_id = (-1));
    if ((self->mp != NULL)) {
        {
        SoundEffect_stopBgm(self);
        MediaPlayer_release(self->mp);
        (self->mp = NULL);
        }
    }
    for (int32_t i = 0; (i < 3); (i++)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((self->play_thread[i] != NULL)) {
            {
            audioThread_End(self->audio_thread[i]);
            Thread_join(self->play_thread[i]);
            }
        }
        (self->audio_thread[i] = NULL);
        (self->play_thread[i] = NULL);
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Thread_sleep(20);
    if ((self->at != NULL)) {
        {
        SoundEffect_stopAudio(self);
        for (int32_t i2 = 0; (i2 < J2C_ALEN(self->at)); (i2++)) {
            {
            (self->audio_status[i2] = 0);
            if ((self->at[i2] != NULL)) {
                {
                AudioTrack_release(self->at[i2]);
                (self->at[i2] = NULL);
                }
            }
            }
        }
        (self->at = NULL);
        }
    }
}

/* completo: 0 TODO */
bool SoundEffect_isValidWav(SoundEffect *self, int8_t * data) {
    if ((J2C_ALEN(data) < 12)) {
        return false;
    }
    return ((((((((data[0] == 'R') && (data[1] == 'I')) && (data[2] == 'F')) && (data[3] == 'F')) && (data[8] == 'W')) && (data[9] == 'A')) && (data[10] == 'V')) && (data[11] == 'E'));
}

/* completo: 0 TODO */
bool SoundEffect_isPcmWav(SoundEffect *self, int8_t * data) {
    if ((J2C_ALEN(data) < 20)) {
        return false;
    }
    int32_t audioFormat = (((data[21] & 0xFF) << 8) | (data[20] & 0xFF));
    return (audioFormat == 1);
}

/* completo: 0 TODO */
int32_t SoundEffect_le16(int8_t * d, int32_t i) {
    return ((d[i] & 0xFF) | ((d[(i + 1)] & 0xFF) << 8));
}

/* completo: 0 TODO */
int32_t SoundEffect_le32(int8_t * d, int32_t i) {
    return ((((d[i] & 0xFF) | ((d[(i + 1)] & 0xFF) << 8)) | ((d[(i + 2)] & 0xFF) << 16)) | ((d[(i + 3)] & 0xFF) << 24));
}

/* completo: 0 TODO */
WavInfo * SoundEffect_parseWav(SoundEffect *self, int8_t * d) {
    if ((((d == NULL) || (J2C_ALEN(d) < 12)) || (!SoundEffect_isValidWav(self, d)))) {
        return NULL;
    }
    WavInfo * w = WavInfo_new();
    bool gotFmt = false;
    int32_t pos = 12;
    while (((pos + 8) <= J2C_ALEN(d))) {
        {
        int32_t size = SoundEffect_le32(d, (pos + 4));
        const char * id = Str_fromBytesRange(d, pos, 4);
        int32_t body = (pos + 8);
        if ((Str_eq(id, "fmt ") && ((body + 16) <= J2C_ALEN(d)))) {
            {
            (w->fmt = SoundEffect_le16(d, body));
            (w->ch = SoundEffect_le16(d, (body + 2)));
            (w->rate = SoundEffect_le32(d, (body + 4)));
            (w->bits = SoundEffect_le16(d, (body + 14)));
            if ((((w->fmt == 0xFFFE) && (size >= 40)) && ((body + 26) <= J2C_ALEN(d)))) {
                (w->fmt = SoundEffect_le16(d, (body + 24)));
            }
            (gotFmt = true);
            }
        } else if (Str_eq(id, "data")) {
            {
            int64_t len = (size & 0xFFFFFFFF);
            if (((len == 0) || ((body + len) > J2C_ALEN(d)))) {
                (len = (J2C_ALEN(d) - body));
            }
            (w->dataOff = body);
            (w->dataLen = ((int32_t)(len)));
            if (((body + len) >= J2C_ALEN(d))) {
                break;
            }
            }
        }
        if ((size < 0)) {
            break;
        }
        int64_t next = ((((int64_t)(body)) + (size & 0xFFFFFFFF)) + (size & 1));
        if ((next > J2C_ALEN(d))) {
            break;
        }
        (pos = ((int32_t)(next)));
        }
    }
    if (((((!gotFmt) || (w->dataOff < 0)) || (w->ch < 1)) || (w->rate <= 0))) {
        return (((w->dataOff >= 0) && gotFmt) ? w : NULL);
    }
    (w->pcmOk = (((w->fmt == 1) && ((((w->bits == 8) || (w->bits == 16)) || (w->bits == 24)) || (w->bits == 32))) || ((w->fmt == 3) && ((w->bits == 32) || (w->bits == 64)))));
    return w;
}

/* completo: 0 TODO */
int32_t SoundEffect_readSample16(int8_t * d, int32_t i, WavInfo * w) {
    if ((w->fmt == 3)) {
        {
        double v;
        if ((w->bits == 32)) {
            {
            (v = J2C_intBitsToFloat(SoundEffect_le32(d, i)));
            }
        } else {
            {
            int64_t lo = (SoundEffect_le32(d, i) & 0xFFFFFFFF);
            int64_t hi = (SoundEffect_le32(d, (i + 4)) & 0xFFFFFFFF);
            (v = J2C_longBitsToDouble(((hi << 32) | lo)));
            }
        }
        if ((v > 1.0)) {
            (v = 1.0);
        }
        if ((v < (-1.0))) {
            (v = (-1.0));
        }
        return ((int32_t)((v * 32767.0)));
        }
    }
    switch (w->bits) {
    case 8:
        return (((d[i] & 0xFF) - 128) << 8);
    case 16:
        return ((int16_t)(SoundEffect_le16(d, i)));
    case 24:
        return ((int16_t)(SoundEffect_le16(d, (i + 1))));
    default:
        return ((int16_t)(SoundEffect_le16(d, (i + 2))));
    }
}

/* completo: 0 TODO */
int8_t * SoundEffect_toPcm16(SoundEffect *self, int8_t * d, WavInfo * w, int32_t * outCh) {
    int32_t bytes = (w->bits / 8);
    int32_t ch = w->ch;
    int32_t frame = (bytes * ch);
    int32_t frames = (J2C_minI(w->dataLen, (J2C_ALEN(d) - w->dataOff)) / frame);
    int32_t oc = ((ch == 1) ? 1 : 2);
    (outCh[0] = oc);
    int8_t * out = J2C_NEWARR(int8_t, ((frames * oc) * 2));
    if ((out == NULL)) return NULL;   /* port: sem memoria (no Java, OutOfMemoryError); ap_oom_report ja registrou */
    if ((out == NULL)) return NULL;   /* port: sem memoria (no Java, OutOfMemoryError); ap_oom_report ja registrou */
    if ((out == NULL)) return NULL;   /* port: sem memoria (no Java, OutOfMemoryError); ap_oom_report ja registrou */
    if ((out == NULL)) return NULL;   /* port: sem memoria (no Java, OutOfMemoryError); ap_oom_report ja registrou */
    if ((out == NULL)) return NULL;   /* port: sem memoria (no Java, OutOfMemoryError); ap_oom_report ja registrou */
    int32_t p = w->dataOff;
    int32_t o = 0;
    for (int32_t f = 0; (f < frames); (f++)) {
        {
        if ((oc == 1)) {
            {
            int32_t s = SoundEffect_readSample16(d, p, w);
            (out[(o++)] = ((int8_t)(s)));
            (out[(o++)] = ((int8_t)((s >> 8))));
            }
        } else {
            {
            int32_t ls = 0;
            int32_t rs = 0;
            int32_t nl = 0;
            int32_t nr = 0;
            for (int32_t c = 0; (c < ch); (c++)) {
                {
                int32_t s = SoundEffect_readSample16(d, (p + (c * bytes)), w);
                if (((c & 1) == 0)) {
                    {
                    (ls += s);
                    (nl++);
                    }
                } else {
                    {
                    (rs += s);
                    (nr++);
                    }
                }
                }
            }
            int32_t l = (ls / nl);
            int32_t r = ((nr > 0) ? (rs / nr) : l);
            (out[(o++)] = ((int8_t)(l)));
            (out[(o++)] = ((int8_t)((l >> 8))));
            (out[(o++)] = ((int8_t)(r)));
            (out[(o++)] = ((int8_t)((r >> 8))));
            }
        }
        (p += frame);
        }
    }
    return out;
}

/* completo: 0 TODO */
void SoundEffect_ensureVoices(SoundEffect *self) {
    if ((self->at == NULL)) {
        {
        (self->at = J2C_NEWARR(AudioTrack *, 3));
        for (int32_t i = 0; (i < 3); (i++)) {
            {
            if ((self->audio_thread[i] == NULL)) {
                {
                (self->audio_thread[i] = audioThread_new(self));
                }
            }
            audioThread_setData(self->audio_thread[i], i);
            (self->play_thread[i] = Thread_new((Task)audioThread_run, self->audio_thread[i]));   /* antes: o objeto era passado como funcao -> SIGSEGV ao tocar o 1o audio */
            Thread_start(self->play_thread[i]);
            }
        }
        }
    }
}

/* completo: 0 TODO */
AudioTrack * SoundEffect_trackFor(SoundEffect *self, int32_t voice, int32_t rate, int32_t ch) {
    AudioTrack * t = self->at[voice];
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((((t != NULL) && (self->trackRate[voice] == rate)) && (self->trackCh[voice] == ch)) && (AudioTrack_getState(t) == 1))) {
                AudioTrack * j2c_return_2 = t;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            if ((t != NULL)) {
                AudioTrack_release(t);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    (self->at[voice] = NULL);
    int32_t chCfg = ((ch == 1) ? AudioFormat_CHANNEL_OUT_MONO : AudioFormat_CHANNEL_OUT_STEREO);
    int32_t r = J2C_maxI(4000, J2C_minI(192000, rate));
    int32_t min = AudioTrack_getMinBufferSizeCompat(r, chCfg, AudioFormat_ENCODING_PCM_16BIT);
    if ((min <= 0)) {
        return NULL;
    }
    AudioTrack * nt = AudioTrack_newCompat(3, r, chCfg, AudioFormat_ENCODING_PCM_16BIT, min, 1);
    if ((AudioTrack_getState(nt) != 1)) {
        {
        AudioTrack_release(nt);
        return NULL;
        }
    }
    (self->at[voice] = nt);
    (self->trackRate[voice] = rate);
    (self->trackCh[voice] = ch);
    return nt;
}

/* completo: 0 TODO */
void SoundEffect_playVoice(SoundEffect *self, int32_t voice) {
    /* J2C_REVIEW: try/catch aproximado */
    /* Port: le o PCM e o marca em uso na mesma secao critica de releaseAudio (ver se_release_pcm). */
    ap_plat_audio_lock();
    int32_t idx = self->audio_playno[voice];
    int8_t * pcm = (idx >= 0 && idx < J2C_ALEN(self->wave)) ? self->wave[idx] : NULL;
    int32_t rate = pcm ? self->waveRate[idx] : 0, ch = pcm ? self->waveCh[idx] : 0;
    if (pcm && voice >= 0 && voice < SE_VOICES) se_busy[voice] = pcm;
    ap_plat_audio_unlock();
    if (((pcm == NULL) || (J2C_ALEN(pcm) == 0))) {
        goto done;
    }
    AudioTrack * t = SoundEffect_trackFor(self, voice, rate, ch);
    if ((t == NULL)) {
        goto done;
    }
    AudioTrack_setStereoVolume(t, self->audio_volume, self->audio_volume);
    AudioTrack_play(t);
    AudioTrack_writeCompat(t, pcm, 0, J2C_ALEN(pcm));
    AudioTrack_flush(t);
    AudioTrack_stop(t);
done:
    if (voice >= 0 && voice < SE_VOICES) {
        ap_plat_audio_lock();
        se_busy[voice] = NULL;
        se_collect_pending(pcm);
        ap_plat_audio_unlock();
    }
}

/* completo: 0 TODO */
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

/* completo: 0 TODO */
int32_t SoundEffect_getWavBitsPerSample(SoundEffect *self, int8_t * data) {
    if (((data == NULL) || (J2C_ALEN(data) < 44))) {
        return 0;
    }
    return ((data[34] & 0xFF) | ((data[35] & 0xFF) << 8));
}

/* completo: 0 TODO */
int32_t SoundEffect_getWavChannels(SoundEffect *self, int8_t * data) {
    if (((data == NULL) || (J2C_ALEN(data) < 24))) {
        return AudioFormat_CHANNEL_OUT_MONO;
    }
    int32_t channels = ((data[22] & 0xFF) | ((data[23] & 0xFF) << 8));
    if ((channels == 1)) {
        return AudioFormat_CHANNEL_OUT_MONO;
    }
    if ((channels == 2)) {
        return AudioFormat_CHANNEL_OUT_STEREO;
    }
    return AudioFormat_CHANNEL_OUT_MONO;
}

/* completo: 0 TODO */
int32_t SoundEffect_getAudioEncoding(SoundEffect *self, int32_t bits) {
    switch (bits) {
    case 8:
        return AudioFormat_ENCODING_PCM_8BIT;
    case 16:
    case 24:
        return AudioFormat_ENCODING_PCM_16BIT;
    case 32:
        return AudioFormat_ENCODING_PCM_FLOAT;
    default:
        return AudioFormat_ENCODING_PCM_16BIT;
    }
}

/* completo: 0 TODO */
int32_t SoundEffect_getWavSampleRate(SoundEffect *self, int8_t * data) {
    if (((data == NULL) || (J2C_ALEN(data) < 44))) {
        return 22050;
    }
    if (((((data[0] != 'R') || (data[1] != 'I')) || (data[2] != 'F')) || (data[3] != 'F'))) {
        return 22050;
    }
    if (((((data[8] != 'W') || (data[9] != 'A')) || (data[10] != 'V')) || (data[11] != 'E'))) {
        return 22050;
    }
    if (((((data[12] != 'f') || (data[13] != 'm')) || (data[14] != 't')) || (data[15] != ' '))) {
        return 22050;
    }
    return ((((data[24] & 0xFF) | ((data[25] & 0xFF) << 8)) | ((data[26] & 0xFF) << 16)) | ((data[27] & 0xFF) << 24));
}

/* completo: 0 TODO */
void SoundEffect_onCompletion(SoundEffect *self, MediaPlayer * mediaPlayer) {
}

/* completo: 0 TODO */
void SoundEffect_playAudioTrack(SoundEffect *self, int32_t i, float f) {
    int32_t audioIndex;
    if (((((i >= 0) && (i < self->audio_count)) && (self->wave[i] != NULL)) && ((audioIndex = SoundEffect_getAudioIndex(self)) >= 0))) {
        {
        (self->audio_volume = f);
        (self->audio_status[audioIndex] = 1);
        (self->audio_playno[audioIndex] = i);
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_playAudio(SoundEffect *self, int32_t i, float f) {
    if ((((i >= 0) && (i < SoundEffect_CLIP_MAX)) && (self->waveFile[i] != NULL))) {
        {
        SoundEffect_playAudioMP(self, i, f);
        }
    } else {
        {
        SoundEffect_playAudioTrack(self, i, f);
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_playAudioMP(SoundEffect *self, int32_t i, float volume) {
    File * file = self->waveFile[i];
    if ((file == NULL)) {
        return;
    }
    Thread * t = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(SoundEffect_anon1_new(self, file, volume)));
    Thread_start(t);
}

/* completo: 0 TODO */
void SoundEffect_releaseAudio(SoundEffect *self) {
    /* Port: libera os PCM (o Java so soltava as referencias para o GC). Ver se_release_pcm no inicio do arquivo. */
    ap_plat_audio_lock();
    for (int32_t i = 0; (i < J2C_ALEN(self->wave)); (i++)) {
        {
        int8_t * old = self->wave[i];
        (self->wave[i] = NULL);
        se_release_pcm(old);
        if ((self->waveFile[i] != NULL)) {
            {
            File_delete(self->waveFile[i]);
            (self->waveFile[i] = NULL);
            }
        }
        }
    }
    (self->audio_count = 0);
    ap_plat_audio_unlock();
}

/* completo: 0 TODO */
void SoundEffect_stopAudio(SoundEffect *self) {
    if ((self->at != NULL)) {
        {
        for (int32_t i = 0; (i < J2C_ALEN(self->at)); (i++)) {
            {
            if (((self->at[i] != NULL) && (AudioTrack_getPlayState(self->at[i]) == 3))) {
                {
                AudioTrack_stop(self->at[i]);
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_pauseBgm(SoundEffect *self) {
    if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
        {
        MediaPlayer_pause(self->mp);
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_stopBgm(SoundEffect *self) {
    if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
        {
        MediaPlayer_stop(self->mp);
        }
    }
}

/* completo: 0 TODO */
MediaPlayer * SoundEffect_getMP(SoundEffect *self) {
    return self->mp;
}

/* completo: 0 TODO */
void SoundEffect_stopSE(SoundEffect *self) {
    if (((self->soundPool != NULL) && (self->play_id != (-1)))) {
        {
        (self->play_id = (-1));
        }
    }
}

/* parcial: 14 TODO */
int32_t SoundEffect_load(SoundEffect *self, Context *context, const char *str) {
    /* Java: i = Integer.parseInt(str.substring(3)); SoundPool.load(asset "<str>.ogg", senao "_0" -> "_"); soundPoolMap[i] = id. */
    if (!self || !context || !str || Str_len(str) < 4) return -1;
    char *end = NULL; long v = strtol(str + 3, &end, 10);
    if (end == str + 3 || (end && *end)) return -1;
    int32_t i = (int32_t)v;
    if (self->soundPool == NULL) self->soundPool = SoundPool_newCompat(20, 3, 80);
    if (self->soundPoolMap == NULL) self->soundPoolMap = J2CMap_new();
    if (!self->soundPool || !self->soundPoolMap) return -1;
    char name[256], alt[256]; snprintf(name, sizeof name, "%s.ogg", str); snprintf(alt, sizeof alt, "%s", str);
    char *us0 = strstr(alt, "_0"); if (us0) memmove(us0 + 1, us0 + 2, strlen(us0 + 2) + 1);   /* replaceFirst("_0", "_") */
    size_t al = strlen(alt); snprintf(alt + al, sizeof alt - al, ".ogg");
    int sid = 0;
    AssetFileDescriptor *fd = AssetManager_openFd(Context_getAssets(context), name, NULL);
    if (!fd && us0) fd = AssetManager_openFd(Context_getAssets(context), alt, NULL);
    if (fd) { sid = SoundPool_loadFd(self->soundPool, fd, 1); AssetFileDescriptor_close(fd); free(fd); }
    if (sid <= 0) {
        const char *path = File_getAbsolutePath(AndroidData_getFile(context, name));
        if (path && File_exists(AndroidData_getFile(context, name))) sid = SoundPool_load(self->soundPool, path, 1);
    }
    if (sid <= 0) return -1;     /* Java devolve -1 sem log (o jogo tenta ids ate 79, a maioria nao existe) */
    J2CMap_putK(self->soundPoolMap, J2C_box(i), J2C_box(sid), J2C_K_INT);   /* chave por valor: playSE consulta com &(int32_t){i} */
    self->sound_count++;
    return i;
}

/* completo: 0 TODO */
const char * SoundEffect_copyAssetToInternal(SoundEffect *self, Context * context, const char * filename) {
    /* J2C_REVIEW: try/catch aproximado */
    File * outFile = File_new2(Context_getCacheDir(context), filename);
    InputStream * in = AssetManager_openIS(Context_getAssets(context), filename);
    FileOutputStream * out = FileOutputStream_new(outFile);
    int8_t * buffer = J2C_NEWARR(int8_t, 1024);
    int32_t read;
    while (((read = InputStream_readArray(in, buffer)) != (-1))) {
        {
        OutputStream_write(&out->out, (const uint8_t *)buffer, 0, read);
        }
    }
    InputStream_close(in);
    OutputStream_flush(&out->out);
    FileOutputStream_close(out);
    return File_getAbsolutePath(outFile);
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
void SoundEffect_MPControl(SoundEffect *self, int32_t i) {
    if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
        {
        MediaPlayer_pause(self->mp);
        }
    } else if (((self->mp != NULL) && (!MediaPlayer_isPlaying(self->mp)))) {
        {
        ExecutorService * newSingleThreadExecutor = Executors_newSingleThreadExecutor();
        Handler * handler = Handler_new(Looper_getMainLooper());
        ExecutorService_execute(newSingleThreadExecutor, (Task)j2c_tramp_Task_run_0, (void *)(SoundEffect_anon2_new(self, handler, i)));
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_refreshAudioDac(SoundEffect *self) {
    File * file = AndroidData_getFile(Utility_activ, "Config/Audio.dac");
    int64_t m = (File_isFile(file) ? File_lastModified(file) : (-1LL));
    if ((m == self->audioDacStamp)) {
        return;
    }
    J2CList_clear(self->seMpSet);
    J2CList_clear(self->stopBgmRules);
    if ((m == (-1LL))) {
        {
        (self->audioDacStamp = m);
        return;
        }
    }
    BufferedReader * br = NULL;
    /* J2C_REVIEW: try/catch aproximado */
    (br = BufferedReader_newFileReader(FileReader_new(file)));
    const char * first = BufferedReader_readLine(br);
    bool rewrite = ((first == NULL) || (!Str_eq(first, "Extra audio function made by GdGohan")));
    J2CList * lines = J2CList_new();
    const char * line = NULL;
    while (((line = BufferedReader_readLine(br)) != NULL)) {
        J2CList_add(lines, (void *)(line));
    }
    BufferedReader_close(br);
    (br = NULL);
    if (rewrite) {
        {
        FileWriter * fw = FileWriter_newAppend(file, false);
        FileWriter_write(fw, "Extra audio function made by GdGohan\n");
        FileWriter_close(fw);
        J2CList_clear(lines);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(lines, j2c_iNone);
        {
        /* J2C_REVIEW: try/catch aproximado */
        if (Str_startsWith(l, "$SE_MP:")) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(Str_split(Str_trim(Str_sub(l, "$SE_MP:")), "\\s+")); j2c_iNone++) {
                const char * v = Str_split(Str_trim(Str_sub(l, "$SE_MP:")), "\\s+")[j2c_iNone];
                {
                /* J2C_REVIEW: try/catch aproximado */
                J2CList_add(self->seMpSet, J2C_box(J2C_TODO("Java boxed static API", "Integer.valueOf")));
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            }
        } else if (Str_startsWith(l, "$SE_STOPBGM:")) {
            {
            const char * * split = Str_split(l, "\\s+");
            int32_t se = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[0], "$SE_STOPBGM:"))), NULL, (int)(10))));
            int32_t time;
            if (Str_startsWith(split[1], "$TIME:")) {
                {
                (time = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[1], "$TIME:"))), NULL, (int)(10)))));
                }
            } else {
                {
                (time = (Str_startsWith(split[2], "$TIME:") ? ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[2], "$TIME:"))), NULL, (int)(10)))) : 0));
                }
            }
            J2CList_add(self->stopBgmRules, (void *)(J2C_ARRLIT(int32_t, 2, se, time)));
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    J2C_TODO("finally só no fluxo normal");
    if ((br != NULL)) {
        /* J2C_REVIEW: try/catch aproximado */
        BufferedReader_close(br);
        J2C_TODO("try/catch não traduzido", "Throwable");
    }
    (self->audioDacStamp = (File_isFile(file) ? File_lastModified(file) : (-1LL)));
}

/* completo: 0 TODO */
void SoundEffect_readAudioDacAndPlay(SoundEffect *self, int32_t i, MediaPlayer * mp2, float f, int32_t intValue) {
    SoundEffect_refreshAudioDac(self);
    bool hit;
    (hit = J2CList_containsK(self->seMpSet, ((const void *)(J2C_box(i))), J2C_K_INT));
    if (((!hit) || (mp2 == NULL))) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MediaPlayer_reset(mp2);
            const char * audioFilePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, J2C_concat(J2C_concat("se_+", Str_valueOfI((int32_t)(i))), ".ogg")));
            MediaPlayer_setDataSource(mp2, audioFilePath);
            MediaPlayer_prepare(mp2);
            MediaPlayer_setOnCompletionListener(mp2, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(SoundEffect_anon3_new(self, mp2)));
            MediaPlayer_setVolume(mp2, f, f);
            MediaPlayer_start(mp2);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_MenuSM(SoundEffect *self, Context * context, const char * str, float f, bool z, const char * str2) {
    (self->mshow = true);
    bool resume = SoundEffect_pauseCurrentBgm(self);
    MenuKit_runOnUi(SoundEffect_anon4_new(self, context, f, resume, str2, z));
}

/* completo: 0 TODO */
bool SoundEffect_pauseCurrentBgm(SoundEffect *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
        {
        MediaPlayer_pause(self->mp);
        return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
void SoundEffect_resumeCurrentBgm(SoundEffect *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IllegalStateException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((self->mp != NULL)) {
                MediaPlayer_start(self->mp);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IllegalStateException)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_playSEPlus(SoundEffect *self, int32_t i, float f) {
    if (((i < 80) || (i > 1000))) {
        {
        SoundEffect_readAudioDacAndPlay(self, i, self->mp2, f, self->intValue);
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_playTitle(SoundEffect *self, const char * str, float f) {
    if (Utility_useTitleSound()) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                File * TitleSound = AndroidData_getFile(Utility_activ, str);
                if ((!File_exists(TitleSound))) {
                    J2C_ex_pop(&j2c_tf1);
                    return;
                }
                const char * audioFilePath = File_getAbsolutePath(TitleSound);
                MediaPlayer * title = MediaPlayer_new();
                MediaPlayer_setDataSource(title, audioFilePath);
                MediaPlayer_prepare(title);
                MediaPlayer_setVolume(title, f, f);
                MediaPlayer_start(title);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_playSE(SoundEffect *self, int32_t i, float f) {
    BufferedReader * bufferedReader;
    int32_t parseInt;
    SoundEffect_MPControlNonStatic(self, i);
    (SoundEffect_SEBG = i);
    SoundEffect_MPControlNonStaticBGSE(self, SoundEffect_BGSE, SoundEffect_SEBG);
    if ((((self->intValue != i) && J2CMap_has(self->soundPoolMap, ((const void *)&(int32_t){(int32_t)(i)}))) && (self->soundPool != NULL))) {
        {
        (self->play_id = SoundPool_play(self->soundPool, J2C_unbox_i(((void *)(J2CMap_get(self->soundPoolMap, ((const void *)&(int32_t){(int32_t)(i)}))))), f, f, 1, 0, 1.0f));
        }
    }
    SoundEffect_refreshAudioDac(self);
    J2CList * hits = NULL;
    for (int32_t k = 0; (k < J2CList_size(self->stopBgmRules)); (k++)) {
        {
        int32_t * r = ((int32_t *)(J2CList_get(self->stopBgmRules, k)));
        if ((r[0] == i)) {
            {
            if ((hits == NULL)) {
                (hits = J2CList_new());
            }
            J2CList_add(hits, (void *)(r));
            }
        }
        }
    }
    if ((hits != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(hits); j2c_iNone++) {
            int32_t * r = (int32_t *)J2CList_get(hits, j2c_iNone);
            {
            SoundEffect_MPControl(self, 0);
            SoundEffect_MPControl(self, r[1]);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStatic(SoundEffect *self, int32_t i) {
    if (VideoIndex_hasSe(Utility_activ, i)) {
        SoundEffect_MPControlNonStaticSlow(self, i);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}

/* completo: 0 TODO */
void SoundEffect_waitVideoPause(SoundEffect *self) {
    if (Video_dialogisshow) {
        {
        while (Video_pausegm) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(4LL);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStaticSlow(SoundEffect *self, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/Video.dac"));
            BufferedReader * bufferedReader = BufferedReader_newFileReader(FileReader_new(Str_valueOfObj((const void *)(filePath))));
            if ((bufferedReader != NULL)) {
                {
                while (true) {
                    {
                    const char * readLine = BufferedReader_readLine(bufferedReader);
                    if ((readLine == NULL)) {
                        {
                        break;
                        }
                    } else if ((Str_startsWith(readLine, "SEPV:") && j2c_virt_equals_1((void *)(Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "SEPV:")[1], "PLAYER:")[0]), "\\s+", "")), Str_valueOfI(i)))) {
                        {
                        int32_t parseInt = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "TIME:")[1], "PAUSE:")[0]), "\\s+", "")), (int32_t)(10))));
                        if ((Str_contains(readLine, "STOPBGM:") && j2c_virt_equals_1((void *)(Str_replaceAll(Str_trim(Str_split(readLine, "STOPBGM:")[1]), "\\s+", "")), Str_valueOfI(1)))) {
                            {
                            if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
                                {
                                MediaPlayer_pause(self->mp);
                                }
                            }
                            if (((self->mp != NULL) && (!MediaPlayer_isPlaying(self->mp)))) {
                                {
                                SoundEffect_MPControl(self, parseInt);
                                }
                            }
                            }
                        }
                        if (Str_contains(readLine, "PAUSE:")) {
                            {
                            const char * replaceAll = Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                            if (Str_eq(replaceAll, Str_valueOfI(1))) {
                                {
                                (Video_pausegm = true);
                                }
                            }
                            if (Str_eq(replaceAll, Str_valueOfI(3))) {
                                {
                                (Video_pausegm = true);
                                }
                            }
                            }
                        }
                        if (Video_pausegm) {
                            {
                            Video_VideoTimeFS(parseInt);
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            BufferedReader_close(bufferedReader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    if (Video_dialogisshow) {
        {
        while (Video_pausegm) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(4LL);
            }
        }
        }
    }
}

/* parcial: 14 TODO */
void SoundEffect_playBgm(SoundEffect *self, Context * context, const char * str, float f, bool z) {
    Throwable * th;
    if ((f == 0)) {
        return;
    }
    (SoundEffect_lastBgm = str);
    if (touhouflowerstap_pause) {
        {
        if (((self->mp != NULL) && (!MediaPlayer_isPlaying(self->mp)))) {
            MediaPlayer_start(self->mp);
        }
        (touhouflowerstap_pause = false);
        return;
        }
    }
    Video_VideoBG(str, context);
    (SoundEffect_BGSE = str);
    Video_VideoBGSE(SoundEffect_BGSE, SoundEffect_SEBG, context);
    Log_e("Era 5", str);
    if ((self->mp != NULL)) {
        {
        if (MediaPlayer_isPlaying(self->mp)) {
            {
            MediaPlayer_stop(self->mp);
            }
        }
        MediaPlayer_reset(self->mp);
        }
    }
    if ((self->mp == NULL)) {
        {
        (self->mp = MediaPlayer_new());
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    if (AndroidData_assets) {
        {
        AssetFileDescriptor * openFd = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        (openFd = AssetManager_openFd(Context_getAssets(context), J2C_concat(str, ".ogg"), NULL));
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((openFd != NULL)) {
            MediaPlayer_setDataSourceAsset(self->mp, openFd);
            AssetFileDescriptor_close(openFd);
            free(openFd);
        }
        }
    } else {
        {
        const char * filePath = File_getAbsolutePath(AndroidData_getFile(context, J2C_concat(str, ".ogg")));
        MediaPlayer_setDataSource(self->mp, filePath);
        }
    }
    MediaPlayer_prepare(self->mp);
    J2C_TODO("try/catch não traduzido", "Throwable");
    MediaPlayer_setVolume(self->mp, f, f);
    MediaPlayer_setLooping(self->mp, z);
    MediaPlayer_start(self->mp);
    MediaPlayer_setOnCompletionListener(self->mp, NULL, NULL);   /* onCompletion() e vazio no Java; self nao e funcao */
    SoundEffect_MPControlNonStaticBG(self, SoundEffect_BGSE);
    SoundEffect_MPControlNonStaticBGSE(self, SoundEffect_BGSE, SoundEffect_SEBG);
}

/* parcial: 14 TODO */
void SoundEffect_playBgm2(SoundEffect *self, Context * context, const char * str, float f, bool z) {
    Log_e("Era 5", str);
    if ((f == 0)) {
        return;
    }
    if ((self->mp != NULL)) {
        {
        if (MediaPlayer_isPlaying(self->mp)) {
            {
            MediaPlayer_stop(self->mp);
            }
        }
        MediaPlayer_reset(self->mp);
        }
    }
    if ((self->mp == NULL)) {
        {
        (self->mp = MediaPlayer_new());
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    if (AndroidData_assets) {
        {
        AssetFileDescriptor * openFd = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        (openFd = AssetManager_openFd(Context_getAssets(context), J2C_concat(str, ".ogg"), NULL));
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((openFd != NULL)) {
            MediaPlayer_setDataSourceAsset(self->mp, openFd);
            AssetFileDescriptor_close(openFd);
            free(openFd);
        }
        }
    } else {
        {
        const char * filePath = File_getAbsolutePath(AndroidData_getFile(context, J2C_concat(str, ".ogg")));
        MediaPlayer_setDataSource(self->mp, filePath);
        }
    }
    MediaPlayer_prepare(self->mp);
    J2C_TODO("try/catch não traduzido", "Throwable");
    MediaPlayer_setVolume(self->mp, f, f);
    MediaPlayer_setLooping(self->mp, z);
    MediaPlayer_start(self->mp);
    MediaPlayer_setOnCompletionListener(self->mp, NULL, NULL);   /* onCompletion() e vazio no Java; self nao e funcao */
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStaticBG(SoundEffect *self, const char * str) {
    if (VideoIndex_hasBg(Utility_activ, str)) {
        SoundEffect_MPControlNonStaticBGSlow(self, str);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStaticBGSlow(SoundEffect *self, const char * str) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/Video.dac"));
            BufferedReader * bufferedReader = BufferedReader_newFileReader(FileReader_new(Str_valueOfObj((const void *)(filePath))));
            if ((bufferedReader != NULL)) {
                {
                while (true) {
                    {
                    const char * readLine = BufferedReader_readLine(bufferedReader);
                    if ((readLine == NULL)) {
                        {
                        break;
                        }
                    } else if ((Str_startsWith(readLine, "BGPV:") && j2c_virt_equals_1((void *)(Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "BGPV:")[1], "PLAYER:")[0]), "\\s+", "")), str))) {
                        {
                        int32_t parseInt = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "TIME:")[1], "PAUSE:")[0]), "\\s+", "")), (int32_t)(10))));
                        if ((Str_contains(readLine, "STOPBGM:") && j2c_virt_equals_1((void *)(Str_replaceAll(Str_trim(Str_split(readLine, "STOPBGM:")[1]), "\\s+", "")), Str_valueOfI(1)))) {
                            {
                            if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
                                {
                                MediaPlayer_pause(self->mp);
                                }
                            }
                            if (((self->mp != NULL) && (!MediaPlayer_isPlaying(self->mp)))) {
                                {
                                SoundEffect_MPControl(self, parseInt);
                                }
                            }
                            }
                        }
                        if (Str_contains(readLine, "PAUSE:")) {
                            {
                            const char * replaceAll = Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                            if (Str_eq(replaceAll, Str_valueOfI(1))) {
                                {
                                (Video_pausegm = true);
                                }
                            }
                            if (Str_eq(replaceAll, Str_valueOfI(3))) {
                                {
                                (Video_pausegm = true);
                                }
                            }
                            }
                        }
                        if (Video_pausegm) {
                            {
                            Video_VideoTimeFS(parseInt);
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            BufferedReader_close(bufferedReader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    if (Video_dialogisshow) {
        {
        while (Video_pausegm) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(4LL);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStaticBGSE(SoundEffect *self, const char * str, int32_t i) {
    if (VideoIndex_hasBgSe(Utility_activ, str, i)) {
        SoundEffect_MPControlNonStaticBGSESlow(self, str, i);
    } else {
        SoundEffect_waitVideoPause(self);
    }
}

/* completo: 0 TODO */
void SoundEffect_MPControlNonStaticBGSESlow(SoundEffect *self, const char * str, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/Video.dac"));
            BufferedReader * bufferedReader = BufferedReader_newFileReader(FileReader_new(Str_valueOfObj((const void *)(filePath))));
            if ((bufferedReader != NULL)) {
                {
                while (true) {
                    {
                    const char * readLine = BufferedReader_readLine(bufferedReader);
                    if ((readLine == NULL)) {
                        {
                        break;
                        }
                    } else if (Str_startsWith(readLine, "BGPV:")) {
                        {
                        const char * replaceAll = Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "BGPV:")[1], "SEPV:")[0]), "\\s+", "");
                        const char * replaceAll2 = Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "SEPV:")[1], "PLAYER:")[0]), "\\s+", "");
                        if ((Str_eq(replaceAll, str) && Str_eq(replaceAll2, Str_valueOfI(i)))) {
                            {
                            int32_t parseInt = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "TIME:")[1], "PAUSE:")[0]), "\\s+", "")), (int32_t)(10))));
                            if ((Str_contains(readLine, "STOPBGM:") && j2c_virt_equals_1((void *)(Str_replaceAll(Str_trim(Str_split(readLine, "STOPBGM:")[1]), "\\s+", "")), Str_valueOfI(1)))) {
                                {
                                if (((self->mp != NULL) && MediaPlayer_isPlaying(self->mp))) {
                                    {
                                    MediaPlayer_pause(self->mp);
                                    }
                                }
                                if (((self->mp != NULL) && (!MediaPlayer_isPlaying(self->mp)))) {
                                    {
                                    SoundEffect_MPControl(self, parseInt);
                                    }
                                }
                                }
                            }
                            if (Str_contains(readLine, "PAUSE:")) {
                                {
                                const char * replaceAll3 = Str_replaceAll(Str_trim(Str_split(Str_split(readLine, "PAUSE:")[1], "STOPBGM:")[0]), "\\s+", "");
                                if (Str_eq(replaceAll3, Str_valueOfI(1))) {
                                    {
                                    (Video_pausegm = true);
                                    }
                                }
                                if (Str_eq(replaceAll3, Str_valueOfI(3))) {
                                    {
                                    (Video_pausegm = true);
                                    }
                                }
                                }
                            }
                            if (Video_pausegm) {
                                {
                                Video_VideoTimeFS(parseInt);
                                }
                            }
                            }
                        }
                        }
                    }
                    }
                }
                }
            }
            BufferedReader_close(bufferedReader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    if (Video_dialogisshow) {
        {
        while (Video_pausegm) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(4LL);
            }
        }
        }
    }
}

void SoundEffect__clinit(void) {
    SoundEffect_BGSE = "";
    SoundEffect_Instance = NULL;
    SoundEffect_SEBG = (-1);
    SoundEffect_TAG = "SoundEffect";
    SoundEffect_CLIP_MAX = 256;
}

