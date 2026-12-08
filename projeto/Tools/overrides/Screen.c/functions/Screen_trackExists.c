bool Screen_trackExists(Screen *self, const char * name) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (AndroidData_assets) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                InputStream * in = AssetManager_openIS(Context_getAssets(self->ctx), J2C_concat(name, ".ogg"));
                InputStream_close(in);
                bool j2c_return_2 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        }
    }
    return File_isFile(AndroidData_getFile(self->ctx, J2C_concat(name, ".ogg")));
}
