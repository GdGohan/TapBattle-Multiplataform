/*
 * android_psp.h - Camada de compatibilidade Android -> PSP (C99)
 *
 * Cobre SOMENTE as APIs do Android usadas por java__1_.zip
 * (com.gdgohan.tapbattle.apk / TCBManajer).
 *
 * Convencao de nomes: Classe.metodo() do Java vira Classe_metodo() em C.
 *   Bitmap.createBitmap(w,h,cfg)  ->  Bitmap_createBitmap(w,h,cfg)
 *   canvas.drawRect(...)          ->  Canvas_drawRect(canvas,...)
 * Callbacks (Runnable, OnCompletionListener...) viram (funcao, void* user).
 */
#ifndef ANDROID_PSP_H
#define ANDROID_PSP_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t  jint;
typedef int64_t  jlong;
typedef float    jfloat;
typedef uint8_t  jbyte;   /* sem sinal por conveniencia */

/* Registra uma chamada a API sem equivalente no PSP (ver UNSUPPORTED.md). */
void ap_unsupported(const char *what);

/* ---- Hooks de plataforma (implementados em platform_psp.c / platform_host.c) ---- */
void     ap_plat_log(int level, const char *tag, const char *msg);
int64_t  ap_plat_ticks_ms(void);
void     ap_plat_sleep_ms(int ms);
int64_t  ap_plat_free_memory(void);   /* bytes livres (maior bloco) */
const char *ap_plat_game_root(void);           /* PSP: pasta do jogo (assets/, font.ttf, log.txt) */
void     ap_plat_set_game_root(const char *dir);
void     ap_plat_fatal(const char *msg);          /* PSP: mostra a mensagem, espera START e sai (nao retorna) */
int64_t  ap_plat_heap_used(void);     /* bytes em uso no heap do malloc (-1 se a plataforma nao informa) */
void     ap_plat_exit(void);          /* sai do jogo */
void     ap_plat_lock(void);      /* mutex global recursivo (Handler, Looper, atomicos, log) */
void     ap_plat_unlock(void);
/* Mutex recursivo exclusivo do mixer de audio (media.c). Separado do global para que a thread
 * de audio, de tempo real, nunca espere por log, Looper ou E/S feita por outras threads. */
void     ap_plat_audio_lock(void);
void     ap_plat_audio_unlock(void);
/* A plataforma tem tela de toque/mouse real? PSP: nao (o cursor do controle fica sempre ativo). */
bool     ap_plat_has_touch(void);
/* threads e semaforos (usados por android_concurrent) */
typedef void *ApThread; typedef void *ApSem;
ApThread ap_plat_thread_start(void (*fn)(void *), void *arg, int stackBytes);
void     ap_plat_thread_join(ApThread t);
uintptr_t ap_plat_thread_id(void);
ApSem    ap_plat_sem_create(int initial);
bool     ap_plat_sem_wait(ApSem s, int timeoutMs);      /* timeout<0: infinito; false = estourou */
void     ap_plat_sem_post(ApSem s);
void     ap_plat_sem_destroy(ApSem s);

/* Inicializacao/encerramento da plataforma (callbacks de saida do PSP, sceCtrl, audio). */
bool AndroidPSP_init(void);
void AndroidPSP_shutdown(void);

#include "android_core.h"
#include "android_graphics.h"
#include "android_view.h"
#include "android_media.h"
#include "android_gles.h"
#include "android_concurrent.h"
#include "android_animation.h"
#include "android_system.h"
#include "android_ui.h"

#ifdef __cplusplus
}
#endif
#endif
