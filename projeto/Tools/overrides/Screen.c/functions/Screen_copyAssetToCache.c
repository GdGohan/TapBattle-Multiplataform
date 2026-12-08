File * Screen_copyAssetToCache(Screen *self, const char * name) {
    File * out = File_new2(Context_getCacheDir(self->ctx), J2C_concat(J2C_concat("preview_", name), ".ogg"));
    if ((File_isFile(out) && (File_length(out) > 0))) {
        return out;
    }
    InputStream * volatile in = NULL;
    OutputStream * volatile os = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (in = AssetManager_openIS(Context_getAssets(self->ctx), J2C_concat(name, ".ogg")));
            (os = FileOutputStream_new(out));
            int8_t * buf = J2C_NEWARR(int8_t, (16 * 1024));
            int32_t volatile n;
            while (((n = InputStream_readArray(in, buf)) > 0)) {
                OutputStream_write(os, buf, 0, n);
            }
            File * j2c_return_2 = out;
            J2C_ex_pop(&j2c_tf1);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((os != NULL)) {
                OutputStream_close(os);
            }
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                File * j2c_return_3 = NULL;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((os != NULL)) {
                    OutputStream_close(os);
                }
                return j2c_return_3;
            } else {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((os != NULL)) {
                    OutputStream_close(os);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((os != NULL)) {
                OutputStream_close(os);
            }
        }
    }
}
