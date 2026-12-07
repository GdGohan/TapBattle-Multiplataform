/* j2c v4: HttpControl */
#include "j2c_all.h"

const char * HttpControl_CONTENT_TYPE;
const char * HttpControl_RES_STR_CODE;
const char * HttpControl__user_agent;
int32_t HttpControl__conn_timeout_time;
int32_t HttpControl__so_timeout_time;
void HttpControl___init(HttpControl *self) {
    if (!self) return;
}

HttpControl *HttpControl_new(void) {
    HttpControl *self = (HttpControl *)J2C_OBJECT_CALLOC(1, sizeof(HttpControl));
    if (!self) return NULL;
    self->__cls = HttpControl_CLSID;
    HttpControl___init(self);
    return self;
}

/* parcial: 11 TODO */
HttpEntity * HttpControl_connect(HttpUriRequest * httpUriRequest) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    DefaultHttpClient * defaultHttpClient = J2C_TODO("new de classe externa", "DefaultHttpClient");
    HttpParams * params = J2C_TODO("metodo de objeto externo", "DefaultHttpClient.getParams");
    if ((HttpControl__user_agent != NULL)) {
        {
        J2C_TODO("metodo de objeto externo", "HttpParams.setParameter");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "setConnectionTimeout");
    J2C_TODO("metodo de objeto sem tipo", "setSoTimeout");
    HttpResponse * execute = J2C_TODO("metodo de objeto externo", "DefaultHttpClient.execute");
    int32_t statusCode = J2C_TODO("metodo de objeto sem tipo", "getStatusCode");
    if ((statusCode == 200)) {
        {
        return J2C_TODO("metodo de objeto externo", "HttpResponse.getEntity");
        }
    }
    Log_e("HttpControl", J2C_concat("connect status error:", Str_valueOfI((int32_t)(statusCode))));
    return NULL;
}

/* parcial: 17 TODO */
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
                FileOutputStream * fileOutputStream3 = FileOutputStream_newAppend(File_new(J2C_concat(Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "getFilesDir"))), "/tmptmptmp.data")), false);
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_Exception, J2C_EX_Throwable };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 2);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        j2c_virt_writeTo_1((void *)(connect), fileOutputStream3);
                        FileOutputStream_close(fileOutputStream3);
                        J2C_UNUSED(0);
                        Thread_sleep(5LL);
                        File * file = File_new(J2C_concat(Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "getFilesDir"))), "/tmptmptmp.data"));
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

/* parcial: 6 TODO */
const char * HttpControl_connectPost(const char * str, const char * str2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            HttpPost * httpPost = J2C_TODO("new de classe externa", "HttpPost");
            J2C_TODO("metodo de objeto externo", "HttpPost.setEntity");
            J2C_TODO("metodo de objeto externo", "HttpPost.setHeader");
            HttpEntity * connect = HttpControl_connect(httpPost);
            if ((connect != NULL)) {
                {
                const char * j2c_return_2 = J2C_TODO("metodo de objeto sem tipo", "toString");
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            const char * j2c_return_3 = NULL;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e("HttpControl", J2C_concat("connectPost error:", J2C_ex_toString(e)));
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
const char * HttpControl_setUserAgent(const char * str, const char * str2, const char * str3, const char * str4, const char * str5) {
    if ((str5 == NULL)) {
        {
        (str5 = "");
        }
    }
    (HttpControl__user_agent = J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("", str), "/"), str2), " (Revision "), str3), "; "), str4), "; ID "), str5), ")")));
    return HttpControl__user_agent;
}

void HttpControl__clinit(void) {
    HttpControl_CONTENT_TYPE = "application/json";
    HttpControl_RES_STR_CODE = "UTF-8";
    HttpControl__user_agent = NULL;
    HttpControl__conn_timeout_time = 5000;
    HttpControl__so_timeout_time = 20000;
}

