#ifndef XR_OPENXR_H
#define XR_OPENXR_H
#include <stdint.h>
#include <stdbool.h>
/* Quadro lado a lado (ABGR) para o visor; liga a sessao na primeira chamada. hasAlpha: pixels nao desenhados tem alfa 0 (passthrough). */
void tcb_xr_submit(const uint32_t *abgr, int w, int h, bool hasAlpha);
void tcb_xr_stop(void);
#endif
