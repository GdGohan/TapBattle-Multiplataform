/* cam_none.c - portas sem camera (Switch, PS2, Dreamcast, testes no host): o menu nem mostra a opcao. As demais estao nos outros cam_*.c
 * (na Apple, cam_apple.m, que so entra quando o build define TCB_CAM_APPLE). */
#include "tcb_camera.h"
#if defined(__PSP__) || defined(__3DS__) || defined(_3DS) || defined(__vita__) || defined(__WIIU__) || defined(__EMSCRIPTEN__) || defined(__ANDROID__) || \
    defined(TCB_CAM_APPLE) || (defined(AP_SDL) && (defined(_WIN32) || defined(__linux__)))
#else
const TcbCamDriver *tcb_cam_driver(void) { return 0; }
#endif
