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
    NewsData_drawUpdate(NewsData_news, gw->gl, gw);
}
