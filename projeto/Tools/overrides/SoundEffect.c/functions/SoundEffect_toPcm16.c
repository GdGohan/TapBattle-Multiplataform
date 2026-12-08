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
