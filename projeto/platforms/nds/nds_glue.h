#ifndef NDS_GLUE_H
#define NDS_GLUE_H
#include <stdbool.h>
#include <stdint.h>
#define NDS_VIEW_Y 23     /* barra preta em cima (tela do DS tem 192 px, o quadro 145) */
#define NDS_VIEW_H 145
void nds_video_init(void);
bool nds_fat_init(void);
bool nds_nitro_init(void);
bool nds_fat_has_data(void);
void nds_print(const char *s);
int  nds_running(void);
void nds_vblank(void);
unsigned nds_keys(int *touchState, int *tx, int *ty);
extern unsigned nds_last_ptr, nds_first_ptr;
unsigned nds_heap_start(void);
unsigned nds_heap_end(void);
int nds_probe_heap(int *largestKB);
int nds_probe_fat(void);
extern unsigned nds_big_sz[], nds_big_lr[]; extern int nds_big_n;
void nds_audio_init(int rate, void (*fill)(short *dst, int frames));
void nds_audio_update(void);
#endif
