#ifndef TCB_CAMERA_H
#define TCB_CAMERA_H
/* Camera do aparelho no lugar do cenario da luta + opcoes de VR (ver tcb_camera.c). */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* ---- driver de captura: um por plataforma (cam_*.c). Nenhuma funcao pode bloquear a thread do jogo. ---- */
typedef struct {
  const char *name;
  bool (*open)(bool front);                        /* pede a camera (a permissao pode chegar depois); false = nao ha camera */
  void (*close)(void);
  void (*poll)(void);                              /* 1x por quadro com a camera aberta; NULL = o driver tem thread propria */
  int  (*sides)(void);                             /* cameras que existem: 1 = traseira, 2 = frontal (soma); NULL = nao da para saber, oferece as duas */
} TcbCamDriver;
const TcbCamDriver *tcb_cam_driver(void);          /* NULL = porta sem camera */

/* ---- entrega de quadros (pode ser chamada de outra thread) ---- */
enum { CAM_FMT_RGBA, CAM_FMT_BGRA, CAM_FMT_RGB565, CAM_FMT_YUYV, CAM_FMT_UYVY, CAM_FMT_NV12, CAM_FMT_NV21 };
/* data/stride = plano principal; uv/uvStride = plano de cor do NV12/NV21. rot = 0/90/180/270 (horario) para a imagem ficar em pe;
 * mirror = espelha na horizontal. stride negativo = linhas de baixo para cima. */
void tcb_cam_push(int fmt, const uint8_t *data, int stride, const uint8_t *uv, int uvStride, int w, int h, int rot, bool mirror);

/* ---- opcoes (Config/CameraVR.ini; tela "Modos de Jogo") ---- */
int  tcb_camera_mode(void);                        /* -1 = sem camera neste port; 0 desligada, 1 traseira, 2 frontal */
int  tcb_camera_mode_raw(void);                    /* o valor escolhido, sem carregar nada (outras threads) */
void tcb_camera_next(void);
int  tcb_vr_mode(void);                            /* -1 = este port nao tem; 0 desligado, 1 oculos de celular, 2 lado a lado (TV 3D), 3 OpenXR */
void tcb_vr_next(void);
int  tcb_vr_boot(const char *root);                 /* le as opcoes antes de o jogo existir (escolha do renderizador); devolve tcb_vr_mode */
void tcb_vr_allow(bool sideBySide);                /* ports que sabem dividir a tela (sdl_main.c) */

/* "Arena no mundo" (Anchor=off|medium|large): a arena e maior que a tela e o giroscopio escolhe a parte que se ve. */
int  tcb_anchor_mode(void);                        /* -1 = aparelho sem giroscopio nem visor; 0 desligada, 1 media, 2 grande */
void tcb_anchor_next(void);
float tcb_anchor_zoom(void);                       /* 1 = desligada */
bool tcb_anchor_world(int prio);                   /* o objeto desta prioridade faz parte da arena (so durante a luta) */
void tcb_anchor_allow(bool available);             /* ha giroscopio (sdl_main.c) */
void tcb_anchor_rotate(float yaw, float pitch);    /* giro desde o quadro anterior, em radianos: + = vista para a esquerda / para cima */

/* ---- laco do jogo ---- */
bool tcb_camera_covers(int prio, int acttype, int flags);   /* true = objeto do cenario coberto pela camera (nao desenhar) */
void tcb_camera_frame(void);                       /* fim do quadro: carrega opcoes, abre/fecha a camera */

/* OpenXR (xr_openxr.c): passthrough do proprio visor no lugar da camera */
bool tcb_xr_available(void);
bool tcb_xr_passthrough(void);
#endif
