/* xr_openxr.c - o jogo num visor de VR (OpenXR) ligado ao PC Windows: SteamVR, Meta Link, WMR, Monado...
 *
 * O quadro lado a lado do gles_stereo.c (um olho por metade) vira uma tela flutuante: duas camadas "quad" do compositor, uma por olho.
 * Conversa direto com o runtime ativo (registro do Windows ou XR_RUNTIME_JSON), sem openxr_loader.dll. Uma thread propria segue a taxa do
 * visor (72-120 Hz); o jogo continua no ritmo dele e so entrega o ultimo quadro (tcb_xr_submit).
 * Passthrough: se o visor mistura a camera dele por alfa, o cenario da luta nao e desenhado e a sala aparece no lugar. */
#include "tcb_camera.h"
#include "xr_openxr.h"
#if defined(_WIN32) && defined(AP_SDL)
#undef UUID_DEFINED       /* ap_win_compat.h esconde o UUID do Windows por causa do jogo; aqui nenhum cabecalho do jogo entra */
#define COBJMACROS
#include <initguid.h>
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define XR_NO_PROTOTYPES
#define XR_USE_GRAPHICS_API_D3D11
#include "openxr/openxr.h"
#include "openxr/openxr_platform.h"
#include "openxr/openxr_loader_negotiation.h"

#define SCREEN_W 2.4f       /* largura da tela virtual (m) e distancia do jogador */
#define SCREEN_DIST 2.0f
#define TRY(f, ...) do { XrResult r_ = f(__VA_ARGS__); if (XR_FAILED(r_)) { fprintf(stderr, "[openxr] %s: erro %d\n", #f, (int)r_); goto end; } } while (0)

static CRITICAL_SECTION g_cs; static bool g_csOk;
static uint32_t *g_px; static int g_w, g_h; static unsigned g_seq;
static HANDLE g_th; static volatile LONG g_stop, g_pass;

/* ---------- runtime ativo: JSON {"runtime": {"library_path": "..."}} ---------- */
static bool runtime_json(char *out, DWORD n) {
  const char *e = getenv("XR_RUNTIME_JSON"); if (e && *e) { snprintf(out, n, "%s", e); return true; }
  return RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Khronos\\OpenXR\\1", "ActiveRuntime", RRF_RT_REG_SZ, NULL, out, &n) == ERROR_SUCCESS;
}
static bool runtime_dll(char *out, size_t n) {
  char js[MAX_PATH], txt[4096], lib[MAX_PATH]; if (!runtime_json(js, sizeof js)) return false;
  FILE *f = fopen(js, "rb"); if (!f) return false;
  size_t len = fread(txt, 1, sizeof txt - 1, f); txt[len] = 0; fclose(f);
  char *p = strstr(txt, "\"library_path\""); if (!p || !(p = strchr(p + 14, ':')) || !(p = strchr(p, '"'))) return false;
  size_t k = 0;
  for (p++; *p && *p != '"' && k + 1 < sizeof lib; p++) { if (*p == '\\' && p[1]) p++; lib[k++] = *p; }
  lib[k] = 0;
  if (strchr(lib, ':') || lib[0] == '\\') { snprintf(out, n, "%s", lib); return true; }
  char *s = strrchr(js, '\\'), *s2 = strrchr(js, '/'); if (s2 > s) s = s2;         /* caminho relativo: ao lado do JSON */
  if (s) s[1] = 0; else js[0] = 0;
  snprintf(out, n, "%s%s", js, lib); return true;
}
bool tcb_xr_available(void) {
  static int st; char p[MAX_PATH * 2];
  if (!st) st = runtime_dll(p, sizeof p) && GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES ? 1 : -1;
  return st > 0;
}

static ID3D11Device *make_device(LUID luid, D3D_FEATURE_LEVEL min, ID3D11DeviceContext **ctx) {
  typedef HRESULT (WINAPI *PFactory)(REFIID, void **); typedef PFN_D3D11_CREATE_DEVICE PCreate;
  HMODULE a = LoadLibraryA("dxgi.dll"), b = LoadLibraryA("d3d11.dll"); if (!a || !b) return NULL;
  PFactory mk = (PFactory)GetProcAddress(a, "CreateDXGIFactory1"); PCreate cr = (PCreate)GetProcAddress(b, "D3D11CreateDevice"); if (!mk || !cr) return NULL;
  IDXGIFactory1 *f = NULL; IDXGIAdapter1 *ad = NULL; ID3D11Device *dev = NULL; if (FAILED(mk(&IID_IDXGIFactory1, (void **)&f))) return NULL;
  for (UINT i = 0; IDXGIFactory1_EnumAdapters1(f, i, &ad) == S_OK; i++) {       /* tem que ser a placa em que o visor esta ligado */
    DXGI_ADAPTER_DESC1 d; IDXGIAdapter1_GetDesc1(ad, &d);
    if (!memcmp(&d.AdapterLuid, &luid, sizeof luid)) break;
    IDXGIAdapter1_Release(ad); ad = NULL;
  }
  if (ad) {
    D3D_FEATURE_LEVEL lv[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 }; int first = 0;
    if (min > D3D_FEATURE_LEVEL_11_1) lv[0] = min;
    HRESULT hr = cr((IDXGIAdapter *)ad, D3D_DRIVER_TYPE_UNKNOWN, NULL, 0, lv + first, 2, D3D11_SDK_VERSION, &dev, NULL, ctx);
    if (FAILED(hr)) { fprintf(stderr, "[openxr] D3D11CreateDevice: 0x%08lx\n", (unsigned long)hr); dev = NULL; }
    IDXGIAdapter1_Release(ad);
  }
  IDXGIFactory1_Release(f); return dev;
}

#define FN(x) PFN_##x x = NULL; if (XR_FAILED(gipa(inst, #x, (PFN_xrVoidFunction *)&x)) || !x) { fprintf(stderr, "[openxr] falta %s\n", #x); goto end; }
static unsigned __stdcall run(void *arg) {
  (void)arg;
  char path[MAX_PATH * 2]; XrInstance inst = XR_NULL_HANDLE; XrSession ses = XR_NULL_HANDLE; XrSpace space = XR_NULL_HANDLE; XrSwapchain sc = XR_NULL_HANDLE;
  ID3D11Device *dev = NULL; ID3D11DeviceContext *ctx = NULL; XrSwapchainImageD3D11KHR img[8]; uint32_t nimg = 0; int sw = 0, sh = 0;
  uint32_t *buf = NULL; unsigned seen = 0; bool running = false, alpha = false;
  PFN_xrGetInstanceProcAddr gipa = NULL; PFN_xrDestroyInstance destroyInst = NULL; PFN_xrDestroySession destroySes = NULL; PFN_xrDestroySwapchain destroySc = NULL;
  memset(img, 0, sizeof img);
  if (!runtime_dll(path, sizeof path)) goto end;
  HMODULE lib = LoadLibraryExA(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
  PFN_xrNegotiateLoaderRuntimeInterface neg = lib ? (PFN_xrNegotiateLoaderRuntimeInterface)GetProcAddress(lib, "xrNegotiateLoaderRuntimeInterface") : NULL;
  if (!neg) { fprintf(stderr, "[openxr] %s: nao carregou (erro %lu)\n", path, GetLastError()); goto end; }
  XrNegotiateLoaderInfo li = { XR_LOADER_INTERFACE_STRUCT_LOADER_INFO, XR_LOADER_INFO_STRUCT_VERSION, sizeof li, 1, 1, XR_MAKE_VERSION(1, 0, 0), XR_MAKE_VERSION(1, 0x3ff, 0xfff) };
  XrNegotiateRuntimeRequest rq = { XR_LOADER_INTERFACE_STRUCT_RUNTIME_REQUEST, XR_RUNTIME_INFO_STRUCT_VERSION, sizeof rq, 0, 0, NULL };
  TRY(neg, &li, &rq); gipa = rq.getInstanceProcAddr; if (!gipa) goto end;
  FN(xrCreateInstance)
  static const char *const ext[] = { XR_KHR_D3D11_ENABLE_EXTENSION_NAME };
  XrInstanceCreateInfo ci = { XR_TYPE_INSTANCE_CREATE_INFO }; strcpy(ci.applicationInfo.applicationName, "Tap Battle");
  ci.applicationInfo.apiVersion = XR_MAKE_VERSION(1, 0, 34); ci.enabledExtensionCount = 1; ci.enabledExtensionNames = ext;
  TRY(xrCreateInstance, &ci, &inst);
  gipa(inst, "xrDestroyInstance", (PFN_xrVoidFunction *)&destroyInst); gipa(inst, "xrDestroySession", (PFN_xrVoidFunction *)&destroySes);
  gipa(inst, "xrDestroySwapchain", (PFN_xrVoidFunction *)&destroySc);
  FN(xrGetSystem) FN(xrGetD3D11GraphicsRequirementsKHR) FN(xrEnumerateEnvironmentBlendModes) FN(xrCreateSession) FN(xrCreateReferenceSpace)
  FN(xrEnumerateSwapchainFormats) FN(xrCreateSwapchain) FN(xrEnumerateSwapchainImages) FN(xrPollEvent) FN(xrBeginSession) FN(xrEndSession)
  FN(xrWaitFrame) FN(xrBeginFrame) FN(xrEndFrame) FN(xrAcquireSwapchainImage) FN(xrWaitSwapchainImage) FN(xrReleaseSwapchainImage)
  XrSystemGetInfo gi = { XR_TYPE_SYSTEM_GET_INFO }; gi.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY; XrSystemId sys = 0;
  TRY(xrGetSystem, inst, &gi, &sys);
  XrGraphicsRequirementsD3D11KHR gr = { XR_TYPE_GRAPHICS_REQUIREMENTS_D3D11_KHR }; TRY(xrGetD3D11GraphicsRequirementsKHR, inst, sys, &gr);
  if (!(dev = make_device(gr.adapterLuid, gr.minFeatureLevel, &ctx))) goto end;
  XrEnvironmentBlendMode bm[8]; uint32_t nbm = 0;
  TRY(xrEnumerateEnvironmentBlendModes, inst, sys, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 8, &nbm, bm);
  for (uint32_t i = 0; i < nbm; i++) if (bm[i] == XR_ENVIRONMENT_BLEND_MODE_ALPHA_BLEND) alpha = true;
  XrGraphicsBindingD3D11KHR gb = { XR_TYPE_GRAPHICS_BINDING_D3D11_KHR, NULL, dev };
  XrSessionCreateInfo si = { XR_TYPE_SESSION_CREATE_INFO, &gb, 0, sys }; TRY(xrCreateSession, inst, &si, &ses);
  XrReferenceSpaceCreateInfo ri = { XR_TYPE_REFERENCE_SPACE_CREATE_INFO }; ri.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL; ri.poseInReferenceSpace.orientation.w = 1.f;
  TRY(xrCreateReferenceSpace, ses, &ri, &space);
  int64_t fm[64], fmt = 0; uint32_t nf = 0; TRY(xrEnumerateSwapchainFormats, ses, 64, &nf, fm);
  for (uint32_t i = 0; i < nf && !fmt; i++) if (fm[i] == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB) fmt = fm[i];      /* as cores do jogo ja sao sRGB */
  for (uint32_t i = 0; i < nf && !fmt; i++) if (fm[i] == DXGI_FORMAT_R8G8B8A8_UNORM) fmt = fm[i];
  if (!fmt) { fprintf(stderr, "[openxr] visor sem formato RGBA8\n"); goto end; }
  InterlockedExchange(&g_pass, alpha);
  fprintf(stderr, "[openxr] visor pronto%s\n", alpha ? " (com camera/passthrough)" : "");

  while (!g_stop) {
    XrEventDataBuffer ev = { XR_TYPE_EVENT_DATA_BUFFER };
    while (xrPollEvent(inst, &ev) == XR_SUCCESS) {
      if (ev.type == XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING) goto end;
      if (ev.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED) {
        XrSessionState st = ((XrEventDataSessionStateChanged *)&ev)->state;
        if (st == XR_SESSION_STATE_READY) {
          XrSessionBeginInfo b = { XR_TYPE_SESSION_BEGIN_INFO, NULL, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO };
          TRY(xrBeginSession, ses, &b); running = true;
        } else if (st == XR_SESSION_STATE_STOPPING) { xrEndSession(ses); running = false; }
        else if (st == XR_SESSION_STATE_EXITING || st == XR_SESSION_STATE_LOSS_PENDING) goto end;
      }
      memset(&ev, 0, sizeof ev); ev.type = XR_TYPE_EVENT_DATA_BUFFER;
    }
    if (!running) { Sleep(20); continue; }
    XrFrameState fs = { XR_TYPE_FRAME_STATE }; TRY(xrWaitFrame, ses, NULL, &fs); TRY(xrBeginFrame, ses, NULL);
    int w = 0, h = 0;                                                             /* quadro novo do jogo? copia sem segurar o jogo */
    EnterCriticalSection(&g_cs);
    if (g_seq != seen && g_px) {
      if (g_w != sw || g_h != sh || !buf) { uint32_t *nb = (uint32_t *)realloc(buf, (size_t)g_w * g_h * 4); if (nb) buf = nb; }
      if (buf) { memcpy(buf, g_px, (size_t)g_w * g_h * 4); w = g_w; h = g_h; seen = g_seq; }
    }
    LeaveCriticalSection(&g_cs);
    if (w && (w != sw || h != sh)) {
      if (sc != XR_NULL_HANDLE && destroySc) destroySc(sc);
      sc = XR_NULL_HANDLE; sw = w; sh = h;
      XrSwapchainCreateInfo c = { XR_TYPE_SWAPCHAIN_CREATE_INFO }; c.usageFlags = XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT;
      c.format = fmt; c.sampleCount = 1; c.width = (uint32_t)w; c.height = (uint32_t)h; c.faceCount = c.arraySize = c.mipCount = 1;
      TRY(xrCreateSwapchain, ses, &c, &sc);
      for (int i = 0; i < 8; i++) img[i].type = XR_TYPE_SWAPCHAIN_IMAGE_D3D11_KHR;
      TRY(xrEnumerateSwapchainImages, sc, 8, &nimg, (XrSwapchainImageBaseHeader *)img);
    }
    if (w && sc != XR_NULL_HANDLE) {
      uint32_t ix = 0; XrSwapchainImageWaitInfo wi = { XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO, NULL, XR_INFINITE_DURATION };
      TRY(xrAcquireSwapchainImage, sc, NULL, &ix); TRY(xrWaitSwapchainImage, sc, &wi);
      if (ix < nimg) ID3D11DeviceContext_UpdateSubresource(ctx, (ID3D11Resource *)img[ix].texture, 0, NULL, buf, (UINT)w * 4, 0);
      TRY(xrReleaseSwapchainImage, sc, NULL);
    }
    XrCompositionLayerQuad q[2]; const XrCompositionLayerBaseHeader *ly[2]; memset(q, 0, sizeof q);
    for (int e = 0; e < 2; e++) {
      q[e].type = XR_TYPE_COMPOSITION_LAYER_QUAD; q[e].layerFlags = alpha ? XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT : 0; q[e].space = space;
      q[e].eyeVisibility = e ? XR_EYE_VISIBILITY_RIGHT : XR_EYE_VISIBILITY_LEFT; q[e].subImage.swapchain = sc;
      q[e].subImage.imageRect.offset.x = e ? sw / 2 : 0; q[e].subImage.imageRect.extent.width = sw / 2; q[e].subImage.imageRect.extent.height = sh;
      q[e].pose.orientation.w = 1.f; q[e].pose.position.z = -SCREEN_DIST; float qw = SCREEN_W * tcb_anchor_zoom();      /* arena no mundo: a tela cresce e se acompanha com a cabeca */
      q[e].size.width = qw; q[e].size.height = sw ? qw * (float)sh / (float)sw : 1.f;
      ly[e] = (const XrCompositionLayerBaseHeader *)&q[e];
    }
    XrFrameEndInfo fe = { XR_TYPE_FRAME_END_INFO }; fe.displayTime = fs.predictedDisplayTime;
    fe.environmentBlendMode = alpha && tcb_camera_mode_raw() ? XR_ENVIRONMENT_BLEND_MODE_ALPHA_BLEND : nbm ? bm[0] : XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
    fe.layerCount = fs.shouldRender && sc != XR_NULL_HANDLE ? 2 : 0; fe.layers = ly;
    TRY(xrEndFrame, ses, &fe);
  }
end:
  InterlockedExchange(&g_pass, 0);
  if (sc != XR_NULL_HANDLE && destroySc) destroySc(sc);
  if (ses != XR_NULL_HANDLE && destroySes) destroySes(ses);
  if (inst != XR_NULL_HANDLE && destroyInst) destroyInst(inst);
  if (ctx) ID3D11DeviceContext_Release(ctx);
  if (dev) ID3D11Device_Release(dev);
  free(buf); return 0;
}

static bool g_soft;
bool tcb_xr_passthrough(void) { return g_soft && g_pass != 0; }
void tcb_xr_submit(const uint32_t *px, int w, int h, bool hasAlpha) {
  if (!px || w < 16 || h < 16) return;
  g_soft = hasAlpha;
  if (!g_csOk) { InitializeCriticalSection(&g_cs); g_csOk = true; }
  EnterCriticalSection(&g_cs);
  if (w != g_w || h != g_h || !g_px) { uint32_t *n = (uint32_t *)realloc(g_px, (size_t)w * h * 4); if (n) { g_px = n; g_w = w; g_h = h; } }
  if (g_px && g_w == w && g_h == h) { memcpy(g_px, px, (size_t)w * h * 4); g_seq++; }
  LeaveCriticalSection(&g_cs);
  if (!g_th) { g_stop = 0; g_th = (HANDLE)_beginthreadex(NULL, 0, run, NULL, 0, NULL); }
}
void tcb_xr_stop(void) {
  if (!g_th) return;
  InterlockedExchange(&g_stop, 1); WaitForSingleObject(g_th, 3000); CloseHandle(g_th); g_th = NULL; g_soft = false;
}
#else
bool tcb_xr_available(void) { return false; }
bool tcb_xr_passthrough(void) { return false; }
void tcb_xr_submit(const uint32_t *px, int w, int h, bool hasAlpha) { (void)px; (void)w; (void)h; (void)hasAlpha; }
void tcb_xr_stop(void) {}
#endif
