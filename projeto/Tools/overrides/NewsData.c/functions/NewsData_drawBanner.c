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
    NewsData_drawUpdate(NewsData_news, gw->gl, gw);
}
