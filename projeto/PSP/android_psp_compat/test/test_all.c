#include "android_psp.h"
#include "../src/gles_backend.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a,b,e) (fabsf((float)(a)-(float)(b)) <= (e))

/* ---- backend gravador ---- */
static int rec_draws, rec_lastN, rec_lastTex, rec_clears; static GLVertex rec_v[16]; static bool rec_sc; static int rec_scy, rec_blend;
static bool r_init(int w, int h) { (void)w; (void)h; return true; } static void r_nop(void) {}
static void r_clear(uint32_t c, bool a, bool b) { (void)c; (void)a; (void)b; rec_clears++; }
static void r_sc(bool e, int x, int y, int w, int h) { (void)x; (void)w; (void)h; rec_sc = e; rec_scy = y; }
static void r_bl(bool e, GLenum s, GLenum d) { rec_blend = e ? (int)(s * 10000 + d) : -1; }
static void *r_tc(const GLTexImage *i) { return (void *)(uintptr_t)(i->pw * 1000 + i->ph); } static void r_td(void *h) { (void)h; }
static void r_tb(void *h, bool l, bool r) { (void)h; (void)l; (void)r; }
static void r_dr(GLenum m, const GLVertex *v, int n, bool t) { (void)m; rec_draws++; rec_lastN = n; rec_lastTex = t; for (int i = 0; i < n && i < 16; i++) rec_v[i] = v[i]; }
static const GLBackend REC = { r_init, r_nop, r_nop, r_nop, r_clear, r_sc, r_bl, r_tc, r_td, r_tb, r_dr };
const GLBackend *gles_backend_record(void) { return &REC; }

static int g_completed, g_prepared, g_tasks; static char order[16];
static void t1(void *u) { order[g_tasks++] = (char)(intptr_t)u; }
static void on_complete(MediaPlayer *mp, void *u) { (void)mp; (void)u; g_completed++; }
static void on_prep(MediaPlayer *mp, void *u) { (void)mp; (void)u; g_prepared++; }
static int keys, touches, lastTouchAct;
static void on_key(const KeyEvent *e, void *u) { (void)u; keys++; (void)e; }
static void on_touch(const MotionEvent *e, void *u) { (void)u; touches++; lastTouchAct = e->action; }

static void test_core(void) {
  Handler *h = Handler_new(Looper_getMainLooper());
  Handler_postDelayed(h, t1, (void *)'c', 60); Handler_post(h, t1, (void *)'a'); Handler_postDelayed(h, t1, (void *)'b', 20);
  Handler_postDelayed(h, t1, (void *)'x', 10); Handler_removeCallbacks(h, t1, (void *)'x');
  Looper_loopOnce(); CHECK(g_tasks == 1 && order[0] == 'a');
  ap_plat_sleep_ms(30); Looper_loopOnce(); CHECK(g_tasks == 2 && order[1] == 'b');
  ap_plat_sleep_ms(50); Looper_loopOnce(); CHECK(g_tasks == 3 && order[2] == 'c'); Handler_free(h);

  system("rm -rf /tmp/apt && mkdir -p /tmp/apt/assets/sub && echo hello > /tmp/apt/assets/sub/a.txt && echo x > /tmp/apt/assets/sub/b.txt");
  Context *c = Context_new("/tmp/apt", "pkg"); AssetManager *am = Context_getAssets(c);
  FILE *f = AssetManager_open(am, "sub/a.txt"); CHECK(f != NULL); size_t n = 0; uint8_t *d = Stream_readAll(f, &n); fclose(f); CHECK(n == 6 && !memcmp(d, "hello\n", 6)); free(d);
  CHECK(AssetManager_open(am, "../../etc/passwd") == NULL);
  int cnt; char **l = AssetManager_list(am, "sub", &cnt); CHECK(cnt == 2 && !strcmp(l[0], "a.txt") && !strcmp(l[1], "b.txt")); AssetManager_freeList(l, cnt);
  AssetFileDescriptor fd; CHECK(AssetManager_openFd(am, "sub/a.txt", &fd) && fd.length == 6 && fd.startOffset == 0); AssetFileDescriptor_close(&fd);
  SharedPreferences *p = SharedPreferences_open(c, "cfg");
  SharedPreferences_putString(p, "nome", "li\nnha"); SharedPreferences_putInt(p, "n", -42); SharedPreferences_putBoolean(p, "b", true); SharedPreferences_putFloat(p, "f", 1.5f);
  CHECK(SharedPreferences_apply(p)); SharedPreferences_close(p);
  p = SharedPreferences_open(c, "cfg");
  CHECK(!strcmp(SharedPreferences_getString(p, "nome", ""), "li\nnha") && SharedPreferences_getInt(p, "n", 0) == -42 && SharedPreferences_getBoolean(p, "b", false) && SharedPreferences_getFloat(p, "f", 0) == 1.5f && SharedPreferences_getInt(p, "zz", 7) == 7);
  SharedPreferences_close(p); Context_free(c);
  size_t bl; char *e = Base64_encodeToString((const uint8_t *)"Ola, PSP!", 9, 0); CHECK(!strcmp(e, "T2xhLCBQU1Ah")); uint8_t *dd = Base64_decode(e, 0, &bl); CHECK(bl == 9 && !memcmp(dd, "Ola, PSP!", 9)); free(e); free(dd);
  Uri u = Uri_fromFile("/a/b.png"); char sch[16]; CHECK(Uri_getScheme(&u, sch, 16) && !strcmp(sch, "file") && !strcmp(Uri_getPath(&u), "/a/b.png"));
  Toast t = Toast_makeText(NULL, "oi", Toast_LENGTH_SHORT); Toast_show(&t); CHECK(Toast_current() && !strcmp(Toast_current(), "oi"));
}
static void test_math(void) {
  ColorInt c; CHECK(Color_parseColor("#80FF0000", &c) && c == 0x80FF0000u); CHECK(Color_parseColor("#00FF00", &c) && c == 0xFF00FF00u); CHECK(!Color_parseColor("#12", &c));
  float hsv[3]; Color_colorToHSV(0xFF3366CC, hsv); ColorInt b = Color_HSVToColor(255, hsv); CHECK(b == 0xFF3366CCu);
  float m[16], inv[16], r[16]; GLMatrix_setIdentityM(m, 0); GLMatrix_translateM(m, 0, 3, -2, 5); GLMatrix_rotateM(m, 0, 30, 0, 0, 1); GLMatrix_scaleM(m, 0, 2, 3, 4);
  CHECK(GLMatrix_invertM(inv, 0, m, 0)); GLMatrix_multiplyMM(r, 0, m, 0, inv, 0);
  for (int i = 0; i < 16; i++) CHECK(NEAR(r[i], (i % 5 == 0) ? 1 : 0, 1e-4f));
  float o[16], v[4] = { 480, 272, 0, 1 }, out[4]; GLMatrix_orthoM(o, 0, 0, 480, 272, 0, -1, 1); GLMatrix_multiplyMV(out, 0, o, 0, v, 0); CHECK(NEAR(out[0], 1, 1e-5f) && NEAR(out[1], -1, 1e-5f));
  GLMatrix_setIdentityM(m, 0); GLMatrix_rotateM(m, 0, 90, 0, 0, 1); float p[4] = { 1, 0, 0, 1 }; GLMatrix_multiplyMV(out, 0, m, 0, p, 0); CHECK(NEAR(out[0], 0, 1e-5f) && NEAR(out[1], 1, 1e-5f));
  Matrix mm; Matrix_reset(&mm); Matrix_postScale(&mm, 2, 2); Matrix_postTranslate(&mm, 10, 0); float x = 1, y = 1; Matrix_mapPoint(&mm, &x, &y); CHECK(x == 12 && y == 2);
}
static void test_bitmap_canvas(void) {
  Bitmap *b = Bitmap_createBitmap(40, 30, Bitmap_Config_ARGB_8888); Canvas *cv = Canvas_new(b); Paint p; Paint_init(&p, Paint_ANTI_ALIAS_FLAG);
  Canvas_drawColor(cv, Color_WHITE); Paint_setColor(&p, Color_RED); Canvas_drawRect(cv, 5, 5, 15, 15, &p);
  CHECK(Bitmap_getPixel(b, 5, 5) == Color_RED && Bitmap_getPixel(b, 14, 14) == Color_RED && Bitmap_getPixel(b, 15, 15) == Color_WHITE && Bitmap_getPixel(b, 4, 4) == Color_WHITE);
  Canvas_save(cv); Canvas_translate(cv, 20, 10); Paint_setColor(&p, Color_BLUE); Canvas_drawRect(cv, 0, 0, 4, 4, &p); Canvas_restore(cv);
  CHECK(Bitmap_getPixel(b, 20, 10) == Color_BLUE && Bitmap_getPixel(b, 23, 13) == Color_BLUE && Bitmap_getPixel(b, 24, 14) == Color_WHITE);
  Canvas_save(cv); Canvas_clipRect(cv, 0, 0, 3, 3); Paint_setColor(&p, Color_GREEN); Canvas_drawRect(cv, 0, 0, 40, 30, &p); Canvas_restore(cv);
  CHECK(Bitmap_getPixel(b, 2, 2) == Color_GREEN && Bitmap_getPixel(b, 3, 3) == Color_WHITE);
  Paint_setColor(&p, Color_argb(128, 0, 0, 0)); Canvas_drawRect(cv, 30, 0, 40, 5, &p); ColorInt g = Bitmap_getPixel(b, 35, 2); CHECK(Color_red(g) >= 126 && Color_red(g) <= 128);  /* branco sobre 50% preto */
  Paint_setColor(&p, Color_BLACK); RectF rr = { 0, 15, 20, 30 }; Canvas_drawRoundRect(cv, &rr, 8, 8, &p);
  CHECK(Bitmap_getPixel(b, 0, 15) == Color_WHITE && Bitmap_getPixel(b, 10, 22) == Color_BLACK && Bitmap_getPixel(b, 10, 15) == Color_BLACK);
  Paint_setStyle(&p, Paint_Style_STROKE); Paint_setStrokeWidth(&p, 2); Paint_setColor(&p, Color_RED); Canvas_drawRect(cv, 22, 16, 38, 28, &p);
  CHECK(Bitmap_getPixel(b, 30, 16) == Color_RED && Bitmap_getPixel(b, 30, 22) != Color_RED && Bitmap_getPixel(b, 22, 16) == Color_RED);
  /* PNG ida e volta + opcoes */
  uint8_t *png; size_t n; CHECK(Bitmap_compressPNG(b, &png, &n));
  BitmapFactory_Options o; BitmapFactory_Options_init(&o); o.inJustDecodeBounds = true; CHECK(BitmapFactory_decodeByteArray(png, 0, (int)n, &o) == NULL && o.outWidth == 40 && o.outHeight == 30);
  BitmapFactory_Options_init(&o); Bitmap *d = BitmapFactory_decodeByteArray(png, 0, (int)n, &o); CHECK(d && !memcmp(d->pixels, b->pixels, 40 * 30 * 4));
  BitmapFactory_Options_init(&o); o.inSampleSize = 2; Bitmap *h = BitmapFactory_decodeByteArray(png, 0, (int)n, &o); CHECK(h && h->width == 20 && h->height == 15);
  Bitmap_destroy(h); Bitmap_destroy(d); free(png);
  Bitmap *sc = Bitmap_createScaledBitmap(b, 80, 60, false); CHECK(sc && Bitmap_getPixel(sc, 10, 10) == Color_RED); Bitmap *sub = Bitmap_createBitmapSub(b, 5, 5, 10, 10); CHECK(sub && Bitmap_getPixel(sub, 0, 0) == Color_RED);
  /* drawBitmap com escala + alfa + filtro de cor (tinta SRC_IN) e xfermode CLEAR */
  Bitmap *dst = Bitmap_createBitmap(20, 20, Bitmap_Config_ARGB_8888); Canvas *c2 = Canvas_new(dst); Paint p2; Paint_init(&p2, 0);
  Canvas_scale(c2, 2, 2); Canvas_drawBitmap(c2, sub, 0, 0, &p2); CHECK(Bitmap_getPixel(dst, 19, 19) == Color_RED && Bitmap_getPixel(dst, 0, 0) == Color_RED);
  ColorFilter *tint = PorterDuffColorFilter_new(Color_BLUE, PorterDuff_SRC_IN); Paint_setColorFilter(&p2, tint); Bitmap_eraseColor(dst, 0); Canvas_drawBitmap(c2, sub, 0, 0, &p2); CHECK(Bitmap_getPixel(dst, 5, 5) == Color_BLUE);
  Paint_setColorFilter(&p2, NULL); Paint_setXfermode(&p2, true, PorterDuff_CLEAR); Paint_setColor(&p2, Color_BLACK); Canvas_drawRect(c2, 0, 0, 3, 3, &p2); CHECK(Bitmap_getPixel(dst, 2, 2) == 0 && Bitmap_getPixel(dst, 8, 8) == Color_BLUE);
  Paint gp; Paint_init(&gp, 0); ColorInt cs[2] = { Color_BLACK, Color_WHITE }; Shader *sh = LinearGradient_new(0, 0, 20, 0, cs, NULL, 2); Paint_setShader(&gp, sh);
  Bitmap *gb = Bitmap_createBitmap(20, 2, Bitmap_Config_ARGB_8888); Canvas *c4 = Canvas_new(gb); Canvas_drawRect(c4, 0, 0, 20, 2, &gp);
  CHECK(Color_red(Bitmap_getPixel(gb, 1, 0)) < 30 && Color_red(Bitmap_getPixel(gb, 18, 0)) > 220 && Color_red(Bitmap_getPixel(gb, 10, 1)) > 110 && Color_red(Bitmap_getPixel(gb, 10, 1)) < 145);
  /* texto (fonte 8x8): desenha pixels, mede, alinha */
  Bitmap *tb = Bitmap_createBitmap(120, 30, Bitmap_Config_ARGB_8888); Canvas *tc = Canvas_new(tb); Paint tp; Paint_init(&tp, Paint_ANTI_ALIAS_FLAG); Paint_setTextSize(&tp, 16);
  float w = Paint_measureText(&tp, "Ola"); CHECK(w > 15 && w < 40); Canvas_drawText(tc, "Olá!", 2, 20, &tp);
  int lit = 0; for (int i = 0; i < 120 * 30; i++) lit += (tb->pixels[i] >> 24) != 0; CHECK(lit > 40);
  Bitmap_eraseColor(tb, 0); Paint_setTextAlign(&tp, Paint_Align_CENTER); Canvas_drawText(tc, "X", 60, 20, &tp); int minx = 999, maxx = -1; for (int y = 0; y < 30; y++) for (int x = 0; x < 120; x++) if (tb->pixels[y * 120 + x] >> 24) { if (x < minx) minx = x; if (x > maxx) maxx = x; }
  CHECK(maxx > 0 && minx > 50 && maxx < 70);
  Paint_FontMetrics fm; float lh = Paint_getFontMetrics(&tp, &fm); CHECK(fm.ascent < 0 && fm.descent > 0 && lh > 10);
  Path *pa = Path_new(); Path_moveTo(pa, 2, 2); Path_lineTo(pa, 18, 2); Path_lineTo(pa, 10, 14); Path_close(pa); Bitmap *pb = Bitmap_createBitmap(20, 16, Bitmap_Config_ARGB_8888); Canvas *pc = Canvas_new(pb); Paint pp; Paint_init(&pp, 0); Paint_setColor(&pp, Color_GREEN); Canvas_drawPath(pc, pa, &pp);
  CHECK(Bitmap_getPixel(pb, 10, 5) == Color_GREEN && Bitmap_getPixel(pb, 2, 12) == 0 && Bitmap_getPixel(pb, 18, 12) == 0);
  Path_free(pa); Canvas_free(pc); Bitmap_destroy(pb); Bitmap_destroy(tb); Canvas_free(tc); Canvas_free(c4); Bitmap_destroy(gb); Shader_free(sh); ColorFilter_free(tint);
  Canvas_free(c2); Bitmap_destroy(dst); Bitmap_destroy(sc); Bitmap_destroy(sub); Canvas_free(cv); Bitmap_destroy(b);
}
static void test_input(void) {
  InputDispatcher d; Input_init(&d, 480, 272); d.onKey = on_key; d.onTouch = on_touch; d.touchEmulation = true; keys = touches = 0;
  ApPadState s = { AP_PAD_CROSS, 128, 128 }; Input_dispatch(&d, &s); CHECK(keys == 1 && touches == 1 && lastTouchAct == MotionEvent_ACTION_DOWN);
  s.lx = 255; Input_dispatch(&d, &s); CHECK(touches == 2 && lastTouchAct == MotionEvent_ACTION_MOVE && d.cx > 240);
  s.buttons = 0; s.lx = 128; Input_dispatch(&d, &s); CHECK(keys == 2 && lastTouchAct == MotionEvent_ACTION_UP);
  CHECK(Input_padToKeyCode(AP_PAD_START) == KeyEvent_KEYCODE_BUTTON_START && Input_padToKeyCode(AP_PAD_UP) == KeyEvent_KEYCODE_DPAD_UP);
}
static void test_gles(void) {
  g_gl_backend = gles_backend_record(); CHECK(GLES_init(480, 272));
  GLTexImage t; uint8_t px[3 * 5 * 4]; for (int i = 0; i < 60; i += 4) { px[i] = 1; px[i+1] = 2; px[i+2] = 3; px[i+3] = 4; }
  CHECK(GLTex_prepare(&t, px, 3, 5, GL_RGBA) && t.pw == 8 && t.ph == 8 && t.w == 3 && t.h == 5 && t.data[0] == 0x04030201u && t.data[4] == 0); GLTex_free(&t);
  uint8_t *big = calloc(1024 * 600, 4); CHECK(GLTex_prepare(&t, big, 1024, 600, GL_RGBA) && t.pw <= 512 && t.ph <= 512); GLTex_free(&t); free(big);
  GLuint tex; glGenTextures(1, &tex); glBindTexture(GL_TEXTURE_2D, tex); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 3, 5, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
  GLuint vs = glCreateShader(GL_VERTEX_SHADER), pr = glCreateProgram(); GLint ok; glCompileShader(vs); glGetShaderiv(vs, GL_COMPILE_STATUS, &ok); CHECK(ok); glAttachShader(pr, vs); glLinkProgram(pr); glGetProgramiv(pr, GL_LINK_STATUS, &ok); CHECK(ok); glUseProgram(pr);
  GLint aP = glGetAttribLocation(pr, "a_position"), aT = glGetAttribLocation(pr, "a_texCoord"), uM = glGetUniformLocation(pr, "u_mvpMatrix"), uU = glGetUniformLocation(pr, "u_useTexture"), uC = glGetUniformLocation(pr, "u_glColor");
  CHECK(aP > 0 && aT > 0 && uM > 0 && glGetUniformLocation(pr, "inexistente") == -1);
  float mvp[16]; GLMatrix_orthoM(mvp, 0, 0, 480, 272, 0, -1, 1); glUniformMatrix4fv(uM, 1, GL_FALSE, mvp); glUniform1f(uU, 1.f); glUniform4f(uC, 1, 0.5f, 0, 1);
  float pos[8] = { 10, 20, 110, 20, 10, 70, 110, 70 }, uv[8] = { 0, 0, 1, 0, 0, 1, 1, 1 };
  glEnableVertexAttribArray(aP); glEnableVertexAttribArray(aT); glVertexAttribPointer(aP, 2, GL_FLOAT, GL_FALSE, 0, pos); glVertexAttribPointer(aT, 2, GL_FLOAT, GL_FALSE, 0, uv);
  glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); CHECK(rec_blend == GL_SRC_ALPHA * 10000 + GL_ONE_MINUS_SRC_ALPHA);
  glViewport(0, 0, 480, 272); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  CHECK(rec_draws == 1 && rec_lastN == 4 && rec_lastTex && NEAR(rec_v[0].x, 10, .01f) && NEAR(rec_v[0].y, 20, .01f) && NEAR(rec_v[3].x, 110, .01f) && NEAR(rec_v[3].y, 70, .01f));
  CHECK(NEAR(rec_v[1].u, 3.f / 8, 1e-5f) && NEAR(rec_v[3].v, 5.f / 8, 1e-5f) && rec_v[0].color == 0xFF0080FFu);     /* u escalado p/ textura 8x8; cor ABGR */
  glEnable(GL_SCISSOR_TEST); glScissor(0, 0, 100, 50); CHECK(rec_sc && rec_scy == 272 - 50);                          /* origem embaixo -> topo */
  glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); CHECK(rec_clears == 1);
  glDeleteTextures(1, &tex);
  /* textura 1024x600: 6 tiles (3x2); quad cobrindo tudo -> um draw por tile */
  uint8_t *bigpx = calloc(1024 * 600, 4); GLuint bigtex; glGenTextures(1, &bigtex); glBindTexture(GL_TEXTURE_2D, bigtex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1024, 600, 0, GL_RGBA, GL_UNSIGNED_BYTE, bigpx); free(bigpx);
  int before = rec_draws; glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  CHECK(rec_draws - before == 6 && rec_lastTex);
  glDeleteTextures(1, &bigtex);
  /* GL10 */
  GL10_glMatrixMode(GL_PROJECTION); GL10_glLoadIdentity(); GL10_glOrthof(0, 480, 272, 0, -1, 1); GL10_glMatrixMode(GL_MODELVIEW); GL10_glLoadIdentity(); GL10_glTranslatef(5, 5, 0);
  short vtx[6] = { 0, 0, 10, 0, 0, 10 }; GL10_glEnableClientState(GL_VERTEX_ARRAY); GL10_glVertexPointer(2, GL_SHORT, 0, vtx); GL10_glColor4f(1, 1, 1, 1); glDisable(GL_TEXTURE_2D);
  GL10_glDrawArrays(GL_TRIANGLES, 0, 3); CHECK(rec_draws == 8 && !rec_lastTex && NEAR(rec_v[1].x, 15, .01f) && NEAR(rec_v[2].y, 15, .01f));
  unsigned short idx[3] = { 2, 1, 0 }; GL10_glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_SHORT, idx); CHECK(NEAR(rec_v[0].y, 15, .01f));
  GLES_shutdown();
}
static void test_audio(void) {
  system("cd /tmp/apt && ffmpeg -loglevel error -y -f lavfi -i 'sine=frequency=440:duration=0.5:sample_rate=22050' -ac 1 t.wav && ffmpeg -loglevel error -y -f lavfi -i 'sine=frequency=440:duration=1:sample_rate=44100' -c:a libvorbis t.ogg && ffmpeg -loglevel error -y -f lavfi -i 'sine=frequency=440:duration=1:sample_rate=44100' -c:a libmp3lame t.mp3");
  const char *files[] = { "/tmp/apt/t.wav", "/tmp/apt/t.ogg", "/tmp/apt/t.mp3" }; const int expDur[] = { 500, 1000, 1000 };
  for (int k = 0; k < 3; k++) {
    if (access(files[k], 0)) { fprintf(stderr, "(pulado: nao gerou %s)\n", files[k]); continue; }
    g_completed = g_prepared = 0; MediaPlayer *mp = MediaPlayer_new(); MediaPlayer_setOnCompletionListener(mp, on_complete, NULL); MediaPlayer_setOnPreparedListener(mp, on_prep, NULL);
    CHECK(MediaPlayer_setDataSource(mp, files[k])); MediaPlayer_prepareAsync(mp); Looper_loopOnce(); CHECK(g_prepared == 1);
    int dur = MediaPlayer_getDuration(mp); CHECK(dur > expDur[k] - 120 && dur < expDur[k] + 120);
    MediaPlayer_start(mp); CHECK(MediaPlayer_isPlaying(mp));
    int16_t buf[4410 * 2]; long peak = 0; for (int i = 0; i < 12; i++) { Audio_render(buf, 4410); for (int j = 0; j < 4410 * 2; j++) if (labs(buf[j]) > peak) peak = labs(buf[j]); }
    Looper_loopOnce(); CHECK(peak > 3000); CHECK(g_completed == 1 && !MediaPlayer_isPlaying(mp));
    MediaPlayer_start(mp); MediaPlayer_setLooping(mp, true); for (int i = 0; i < 25; i++) Audio_render(buf, 4410); CHECK(MediaPlayer_isPlaying(mp) && g_completed == 1);   /* loop: nao termina */
    MediaPlayer_seekTo(mp, 200); CHECK(MediaPlayer_getCurrentPosition(mp) >= 150 && MediaPlayer_getCurrentPosition(mp) <= 250);
    MediaPlayer_release(mp); Looper_loopOnce();
  }
  SoundPool *sp = SoundPool_new(2); int id = SoundPool_load(sp, files[0], 1); CHECK(id == 1);
  int16_t buf[2205 * 2]; int s1 = SoundPool_play(sp, id, 1, 1, 1, 0, 1.f); CHECK(s1 != 0); Audio_render(buf, 2205); long pk = 0; for (int j = 0; j < 2205 * 2; j++) if (labs(buf[j]) > pk) pk = labs(buf[j]); CHECK(pk > 3000);
  SoundPool_stop(sp, s1); Audio_render(buf, 2205); pk = 0; for (int j = 0; j < 2205 * 2; j++) if (labs(buf[j]) > pk) pk = labs(buf[j]); CHECK(pk == 0);
  SoundPool_release(sp);
  AudioTrack *at = AudioTrack_new(44100, 2, AudioTrack_getMinBufferSize(44100, 2)); CHECK(at && AudioTrack_getState(at) == AudioTrack_STATE_INITIALIZED);
  int16_t pcm[800]; for (int i = 0; i < 400; i++) pcm[i*2] = pcm[i*2+1] = (int16_t)(10000 * sin(i * 0.2)); AudioTrack_play(at); CHECK(AudioTrack_write(at, pcm, 800) == 800);
  Audio_render(buf, 300); pk = 0; for (int j = 0; j < 600; j++) if (labs(buf[j]) > pk) pk = labs(buf[j]); CHECK(pk > 5000); AudioTrack_release(at);
}
int main(void) {
  test_core(); test_math(); test_bitmap_canvas(); test_input(); test_gles(); test_audio();
  printf("%d verificacoes, %d falhas\n", checks, fails); return fails != 0;
}
