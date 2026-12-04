/* j2c v4: NewsData */
#include "j2c_all.h"
<<<<<<< HEAD
#include "ap_prof.h"
=======
#include "tcb_http.h"
>>>>>>> deec5fe (commit)

NewsData * NewsData_news;
bool NewsData_draw;
SimpleDateFormat * NewsData_FORMAT;
void NewsData___init(NewsData *self, const char * raw) {
    if (!self) return;
    (self->imageUrl = J2C_strkeep(((raw != NULL) ? Str_trim(raw) : "")));
}

NewsData *NewsData_new(const char * raw) {
    NewsData *self = (NewsData *)J2C_OBJECT_CALLOC(1, sizeof(NewsData));
    if (!self) return NULL;
    self->__cls = NewsData_CLSID;
    self->dl_url = "";
    self->end = "";
    self->start = "";
    self->web_url = "";
    NewsData___init(self, raw);
    return self;
}

/* completo: 0 TODO */
void NewsData_createNews(void) {
    File * ini = AndroidData_getFile(Utility_activ, "Config/news.ini");
    (NewsData_news = NewsData_load(ini));
    if (((NewsData_news != NULL) && NewsData_isValid(NewsData_news))) {
        {
        NewsData_loadUpdateTexture(NewsData_news, Utility_GetGlobalWork()->gl, NewsData_news);
        }
    }
}

<<<<<<< HEAD
void NewsData_drawBanner(GlobalWork * gw) {
    if ((NewsData_news == NULL)) {
        /* Java chamava createNews() a cada quadro, mas la a falha era instantanea (excecao de rede). No port a tentativa
         * reabre Config/news.ini e custou ~289 ms POR QUADRO no PSP (medido), derrubando o menu a 3 fps. Sem noticias,
         * tenta de novo so a cada NEWS_RETRY_FRAMES quadros; com noticias o comportamento e o mesmo do Java. */
        static int32_t s_cooldown = 0;
        if (s_cooldown > 0) {
            s_cooldown--;
        } else {
            uint64_t t0 = ap_prof_now_us();
            NewsData_createNews();
            Log_ef("news", "createNews: %s em %.1f ms", NewsData_news ? "ok" : "sem noticias (offline/sem news.ini)", (ap_prof_now_us() - t0) / 1000.0);
            if (NewsData_news == NULL) s_cooldown = 18000;   /* ~5 min a 60 fps */
        }
    }
    if (((NewsData_news != NULL) && (NewsData_news->updateTexture != NULL))) {
        if (((NewsData_news->updateTexture->tex[0] == 0) && NewsData_news->imgReady)) {
            {
            NewsData_loadUpdateTexture(NewsData_news, Utility_GetGlobalWork()->gl, NewsData_news);
            (NewsData_news->created = false);
            }
        }
    }
=======
/* Banner do menu: o Java baixava dentro do quadro (a rede travaria o jogo). Aqui uma thread le Config/news.ini e baixa a imagem (src/tcb_http.c).
 * Sem noticias, tenta de novo a cada ~5 min. */
void NewsData_drawBanner(GlobalWork * gw) {
    static TcbNews *s_job, *s_img; static int32_t s_wait;
    if (NewsData_news == NULL) {
        if (s_img == NULL && s_job == NULL) {
            if (s_wait > 0) { s_wait--; return; }
            s_job = (TcbNews *)calloc(1, sizeof *s_job);
            if (s_job == NULL) return;
            snprintf(s_job->ini, sizeof s_job->ini, "%s", File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/news.ini")));
            snprintf(s_job->cache, sizeof s_job->cache, "%s", File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/news.png")));
            tcb_http_prepare();
            Thread_start(Thread_new((Task)tcb_news_run, s_job));
        }
        if (s_job != NULL) {
            if (!s_job->done) return;
            Log_ef("news", "banner: %d bytes", (int)s_job->len);
            if (s_job->px == NULL) { free(s_job); s_job = NULL; s_wait = 18000; return; }
            s_img = s_job; s_job = NULL;
        }
        NewsData * n = NewsData_new("news");               /* news volta a NULL quando a tela e recriada: reusa os bytes baixados */
        n->img = J2C_NEWARR(int8_t, s_img->len);
        memcpy(n->img, s_img->px, s_img->len);
        n->updateTexture = AndroidGLTexture_new__1();
        n->imgReady = true;
        NewsData_news = n;
    }
    if (NewsData_news->updateTexture->tex[0] == 0) NewsData_news->created = false;
>>>>>>> deec5fe (commit)
    NewsData_drawUpdate(NewsData_news, gw->gl, gw);
}

/* parcial: 1 TODO */
Date * NewsData_parseDate(NewsData *self, const char * v) {
    if (((v == NULL) || (Str_len(v) == 0))) {
        return NULL;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Date * j2c_return_2 = J2C_TODO("API externa sem esse metodo", "SimpleDateFormat.parse");
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
bool NewsData_isValid(NewsData *self) {
    return (Str_len(self->imageUrl) > 0);
}

/* completo: 0 TODO */
const char * NewsData_getImageUrl(NewsData *self) {
    return self->imageUrl;
}

/* completo: 0 TODO */
void NewsData_loadUpdateTexture(NewsData *self, GL10 * gl, NewsData * data) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->updateTexture = AndroidGLTexture_new__1());
            Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(NewsData_anon1_new(self, data))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                (self->updateTexture = NULL);
            }
        }
    }
}

void NewsData_drawUpdate(NewsData *self, GL10 * gl, GlobalWork * gw) {
    if (self == NULL) return;   /* PSP offline: NewsData_createNews nao cria o objeto */
    if ((((!self->imgReady) || (self->updateTexture == NULL)) || (self->img == NULL))) {
        {
        return;
        }
    }
    if ((!self->created)) {
        {
        AndroidGLTexture_loadTexture__4(self->updateTexture, gl, self->img, 0, J2C_ALEN(self->img), false);
        (self->created = true);
        }
    }
    int32_t w = AndroidGLTexture_GetWidth(self->updateTexture);
    int32_t h = AndroidGLTexture_GetHeight(self->updateTexture);
    int32_t x = (gw->iScreenDrawOffsetX - (w - 480));
    int32_t y = (gw->iScreenDrawOffsetY - (h - gw->iScreenScalHeight));
    float * __coord = J2C_NEWARR(float, 12);
    int32_t * __vertex = J2C_NEWARR(int32_t, 12);
    (__coord[0] = 0);
    (__coord[1] = 0);
    (__coord[2] = 0);
    (__coord[3] = 1);
    (__coord[4] = 1);
    (__coord[5] = 1);
    (__coord[8] = 1);
    (__coord[9] = 0);
    (__vertex[0] = x);
    (__vertex[1] = (-y));
    (__vertex[2] = x);
    (__vertex[3] = (-(y + h)));
    (__vertex[4] = (x + w));
    (__vertex[5] = (-(y + h)));
    (__vertex[8] = (x + w));
    (__vertex[9] = (-y));
<<<<<<< HEAD
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 2);
    Graphics2D_setColor(Graphics2D_getInstance(), gl, 255, 255, 255, 255);
    Graphics2D_drawTexture__2(Graphics2D_getInstance(), gl, AndroidGLTexture_GetImage(self->updateTexture), __vertex, __coord);
=======
    Graphics2D_clearMatrix(Graphics2D_getInstance(), gl);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 0);
    Graphics2D_setColorGl(Graphics2D_getInstance(), gl, 255, 255, 255, 255);
    Graphics2D_drawTexture__2(Graphics2D_getInstance(), gl, AndroidGLTexture_GetImage(self->updateTexture), __vertex, __coord);
    J2C_arrfree(__vertex); J2C_arrfree(__coord);   /* Java deixava para o GC */
>>>>>>> deec5fe (commit)
    Graphics2D_clearMatrix(Graphics2D_getInstance(), gl);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl, 0);
}

/* completo: 0 TODO */
void NewsData_start(void) {
    (NewsData_draw = true);
}

/* completo: 0 TODO */
void NewsData_stop(void) {
    (NewsData_draw = false);
}

/* completo: 0 TODO */
NewsData * NewsData_load(File * iniFile) {
    const char * remoteIniUrl = NewsData_readFirstValue__0(iniFile);
    if (((remoteIniUrl == NULL) || (Str_len(remoteIniUrl) == 0))) {
        return NULL;
    }
    const char * remoteIni = NewsData_readTextFromUrl(remoteIniUrl);
    if ((remoteIni == NULL)) {
        return NULL;
    }
    const char * imageUrl = NewsData_readFirstValue__1(remoteIni);
    if (((imageUrl == NULL) || (Str_len(imageUrl) == 0))) {
        return NULL;
    }
    NewsData * data = NewsData_new(imageUrl);
    return (NewsData_isValid(data) ? data : NULL);
}

/* completo: 0 TODO */
const char * NewsData_readFirstValue__0(File * file) {
    BufferedReader * volatile br = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (br = BufferedReader_newFileReader(FileReader_new(file)));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if ((((Str_len(line) == 0) || Str_startsWith(line, "#")) || Str_startsWith(line, ";"))) {
                    continue;
                }
                const char * j2c_return_2 = line;
                J2C_ex_pop(&j2c_tf1);
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((br != NULL)) {
                    BufferedReader_close(br);
                }
                return j2c_return_2;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                const char * j2c_return_3 = NULL;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((br != NULL)) {
                    BufferedReader_close(br);
                }
                return j2c_return_3;
            } else {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((br != NULL)) {
                    BufferedReader_close(br);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((br != NULL)) {
                BufferedReader_close(br);
            }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
const char * NewsData_readFirstValue__1(const char * content) {
    if ((content == NULL)) {
        return NULL;
    }
    const char * * lines = Str_split(content, "\\r?\\n");
    for (int32_t i = 0; (i < J2C_ALEN(lines)); (i++)) {
        {
        const char * line = Str_trim(lines[i]);
        if ((((Str_len(line) == 0) || Str_startsWith(line, "#")) || Str_startsWith(line, ";"))) {
            continue;
        }
        return line;
        }
    }
    return NULL;
}

/* parcial: 12 TODO */
const char * NewsData_readTextFromUrl(const char * urlStr) {
    HttpURLConnection * volatile con = NULL;
    InputStream * volatile is = NULL;
    ByteArrayOutputStream * volatile bos = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            URL * url = J2C_TODO("new de classe externa", "URL");
            (con = ((HttpURLConnection *)(J2C_TODO("metodo de objeto externo", "URL.openConnection"))));
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setConnectTimeout");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setReadTimeout");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setRequestMethod");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setDoInput");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.connect");
            if ((J2C_TODO("metodo de objeto externo", "HttpURLConnection.getResponseCode") != J2C_TODO("campo de objeto sem tipo", "HTTP_OK"))) {
                const char * j2c_return_2 = NULL;
                J2C_ex_pop(&j2c_tf1);
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((is != NULL)) {
                    InputStream_close(is);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((bos != NULL)) {
                    ByteArrayOutputStream_close(bos);
                }
                if ((con != NULL)) {
                    j2c_virt_disconnect_0((void *)(con));
                }
                return j2c_return_2;
            }
            (is = J2C_TODO("metodo de objeto externo", "HttpURLConnection.getInputStream"));
            (bos = ByteArrayOutputStream_new());
            int8_t * buffer = J2C_NEWARR(int8_t, 2048);
            int32_t volatile count;
            while (((count = InputStream_readArray(is, buffer)) != (-1))) {
                ByteArrayOutputStream_write(bos, buffer, 0, count);
            }
            const char * j2c_return_3 = J2C_TODO("new de classe externa", "String");
            J2C_ex_pop(&j2c_tf1);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((is != NULL)) {
                InputStream_close(is);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((bos != NULL)) {
                ByteArrayOutputStream_close(bos);
            }
            if ((con != NULL)) {
                j2c_virt_disconnect_0((void *)(con));
            }
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                const char * j2c_return_4 = NULL;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((is != NULL)) {
                    InputStream_close(is);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((bos != NULL)) {
                    ByteArrayOutputStream_close(bos);
                }
                if ((con != NULL)) {
                    j2c_virt_disconnect_0((void *)(con));
                }
                return j2c_return_4;
            } else {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((is != NULL)) {
                    InputStream_close(is);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((bos != NULL)) {
                    ByteArrayOutputStream_close(bos);
                }
                if ((con != NULL)) {
                    j2c_virt_disconnect_0((void *)(con));
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((is != NULL)) {
                InputStream_close(is);
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((bos != NULL)) {
                ByteArrayOutputStream_close(bos);
            }
            if ((con != NULL)) {
                j2c_virt_disconnect_0((void *)(con));
            }
        }
    }
}

/* parcial: 9 TODO */
bool NewsData_checkDate(NewsData *self, int32_t i) {
    const char * volatile str = "";
    const char * volatile str2 = "";
    const char * volatile str3 = "";
    if (((Str_len(self->start) == 0) || Str_startsWith(self->start, "0"))) {
        {
        return true;
        }
    }
    Date * date = J2C_TODO("new de classe externa", "Date");
    SimpleDateFormat * simpleDateFormat = ((i == 0) ? SimpleDateFormat_newLocale("yyyy/MM/dd", J2C_TODO("campo de objeto sem tipo", "JAPANESE")) : SimpleDateFormat_newLocale("yyyy/MM/dd", J2C_TODO("campo de objeto sem tipo", "JAPANESE")));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (str = SimpleDateFormat_format(simpleDateFormat, date));
            (str2 = SimpleDateFormat_format(simpleDateFormat, J2C_TODO("metodo de objeto sem tipo", "parse")));
            if ((Str_len(self->end) > 1)) {
                {
                (str3 = SimpleDateFormat_format(simpleDateFormat, J2C_TODO("metodo de objeto sem tipo", "parse")));
                }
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
    if ((Str_compareTo(str, str2) < 0)) {
        {
        return false;
        }
    }
    return ((Str_len(str3) <= 1) || (Str_compareTo(str, str3) <= 0));
}

/* completo: 0 TODO */
const char * NewsData_getDataURL(NewsData *self) {
    return self->dl_url;
}

/* completo: 0 TODO */
const char * NewsData_getWebURL(NewsData *self) {
    return self->web_url;
}

/* parcial: 7 TODO */
int8_t * NewsData_readDataFromUrl(NewsData *self, const char * urlStr) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            URL * url = J2C_TODO("new de classe externa", "URL");
            HttpURLConnection * con = ((HttpURLConnection *)(J2C_TODO("metodo de objeto externo", "URL.openConnection")));
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setConnectTimeout");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setReadTimeout");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.setDoInput");
            J2C_TODO("metodo de objeto externo", "HttpURLConnection.connect");
            InputStream * is = J2C_TODO("metodo de objeto externo", "HttpURLConnection.getInputStream");
            ByteArrayOutputStream * bos = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, 4096);
            int32_t volatile r;
            while (((r = InputStream_readArray(is, buf)) != (-1))) {
                {
                ByteArrayOutputStream_write(bos, buf, 0, r);
                }
            }
            InputStream_close(is);
            j2c_virt_disconnect_0((void *)(con));
            int8_t * j2c_return_2 = ByteArrayOutputStream_toByteArray(bos);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

void NewsData__clinit(void) {
    NewsData_FORMAT = SimpleDateFormat_newLocale("yyyy/MM/dd", J2C_TODO("campo de objeto sem tipo", "JAPAN"));
}

