#ifndef TCB_VIDEO_TEX_H
#define TCB_VIDEO_TEX_H
/* Video como textura animada (mp4/webm dentro de um .pac): sem som, em laco, com a transparencia do WebM.
 * Compilado com -DTCB_FFMPEG; sem ele, tcb_vtex_supported() e false e a textura e ignorada. */
#include <stdint.h>
#include <stdbool.h>
typedef struct TcbVTex TcbVTex;
bool tcb_vtex_supported(void);
TcbVTex *tcb_vtex_open(const void *data, int len);                       /* copia os dados */
/* Quadro que deve estar na tela agora (ARGB, alfa nao pre-multiplicado), ou NULL se nao mudou. used = false congela o relogio. */
const uint32_t *tcb_vtex_frame(TcbVTex *v, bool used, int *w, int *h);
void tcb_vtex_pause(TcbVTex *v, bool paused);
void tcb_vtex_close(TcbVTex *v);
#endif
