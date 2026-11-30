/* demo_main.c — SMOKE TEST para PSP (so compila com psp-gcc). Mostra o toolkit de UI (android_ui.h) na tela,
 * lido pelo sceCtrl (D-pad/analogico/X/O) e desenhado via GLES->sceGu. NAO e o jogo.
 * Estado: ESCRITO; nunca compilado com psp-gcc nem executado no PSP/PPSSPP (ver DOCUMENTATION/CHECKPOINT.md).
 * Sua finalidade: fazer o CI (GitHub Actions + PSPDEV) apontar erros reais de compilacao/link das camadas gles_psp.c e platform_psp.c. */
#ifdef __PSP__
#include <pspkernel.h>
#include <stdlib.h>
#include "android_psp.h"

PSP_MODULE_INFO("AndroidPSP_Demo", PSP_MODULE_USER, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-2048);

static UiRoot *g_ui; static View *g_label; static int g_count;
static void on_click(View *v, void *u) { (void)v; (void)u; char b[48]; snprintf(b, sizeof b, "Cliques: %d", ++g_count); TextView_setText(g_label, b); }
static void on_key(const KeyEvent *e, void *u) { (void)u; UiRoot_dispatchKey(g_ui, e); }
static void on_touch(const MotionEvent *e, void *u) { (void)u; UiRoot_dispatchTouch(g_ui, e); }

static View *build_ui(void) {
  View *root = LinearLayout_new(LinearLayout_VERTICAL); View_setPadding(root, 10, 8, 10, 8); View_setBackgroundColor(root, 0xFF14203Cu);
  View *title = TextView_new("AndroidToPSP - smoke test"); TextView_setTextSize(title, 20); TextView_setTextColor(title, Color_WHITE); ViewGroup_addView(root, title, NULL);
  g_label = TextView_new("Cliques: 0"); TextView_setTextColor(g_label, 0xFFDDDDDDu); ViewGroup_addView(root, g_label, NULL);
  View *b = Button_new("Clique em mim (X)"); View_setOnClickListener(b, on_click, NULL); LayoutParams bl = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&bl, 0, 8, 0, 0); ViewGroup_addView(root, b, &bl);
  View *sb = SeekBar_new(); LayoutParams sl = LayoutParams_make(LP_MATCH_PARENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&sl, 0, 8, 0, 0); ViewGroup_addView(root, sb, &sl);
  View *ed = EditText_new(); EditText_setHint(ed, "Toque aqui: abre o teclado do PSP"); TextView_setTextColor(ed, Color_WHITE); ViewGroup_addView(root, ed, &sl);
  return root;
}

int main(void) {
  AndroidPSP_init();
  Display_configure(480, 272, 1.0f);
  if (!GLES_init(480, 272)) { Log_e("demo", "GLES_init falhou"); sceKernelExitGame(); return 1; }
  g_ui = UiRoot_new(480, 272); UiRoot_setContentView(g_ui, build_ui());
  InputDispatcher in; Input_init(&in, 480, 272); in.touchEmulation = true; in.onKey = on_key; in.onTouch = on_touch;

  /* "shader" emulado: nomes reconhecidos por glGetUniformLocation/glGetAttribLocation (ver android_gles.h) */
  GLuint vs = glCreateShader(GL_VERTEX_SHADER), fs = glCreateShader(GL_FRAGMENT_SHADER), pr = glCreateProgram();
  glAttachShader(pr, vs); glAttachShader(pr, fs); glLinkProgram(pr); glUseProgram(pr);
  GLint aP = glGetAttribLocation(pr, "a_position"), aT = glGetAttribLocation(pr, "a_texCoord"), uM = glGetUniformLocation(pr, "u_mvpMatrix"),
        uU = glGetUniformLocation(pr, "u_useTexture"), uC = glGetUniformLocation(pr, "u_glColor");
  static const float pos[8] = { 0, 0, 480, 0, 0, 272, 480, 272 }, uv[8] = { 0, 0, 1, 0, 0, 1, 1, 1 }; float mvp[16];
  GLMatrix_orthoM(mvp, 0, 0, 480, 272, 0, -1, 1);
  GLuint tex; glGenTextures(1, &tex);

#ifdef DEMO_TILE
#ifndef DEMO_TW
#define DEMO_TW 960
#endif
  /* Teste visual de textura 960x324 (tiles): barras de cor + grade a cada 64 px
   * + marcas em x=508..512 e x=1020 (fronteira de tile). Se houver costura, aparece. */
  {
    enum { TW = DEMO_TW, TH = 324 };
    uint32_t *img = malloc((size_t)TW * TH * 4);
    for (int y = 0; y < TH; y++) for (int x = 0; x < TW; x++) {
      uint32_t c = 0xFF000000u | ((uint32_t)(x * 255 / TW) << 16) | ((uint32_t)(y * 255 / TH) << 8) | 0x40u;
      if ((x % 64) == 0 || (y % 64) == 0) c = 0xFFFFFFFFu;
      if (x >= 508 && x <= 512) c = 0xFF00FF00u;   /* costura do tile 0 */
      if (x >= 1018 && x <= 1022) c = 0xFFFF00FFu;
      img[(size_t)y * TW + x] = c;
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, TW, TH, 0, GL_RGBA, GL_UNSIGNED_BYTE, img);
    free(img);
#ifndef DEMO_QX
#define DEMO_QX 0
#define DEMO_QY 0
#define DEMO_QW 480
#define DEMO_QH 162
#endif
    /* quad em coordenadas de tela; DEMO_Q* deixam parte dele fora da tela (480x272) */
    const float qx = DEMO_QX, qy = DEMO_QY, qw = DEMO_QW, qh = DEMO_QH;
    const float tpos[8] = { qx, qy, qx + qw, qy, qx, qy + qh, qx + qw, qy + qh };
    for (int f = 0; f < 100000; f++) {
      Input_poll(&in); Looper_loopOnce();
      GLES_beginFrame();
      glClearColor(0.f, 0.f, 0.f, 1.f); glClear(GL_COLOR_BUFFER_BIT); glViewport(0, 0, 480, 272);
      glBindTexture(GL_TEXTURE_2D, tex); glUniformMatrix4fv(uM, 1, GL_FALSE, mvp); glUniform1f(uU, 1.f); glUniform4f(uC, 1, 1, 1, 1);
      glEnableVertexAttribArray(aP); glEnableVertexAttribArray(aT);
      glVertexAttribPointer(aP, 2, GL_FLOAT, GL_FALSE, 0, tpos); glVertexAttribPointer(aT, 2, GL_FLOAT, GL_FALSE, 0, uv);
      glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
      GLES_endFrame();
    }
    return 0;
  }
#endif
  for (;;) {
    Input_poll(&in); Looper_loopOnce();
    UiRoot_setCursor(g_ui, in.cx, in.cy, true);
    if (UiRoot_update(g_ui)) { glBindTexture(GL_TEXTURE_2D, tex); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); GLUtils_texImage2D(GL_TEXTURE_2D, 0, UiRoot_getBitmap(g_ui), 0); }
    GLES_beginFrame();
    glClearColor(0.05f, 0.05f, 0.1f, 1.f); glClear(GL_COLOR_BUFFER_BIT); glViewport(0, 0, 480, 272);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, tex); glUniformMatrix4fv(uM, 1, GL_FALSE, mvp); glUniform1f(uU, 1.f); glUniform4f(uC, 1, 1, 1, 1);
    glEnableVertexAttribArray(aP); glEnableVertexAttribArray(aT); glVertexAttribPointer(aP, 2, GL_FLOAT, GL_FALSE, 0, pos); glVertexAttribPointer(aT, 2, GL_FLOAT, GL_FALSE, 0, uv);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    GLES_endFrame();
  }
  return 0;
}
#endif
