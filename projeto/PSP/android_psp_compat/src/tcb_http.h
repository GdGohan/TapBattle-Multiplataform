/* tcb_http.h - download por HTTP/HTTPS e o banner do menu (Config/news.ini). Nenhum cabecalho do jogo entra aqui. */
#ifndef TCB_HTTP_H
#define TCB_HTTP_H
#include <stddef.h>
#include <stdint.h>
void tcb_http_prepare(void);                              /* thread principal, antes do primeiro download */
/* Bloqueia: chame numa thread. Devolve os bytes (free) ou NULL: sem rede, erro HTTP ou port sem suporte. */
uint8_t *tcb_http_get(const char *url, size_t *len);

/* Download para arquivo (loja online): rode tcb_dl_run numa thread. So a thread principal grava, em tcb_dl_poll. */
typedef struct { char url[1024], path[512]; uint8_t *p; size_t n; int st; } TcbDl;
int tcb_http_available(void);
TcbDl *tcb_dl_new(const char *url, const char *path);
void tcb_dl_run(void *dl);
int tcb_dl_poll(TcbDl **dl);                              /* ver NetFile.netState */
void tcb_dl_drop(TcbDl **dl);

/* Banner: preencha ini/cache, rode tcb_news_run numa thread e espere done. px = imagem (PNG/JPG) ou NULL. */
typedef struct { char ini[512], cache[512]; uint8_t *px; size_t len; volatile int done; } TcbNews;
void tcb_news_run(void *news);
#endif
