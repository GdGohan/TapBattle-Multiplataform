/* ui_overlay.c - camada de UI do Android (Dialog/AlertDialog/ProgressDialog/Toast/setContentView) por cima do jogo.
 * O jogo traduzido abre telas de View do Android (lobby/multiplayer, StoryMode, musica) e Toasts; o UiRoot as desenha num
 * Bitmap 480x272. Aqui esse bitmap vira uma textura e e desenhado em tela cheia DEPOIS do quadro do jogo, e a entrada
 * (toque, teclas, cursor do controle) vai para a UI enquanto houver algo aberto, sem chegar ao jogo.
 * Compartilhado por todas as plataformas (PSP, SDL, host de teste). */
#include <stdlib.h>
#include <string.h>
#include "android_psp.h"

static UiRoot *g_root;
static GLuint g_tex;
static bool g_ready;
static GLint aP, aT, uM, uU, uC;
static float g_mvp[16];

UiRoot *UiOverlay_root(void) {
  if (!g_root) { DisplayMetrics dm; Context_getDisplayMetrics(NULL, &dm); g_root = UiRoot_new(dm.widthPixels > 0 ? dm.widthPixels : 480, dm.heightPixels > 0 ? dm.heightPixels : 272); }
  return g_root;
}
void UiOverlay_resize(void) { if (!g_root) return; DisplayMetrics dm; Context_getDisplayMetrics(NULL, &dm); UiRoot_resize(g_root, dm.widthPixels, dm.heightPixels); }
bool UiOverlay_active(void) { return g_root && UiRoot_isActive(g_root); }

static bool (*g_back)(const KeyEvent *, void *); static void *g_backU;
void UiOverlay_setBackHandler(bool (*cb)(const KeyEvent *, void *), void *u) { g_back = cb; g_backU = u; }
bool UiOverlay_key(const KeyEvent *e) {
  if (!e || !UiOverlay_active()) return false;
  if (UiRoot_keysPass(g_root)) return false;                    /* dialogo NOT_FOCUSABLE (legenda do StoryMode): o jogo continua com as teclas */
  if (g_back && UiRoot_dialogCount(g_root) == 0 && g_back(e, g_backU)) return true;
  UiRoot_dispatchKey(g_root, e); return true;
}
bool UiOverlay_wheel(int dy) { return UiOverlay_active() && UiRoot_scrollWheel(g_root, dy); }
/* k = escala de render (framebuffer / 480): o toque chega em pixels do framebuffer. */
bool UiOverlay_touch(const MotionEvent *e, float k) {
  (void)k;                                                      /* a raiz da UI tem o tamanho do framebuffer: coordenadas diretas */
  static bool passing;
  if (!e || !UiOverlay_active()) { passing = false; return false; }
  if (e->action == MotionEvent_ACTION_DOWN) passing = UiRoot_touchPasses(g_root, e->x[0], e->y[0]);
  if (passing) { if (e->action == MotionEvent_ACTION_UP || e->action == MotionEvent_ACTION_CANCEL) passing = false; return false; }
  UiRoot_dispatchTouch(g_root, e); return true;
}

static void gl_setup(void) {
  GLuint vs = glCreateShader(GL_VERTEX_SHADER), fs = glCreateShader(GL_FRAGMENT_SHADER), pr = glCreateProgram();
  glAttachShader(pr, vs); glAttachShader(pr, fs); glLinkProgram(pr); glUseProgram(pr);
  aP = glGetAttribLocation(pr, "a_position"); aT = glGetAttribLocation(pr, "a_texCoord");
  uM = glGetUniformLocation(pr, "u_mvpMatrix"); uU = glGetUniformLocation(pr, "u_useTexture"); uC = glGetUniformLocation(pr, "u_glColor");
  glGenTextures(1, &g_tex); g_ready = true;
}

/* cx,cy: cursor em pixels do framebuffer (so desenhado se showCursor: controle sem toque). */
void UiOverlay_draw(float cx, float cy, float k, int fbw, int fbh, bool showCursor) {
  if (!UiOverlay_active()) return;
  if (!g_ready) gl_setup();
  if (k < 1.f) k = 1.f;
  UiRoot_setCursor(g_root, cx, cy, showCursor);
  const float rw = (float)UiRoot_getBitmap(g_root)->width, rh = (float)UiRoot_getBitmap(g_root)->height;
  const float pos[8] = { 0, 0, rw, 0, 0, rh, rw, rh }; static const float uv[8] = { 0, 0, 1, 0, 0, 1, 1, 1 };
  GLMatrix_orthoM(g_mvp, 0, 0, rw, rh, 0, -1, 1);
  bool upd = UiRoot_update(g_root);
  glBindTexture(GL_TEXTURE_2D, g_tex);
  if (upd) {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GLUtils_texImage2D(GL_TEXTURE_2D, 0, UiRoot_getBitmap(g_root), 0);
  }
  glViewport(0, 0, fbw, fbh); glDisable(GL_SCISSOR_TEST); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE);
  glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);            /* a textura sai com alfa pre-multiplicado */
  glEnable(GL_TEXTURE_2D);
  glUniformMatrix4fv(uM, 1, GL_FALSE, g_mvp); glUniform1f(uU, 1.f); glUniform4f(uC, 1, 1, 1, 1);
  glEnableVertexAttribArray(aP); glEnableVertexAttribArray(aT);
  glVertexAttribPointer(aP, 2, GL_FLOAT, GL_FALSE, 0, pos); glVertexAttribPointer(aT, 2, GL_FLOAT, GL_FALSE, 0, uv);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}
