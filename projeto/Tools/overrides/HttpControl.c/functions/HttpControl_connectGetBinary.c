int8_t * HttpControl_connectGetBinary(const char * str) {
    FileInputStream * volatile fileInputStream;
    FileOutputStream * volatile fileOutputStream;
    FileInputStream * volatile fileInputStream2;
    FileOutputStream * volatile fileOutputStream2;
    FileInputStream * volatile fileInputStream3;
    int8_t * volatile bArr;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            HttpEntity * connect = HttpControl_connect(J2C_TODO("new de classe externa", "HttpGet"));
            if ((connect != NULL)) {
                {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                FileOutputStream * fileOutputStream3 = FileOutputStream_newAppend(File_new(J2C_concat(Context_getFilesDir(Utility_GetGlobalWork()->context), "/tmptmptmp.data")), false);
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_Exception, J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 2);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        j2c_virt_writeTo_1((void *)(connect), fileOutputStream3);
                        FileOutputStream_close(fileOutputStream3);
                        J2C_UNUSED(0);
                        Thread_sleep(5LL);
                        File * file = File_new(J2C_concat(Context_getFilesDir(Utility_GetGlobalWork()->context), "/tmptmptmp.data"));
                        if (File_exists(file)) {
                            {
                            (bArr = J2C_NEWARR(int8_t, ((int32_t)(File_length(file)))));
                            (fileInputStream3 = FileInputStream_new(file));
                            {
                                J2CExFrame j2c_tf3;
                                static const int32_t j2c_tc3[] = { J2C_EX_Exception, J2C_EX_Throwable };
                                J2C_ex_push(&j2c_tf3, j2c_tc3, 2);
                                if (setjmp(j2c_tf3.jb) == 0) {
                                    InputStream_readBuf(((InputStream *)(fileInputStream3)), bArr, 0, ((int32_t)(File_length(file))));
                                    J2C_ex_pop(&j2c_tf3);
                                } else {
                                    void *j2c_te3 = j2c_tf3.exc;
                                    if (J2C_ex_is(j2c_te3, J2C_EX_Exception)) {
                                        void * e = j2c_te3;
                                        (void)e;
                                        (fileInputStream2 = fileInputStream3);
                                        (fileOutputStream2 = NULL);
                                        if ((fileOutputStream2 != NULL)) {
                                            {
                                            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                                            FileOutputStream_close(fileOutputStream2);
                                            }
                                        }
                                        if ((fileInputStream2 != NULL)) {
                                            {
                                            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                                            FileInputStream_close(fileInputStream2);
                                            }
                                        }
                                        int8_t * j2c_return_4 = NULL;
                                        J2C_ex_pop(&j2c_tf2);
                                        J2C_ex_pop(&j2c_tf1);
                                        return j2c_return_4;
                                    } else if (J2C_ex_is(j2c_te3, J2C_EX_Throwable)) {
                                        void * th = j2c_te3;
                                        (void)th;
                                        (th = th);
                                        (fileInputStream = fileInputStream3);
                                        (fileOutputStream = NULL);
                                        if ((fileOutputStream != NULL)) {
                                            {
                                            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                                            FileOutputStream_close(fileOutputStream);
                                            }
                                        }
                                        if ((fileInputStream == NULL)) {
                                            {
                                            if (!J2C_throw((void *)(th))) { J2C_ex_pop(&j2c_tf2); J2C_ex_pop(&j2c_tf1); return (int8_t *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                                            }
                                        }
                                        {
                                            J2CExFrame j2c_tf5;
                                            static const int32_t j2c_tc5[] = { J2C_EX_Exception };
                                            J2C_ex_push(&j2c_tf5, j2c_tc5, 1);
                                            if (setjmp(j2c_tf5.jb) == 0) {
                                                FileInputStream_close(fileInputStream);
                                                if (!J2C_throw((void *)(th))) { J2C_ex_pop(&j2c_tf5); J2C_ex_pop(&j2c_tf2); J2C_ex_pop(&j2c_tf1); return (int8_t *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                                                J2C_ex_pop(&j2c_tf5);
                                            } else {
                                                void *j2c_te5 = j2c_tf5.exc;
                                                if (J2C_ex_is(j2c_te5, J2C_EX_Exception)) {
                                                    void * e5 = j2c_te5;
                                                    (void)e5;
                                                    if (!J2C_throw((void *)(th))) { J2C_ex_pop(&j2c_tf2); J2C_ex_pop(&j2c_tf1); return (int8_t *)0; }   /* ninguem captura: sai como o Java (sem o crash) */
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            }
                        } else {
                            {
                            (fileInputStream3 = NULL);
                            (bArr = NULL);
                            }
                        }
                        if ((fileInputStream3 == NULL)) {
                            {
                            int8_t * j2c_return_6 = bArr;
                            J2C_ex_pop(&j2c_tf2);
                            J2C_ex_pop(&j2c_tf1);
                            return j2c_return_6;
                            }
                        }
                        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                        FileInputStream_close(fileInputStream3);
                        int8_t * j2c_return_7 = bArr;
                        J2C_ex_pop(&j2c_tf2);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_7;
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                            void * e7 = j2c_te2;
                            (void)e7;
                            (fileInputStream2 = NULL);
                            (fileOutputStream2 = fileOutputStream3);
                        } else if (J2C_ex_is(j2c_te2, J2C_EX_Throwable)) {
                            void * th2 = j2c_te2;
                            (void)th2;
                            (fileInputStream = NULL);
                            (fileOutputStream = fileOutputStream3);
                        }
                    }
                }
                }
            }
            int8_t * j2c_return_8 = NULL;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_8;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e10 = j2c_te1;
                (void)e10;
                Log_e("HttpControl", J2C_concat("connectGet error:", J2C_ex_toString(e10)));
                return NULL;
            }
        }
    }
}
