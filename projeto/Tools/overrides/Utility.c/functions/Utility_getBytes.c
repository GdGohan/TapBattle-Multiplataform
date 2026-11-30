int8_t * Utility_getBytes(InputStream * inputStream) {
    if (inputStream == NULL) return NULL;   /* entrada ausente (Java: excecao -> null) */
    if (Utility_bo == NULL) Utility_bo = ByteArrayOutputStream_new();   /* robustez: sem depender do clinit */
    if (Utility_arr == NULL) Utility_arr = J2C_NEWARR(int8_t, 1024);
    /* PSP: arquivo comum -> le direto num array do tamanho exato. O caminho Java (buffer global que
     * dobra de tamanho + copia final) usava ~4x o tamanho do arquivo em pico e esgotava a RAM da PSP
     * ao carregar .pac de 2 MB (malloc NULL -> escrita em NULL+offset). */
    if (inputStream->fd < 0 && inputStream->fp != NULL) {
        FILE *fp = inputStream->fp;
        long cur = ftell(fp);
        if (cur >= 0 && fseek(fp, 0, SEEK_END) == 0) {
            long end = ftell(fp);
            fseek(fp, cur, SEEK_SET);
            if (end >= cur) {
                int32_t n = (int32_t)(end - cur);
                int8_t *out = J2C_NEWARR(int8_t, n);
                if (out == NULL) { Log_ef("Utility", "getBytes: sem memoria para %d bytes", n); InputStream_close(inputStream); return NULL; }
                size_t got = n > 0 ? fread(out, 1, (size_t)n, fp) : 0;
                InputStream_close(inputStream);
                if ((int32_t)got != n) { Log_ef("Utility", "getBytes: lidos %d de %d bytes", (int)got, n); ((J2CArrHdr *)out)[-1].len = got; }
                return out;
            }
        }
    }
    ByteArrayOutputStream_reset(Utility_bo);
    while (true) {
        {
        int32_t read = InputStream_readArray(inputStream, Utility_arr);
        (Utility_ac = read);
        if ((read == (-1))) {
            {
            InputStream_close(inputStream);
            int8_t *res = ByteArrayOutputStream_toByteArray(Utility_bo);
            /* nao manter um buffer global grande vivo entre leituras */
            if (Utility_bo->cap > (256 << 10)) { free(Utility_bo->buf); Utility_bo->buf = (uint8_t *)calloc(1, 256); Utility_bo->cap = 256; Utility_bo->n = 0; }
            return res;
            }
        }
        ByteArrayOutputStream_write(Utility_bo, Utility_arr, 0, Utility_ac);
        }
    }
}
