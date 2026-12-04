/* win_layer.h — janela Win32 (GDI) + audio (waveOut) + teclado/mouse para o host_game.c (build para Windows/Winlator).
 * Sem dependencias externas: so user32, gdi32 e winmm. Teclas: setas = direcional, Z = X (cruz), X = O (circulo), A = quadrado,
 * S = triangulo, Enter = START, Backspace = SELECT, Q/W = L/R. O mouse faz o papel da tela de toque. */
#include <windows.h>
#include <mmsystem.h>
extern volatile uint32_t g_hostPadExtra;
static HWND g_hwnd; static volatile int g_quit;
typedef struct { int action; float x, y; } WinTouch;
static WinTouch g_tq[128]; static volatile int g_tqh, g_tqt; static int g_mouseIsDown;
static void tq_push(int a, float x, float y) { int n = (g_tqh + 1) & 127; if (n == g_tqt) return; g_tq[g_tqh] = (WinTouch){ a, x, y }; g_tqh = n; }
static uint32_t key_bit(WPARAM k) {
  switch (k) {
    case VK_UP: return AP_PAD_UP; case VK_DOWN: return AP_PAD_DOWN; case VK_LEFT: return AP_PAD_LEFT; case VK_RIGHT: return AP_PAD_RIGHT;
    case 'Z': return AP_PAD_CROSS; case 'X': return AP_PAD_CIRCLE; case 'A': return AP_PAD_SQUARE; case 'S': return AP_PAD_TRIANGLE;
    case VK_RETURN: return AP_PAD_START; case VK_BACK: return AP_PAD_SELECT; case 'Q': return AP_PAD_L; case 'W': return AP_PAD_R;
  } return 0;
}
/* Area de desenho 480x272 dentro da janela: mantem a proporcao e deixa barras pretas (letterbox) quando a janela e redimensionada. */
static void win_view(int cw, int ch, int *ox, int *oy, int *w, int *h) {
  if (cw < 1) cw = 1; if (ch < 1) ch = 1;
  int vw = cw, vh = cw * 272 / 480;
  if (vh > ch) { vh = ch; vw = ch * 480 / 272; }
  *w = vw < 1 ? 1 : vw; *h = vh < 1 ? 1 : vh; *ox = (cw - *w) / 2; *oy = (ch - *h) / 2;
}
<<<<<<< HEAD
=======
void TCB_pointer(float x, float y);   /* game_boot.c: o cursor do controle acompanha o mouse */
>>>>>>> deec5fe (commit)
static void mouse_xy(LPARAM l, float *x, float *y) {
  RECT r; GetClientRect(g_hwnd, &r); int ox, oy, vw, vh; win_view(r.right, r.bottom, &ox, &oy, &vw, &vh);
  float fx = ((float)(short)LOWORD(l) - ox) * 480.f / vw, fy = ((float)(short)HIWORD(l) - oy) * 272.f / vh;   /* clique nas barras = borda do jogo */
  *x = fx < 0 ? 0 : (fx > 479 ? 479 : fx); *y = fy < 0 ? 0 : (fy > 271 ? 271 : fy);
}
<<<<<<< HEAD
=======
/* Tela cheia sem borda no monitor da janela; de novo volta ao tamanho anterior. */
static void win_fullscreen(HWND h) {
  static WINDOWPLACEMENT old = { sizeof old }; LONG st = GetWindowLongA(h, GWL_STYLE);
  if (st & WS_OVERLAPPEDWINDOW) {
    MONITORINFO mi = { sizeof mi }; GetWindowPlacement(h, &old); GetMonitorInfoA(MonitorFromWindow(h, MONITOR_DEFAULTTOPRIMARY), &mi); RECT r = mi.rcMonitor;
    SetWindowLongA(h, GWL_STYLE, st & ~WS_OVERLAPPEDWINDOW); SetWindowPos(h, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED);
  } else {
    SetWindowLongA(h, GWL_STYLE, st | WS_OVERLAPPEDWINDOW); SetWindowPlacement(h, &old); SetWindowPos(h, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
  }
}
>>>>>>> deec5fe (commit)
static LRESULT CALLBACK win_proc(HWND h, UINT m, WPARAM w, LPARAM l) {
  float x, y;
  switch (m) {
    case WM_CLOSE: case WM_DESTROY: g_quit = 1; PostQuitMessage(0); return 0;
    case WM_KEYDOWN: if (w == VK_ESCAPE) { g_quit = 1; return 0; } g_hostPadExtra |= key_bit(w); return 0;
<<<<<<< HEAD
=======
    case WM_SYSKEYDOWN: if (w == VK_RETURN) { if (!(l & (1 << 30))) win_fullscreen(h); return 0; } break;      /* Alt+Enter */
    case WM_SYSCHAR: if (w == VK_RETURN) return 0; break;                                                        /* sem o bipe do Windows */
>>>>>>> deec5fe (commit)
    case WM_KEYUP: g_hostPadExtra &= ~key_bit(w); return 0;
    case WM_GETMINMAXINFO: { MINMAXINFO *mm = (MINMAXINFO *)l; RECT r = { 0, 0, 240, 136 }; AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE); mm->ptMinTrackSize.x = r.right - r.left; mm->ptMinTrackSize.y = r.bottom - r.top; return 0; }
    case WM_ERASEBKGND: return 1;   /* win_present pinta tudo (jogo + barras), sem piscar */
    case WM_KILLFOCUS: g_hostPadExtra = 0; return 0;
    case WM_LBUTTONDOWN: SetCapture(h); mouse_xy(l, &x, &y); g_mouseIsDown = 1; tq_push(MotionEvent_ACTION_DOWN, x, y); return 0;
<<<<<<< HEAD
    case WM_MOUSEMOVE: if (g_mouseIsDown) { mouse_xy(l, &x, &y); tq_push(MotionEvent_ACTION_MOVE, x, y); } return 0;
=======
    case WM_MOUSEMOVE: mouse_xy(l, &x, &y); TCB_pointer(x, y); if (g_mouseIsDown) tq_push(MotionEvent_ACTION_MOVE, x, y); return 0;
>>>>>>> deec5fe (commit)
    case WM_LBUTTONUP: ReleaseCapture(); mouse_xy(l, &x, &y); if (g_mouseIsDown) tq_push(MotionEvent_ACTION_UP, x, y); g_mouseIsDown = 0; return 0;
  }
  return DefWindowProcA(h, m, w, l);
}
/* scale <= 0: automatico = maior escala inteira em que a janela (com bordas) cabe na area util da tela (max. 90%). */
static bool win_open(int scale) {
  WNDCLASSA wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = win_proc; wc.hInstance = GetModuleHandleA(NULL); wc.lpszClassName = "TCBHost"; wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
  wc.hIcon = LoadIconA(wc.hInstance, MAKEINTRESOURCEA(1)); wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
  if (!RegisterClassA(&wc)) return false;
  RECT wa; if (!SystemParametersInfoA(SPI_GETWORKAREA, 0, &wa, 0)) { wa.left = wa.top = 0; wa.right = GetSystemMetrics(SM_CXSCREEN); wa.bottom = GetSystemMetrics(SM_CYSCREEN); }
  RECT fr = { 0, 0, 0, 0 }; AdjustWindowRect(&fr, WS_OVERLAPPEDWINDOW, FALSE); int bw = fr.right - fr.left, bh = fr.bottom - fr.top;   /* espessura das bordas+titulo */
  if (scale <= 0) {
    int aw = (wa.right - wa.left) * 9 / 10 - bw, ah = (wa.bottom - wa.top) * 9 / 10 - bh;
    scale = aw / 480 < ah / 272 ? aw / 480 : ah / 272; if (scale < 1) scale = 1;
  }
  int ww = 480 * scale + bw, wh = 272 * scale + bh;
  int x = wa.left + ((wa.right - wa.left) - ww) / 2, y = wa.top + ((wa.bottom - wa.top) - wh) / 2; if (x < wa.left) x = wa.left; if (y < wa.top) y = wa.top;
  g_hwnd = CreateWindowA("TCBHost", "TCB (PC)", WS_OVERLAPPEDWINDOW | WS_VISIBLE, x, y, ww, wh, NULL, NULL, wc.hInstance, NULL);
  if (g_hwnd) { HICON ic = wc.hIcon; SendMessageA(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)ic); SendMessageA(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)ic); }
  return g_hwnd != NULL;
}
static void win_present(const uint32_t *fb) {       /* fb: ABGR (R no byte baixo) -> BGRA do GDI */
  static uint32_t tmp[480 * 272];
  for (int i = 0; i < 480 * 272; i++) { uint32_t c = fb[i]; tmp[i] = (c & 0xFF00FF00u) | ((c & 0xFF) << 16) | ((c >> 16) & 0xFF); }
  BITMAPINFO bi; memset(&bi, 0, sizeof bi); bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = 480; bi.bmiHeader.biHeight = -272; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
  RECT r; GetClientRect(g_hwnd, &r); if (r.right < 1 || r.bottom < 1) return;   /* minimizada */
  int ox, oy, vw, vh; win_view(r.right, r.bottom, &ox, &oy, &vw, &vh); HDC dc = GetDC(g_hwnd);
  if (ox > 0 || oy > 0) {   /* barras pretas ao redor do jogo */
    HBRUSH bk = (HBRUSH)GetStockObject(BLACK_BRUSH); RECT b;
    b = (RECT){ 0, 0, r.right, oy }; FillRect(dc, &b, bk); b = (RECT){ 0, oy + vh, r.right, r.bottom }; FillRect(dc, &b, bk);
    b = (RECT){ 0, oy, ox, oy + vh }; FillRect(dc, &b, bk); b = (RECT){ ox + vw, oy, r.right, oy + vh }; FillRect(dc, &b, bk);
  }
  SetStretchBltMode(dc, COLORONCOLOR); StretchDIBits(dc, ox, oy, vw, vh, 0, 0, 480, 272, tmp, &bi, DIB_RGB_COLORS, SRCCOPY); ReleaseDC(g_hwnd, dc);
}
static void win_pump(void) { MSG m; while (PeekMessageA(&m, NULL, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) g_quit = 1; TranslateMessage(&m); DispatchMessageA(&m); } }
/* ---- audio: waveOut com 4 buffers de 1024 quadros, alimentados pelo mixer do jogo ---- */
#define WA_FRAMES 1024
static DWORD WINAPI audio_thr(LPVOID p) {
  (void)p; HWAVEOUT ho; WAVEFORMATEX f; memset(&f, 0, sizeof f); f.wFormatTag = WAVE_FORMAT_PCM; f.nChannels = 2; f.nSamplesPerSec = 44100; f.wBitsPerSample = 16; f.nBlockAlign = 4; f.nAvgBytesPerSec = 44100 * 4;
  if (waveOutOpen(&ho, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) { Log_e("audio", "waveOutOpen falhou (sem som)"); return 0; }
  static int16_t buf[4][WA_FRAMES * 2]; WAVEHDR h[4]; memset(h, 0, sizeof h);
  for (int i = 0; i < 4; i++) { h[i].lpData = (LPSTR)buf[i]; h[i].dwBufferLength = WA_FRAMES * 4; waveOutPrepareHeader(ho, &h[i], sizeof h[i]); Audio_render(buf[i], WA_FRAMES); waveOutWrite(ho, &h[i], sizeof h[i]); }
  while (!g_quit) {
    for (int i = 0; i < 4; i++) if (h[i].dwFlags & WHDR_DONE) { Audio_render(buf[i], WA_FRAMES); h[i].dwFlags &= ~WHDR_DONE; waveOutWrite(ho, &h[i], sizeof h[i]); }
    Sleep(3);
  }
  waveOutReset(ho); return 0;
}
