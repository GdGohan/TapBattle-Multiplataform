/* Lado libctru do build 3ds-gpu: nao inclui nenhum cabecalho do jogo (nomes como Thread/Result colidem com a libctru). */
#include <3ds.h>
#include <citro3d.h>
#include <stdio.h>

void ctr_hw_init(void) { gfxInitDefault(); consoleInit(GFX_BOTTOM, NULL); osSetSpeedupEnable(true); }
int ctr_hw_running(void) { return aptMainLoop(); }
unsigned ctr_hw_poll(int *lx, int *ly, int *touching, int *tx, int *ty) {
  hidScanInput();
  u32 k = hidKeysHeld(); unsigned r = 0;
  if (k & KEY_A) r |= 1; if (k & KEY_B) r |= 2; if (k & KEY_X) r |= 4; if (k & KEY_Y) r |= 8;
  if (k & KEY_DUP) r |= 16; if (k & KEY_DDOWN) r |= 32; if (k & KEY_DLEFT) r |= 64; if (k & KEY_DRIGHT) r |= 128;
  if (k & KEY_L) r |= 256; if (k & KEY_R) r |= 512; if (k & KEY_START) r |= 1024; if (k & KEY_SELECT) r |= 2048;
  circlePosition cp; hidCircleRead(&cp); *lx = cp.dx; *ly = cp.dy;
  touchPosition tp; hidTouchRead(&tp); *touching = (k & KEY_TOUCH) != 0; *tx = tp.px; *ty = tp.py;
  return r;
}
void ctr_hw_fail_wait(void) { while (aptMainLoop()) { hidScanInput(); if (hidKeysDown() & KEY_START) break; gspWaitForVBlank(); } }
void ctr_hw_exit(void) { gfxExit(); }
