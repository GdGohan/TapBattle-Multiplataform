#ifndef GAME_BOOT_H
#define GAME_BOOT_H
#include <stdbool.h>
/* Inicializa o jogo traduzido. root = pasta com assets/ e font.ttf (equivale a ms0:/PSP/GAME/TCB). */
bool TCB_boot(const char *root);
/* Um quadro: entrada (Input_poll), Looper, desenho. hasTouch: a plataforma tem mouse/toque real. */
void TCB_frame(bool hasTouch);
bool TCB_inBattle(void);            /* true se o slot 1 (fundo) e "back*": partida em andamento (3DS: tela de baixo so nos menus) */
void TCB_ui_frame(bool hasTouch);   /* quadro so de UI (dialogos), sem rodar o jogo */
extern void (*ap_sleep_hook)(void);   /* concurrent.c: chamado por Thread_sleep na thread principal */
<<<<<<< HEAD
=======
/* Mouse passando sem clicar: posiciona o cursor do controle. */
void TCB_pointer(float x, float y);
>>>>>>> deec5fe (commit)
/* Toque real (mouse/tela), em coordenadas 480x272. action = MotionEvent_ACTION_*. */
void TCB_touch(int action, float x, float y);
void TCB_touch_event(const void *me);   /* evento com varios ponteiros (multitoque) */
/* Troca a escala de render (1..4 x 480x272) com o jogo rodando: realoca o framebuffer e avisa o jogo (onSurfaceChanged). */
void TCB_resize(int scale);
void TCB_resize_wh(int w, int h);   /* tamanho logico livre (GPU, tela larga) */
#endif
