/* cam_win.c - webcam no Windows (Media Foundation). As DLLs sao carregadas em tempo de execucao: sem elas (Windows N) so nao ha camera. */
#if defined(_WIN32) && defined(AP_SDL)
#undef UUID_DEFINED       /* ap_win_compat.h esconde o UUID do Windows por causa do jogo; aqui nenhum cabecalho do jogo entra */
#define COBJMACROS
#include <initguid.h>
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <process.h>
#include <stdio.h>
#include "tcb_camera.h"

static volatile LONG g_stop; static HANDLE g_th; static bool g_front;

typedef HRESULT (WINAPI *PStartup)(ULONG, DWORD);
typedef HRESULT (WINAPI *PAttr)(IMFAttributes **, UINT32);
typedef HRESULT (WINAPI *PEnum)(IMFAttributes *, IMFActivate ***, UINT32 *);
typedef HRESULT (WINAPI *PType)(IMFMediaType **);
typedef HRESULT (WINAPI *PReader)(IMFMediaSource *, IMFAttributes *, IMFSourceReader **);
static PStartup pStartup; static PAttr pAttr; static PEnum pEnum; static PType pType; static PReader pReader;

static bool load(void) {
  static int st;
  if (!st) {
    HMODULE a = LoadLibraryA("mfplat.dll"), b = LoadLibraryA("mf.dll"), c = LoadLibraryA("mfreadwrite.dll");
    if (a) { pStartup = (PStartup)GetProcAddress(a, "MFStartup"); pAttr = (PAttr)GetProcAddress(a, "MFCreateAttributes"); pType = (PType)GetProcAddress(a, "MFCreateMediaType"); }
    if (b) pEnum = (PEnum)GetProcAddress(b, "MFEnumDeviceSources");
    if (c) pReader = (PReader)GetProcAddress(c, "MFCreateSourceReaderFromMediaSource");
    st = pStartup && pAttr && pType && pEnum && pReader ? 1 : -1;
  }
  return st > 0;
}
/* Lado em que a camera esta no aparelho: 2 = frontal, 1 = traseira, 0 = sem informacao (webcam USB). O Windows guarda o painel no _PLD da ACPI;
 * sem ele, vale o nome. */
static int side_of(IMFActivate *dev) {
  typedef DWORD (WINAPI *PLocate)(DWORD *, WCHAR *, ULONG); typedef struct { GUID g; ULONG id; } Key;
  typedef DWORD (WINAPI *PProp)(DWORD, const Key *, ULONG *, BYTE *, ULONG *, ULONG);
  static const Key PLD = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 9 };
  WCHAR *s = NULL; UINT32 l = 0; int r = 0; HMODULE m = LoadLibraryA("cfgmgr32.dll");
  PLocate loc = m ? (PLocate)GetProcAddress(m, "CM_Locate_DevNodeW") : NULL; PProp prop = m ? (PProp)GetProcAddress(m, "CM_Get_DevNode_PropertyW") : NULL;
  if (loc && prop && SUCCEEDED(IMFActivate_GetAllocatedString(dev, &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_SYMBOLIC_LINK, &s, &l)) && s) {
    WCHAR *e = wcsstr(s, L"#{"); DWORD node = 0; BYTE b[64]; ULONG n = sizeof b, type = 0;      /* "barra barra ? barra usb#vid..#serie#{guid}" -> "usb" barra "vid.." barra "serie" */
    if (e && l > 4) {
      *e = 0; for (WCHAR *c = s; *c; c++) if (*c == L'#') *c = (WCHAR)92;
      if (loc(&node, s + 4, 0) == 0 && prop(node, &PLD, &type, b, &n, 0) == 0 && n >= 16) { int panel = (b[8] >> 3) & 7; r = panel == 4 ? 2 : panel == 5 ? 1 : 0; }
    }
    CoTaskMemFree(s);
  }
  if (!r && SUCCEEDED(IMFActivate_GetAllocatedString(dev, &MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME, &s, &l)) && s) {
    _wcslwr(s); r = wcsstr(s, L"front") ? 2 : wcsstr(s, L"rear") || wcsstr(s, L"back") ? 1 : 0; CoTaskMemFree(s);
  }
  return r;
}
static HRESULT list(IMFActivate ***dev, UINT32 *n) {
  IMFAttributes *at = NULL; HRESULT hr;
  if (FAILED(hr = pStartup(MF_VERSION, 0)) || FAILED(hr = pAttr(&at, 1))) return hr;
  IMFAttributes_SetGUID(at, &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
  hr = pEnum(at, dev, n); IMFAttributes_Release(at); return hr;
}
/* Webcam USB conta como "traseira": da para apontar para qualquer lado. */
static int c_sides(void) {
  IMFActivate **dev = NULL; UINT32 n = 0; int r = 0; if (!load()) return 0;
  bool com = SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED));
  list(&dev, &n);
  for (UINT32 i = 0; i < n; i++) { r |= side_of(dev[i]) == 2 ? 2 : 1; IMFActivate_Release(dev[i]); }
  if (dev) CoTaskMemFree(dev);
  if (com) CoUninitialize();
  return r;
}
static UINT32 pick(IMFActivate **dev, UINT32 n) {
  for (UINT32 i = 0; i < n; i++) {
    if (side_of(dev[i]) == (g_front ? 2 : 1)) return i;
  }
  for (UINT32 i = 0; i < n; i++) if (side_of(dev[i]) == 0) return i;
  return 0;
}
static void read_format(IMFSourceReader *rd, int *w, int *h, int *stride) {
  IMFMediaType *t = NULL; UINT64 sz = 0; UINT32 st = 0;
  if (FAILED(IMFSourceReader_GetCurrentMediaType(rd, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &t))) return;
  if (SUCCEEDED(IMFMediaType_GetUINT64(t, &MF_MT_FRAME_SIZE, &sz))) { *w = (int)(sz >> 32); *h = (int)(sz & 0xFFFFFFFFu); }
  *stride = SUCCEEDED(IMFMediaType_GetUINT32(t, &MF_MT_DEFAULT_STRIDE, &st)) ? (int)(INT32)st : *w * 4;
  IMFMediaType_Release(t);
}
static unsigned __stdcall run(void *arg) {
  (void)arg;
  IMFAttributes *at = NULL; IMFActivate **dev = NULL; UINT32 n = 0; IMFMediaSource *src = NULL; IMFSourceReader *rd = NULL; IMFMediaType *mt = NULL;
  int w = 0, h = 0, stride = 0; DWORD vs = (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM; HRESULT hr;
  bool com = SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED));
  if (FAILED(hr = list(&dev, &n)) || n == 0) goto end;
  if (FAILED(hr = IMFActivate_ActivateObject(dev[pick(dev, n)], &IID_IMFMediaSource, (void **)&src))) goto end;
  if (FAILED(hr = pAttr(&at, 1))) goto end;
  IMFAttributes_SetUINT32(at, &MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);           /* o leitor converte MJPG/YUY2/NV12 para RGB32 */
  if (FAILED(hr = pReader(src, at, &rd)) || FAILED(hr = pType(&mt))) goto end;
  IMFMediaType_SetGUID(mt, &MF_MT_MAJOR_TYPE, &MFMediaType_Video);
  IMFMediaType_SetGUID(mt, &MF_MT_SUBTYPE, &MFVideoFormat_RGB32);
  if (FAILED(hr = IMFSourceReader_SetCurrentMediaType(rd, vs, NULL, mt))) goto end;
  read_format(rd, &w, &h, &stride);
  while (!g_stop) {
    IMFSample *sm = NULL; IMFMediaBuffer *bf = NULL; BYTE *p = NULL; DWORD fl = 0, len = 0;
    if (FAILED(hr = IMFSourceReader_ReadSample(rd, vs, 0, NULL, &fl, NULL, &sm)) || (fl & MF_SOURCE_READERF_ENDOFSTREAM)) { if (sm) IMFSample_Release(sm); break; }
    if (fl & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED) read_format(rd, &w, &h, &stride);
    if (!sm) continue;
    if (SUCCEEDED(IMFSample_ConvertToContiguousBuffer(sm, &bf))) {
      if (SUCCEEDED(IMFMediaBuffer_Lock(bf, &p, NULL, &len))) {
        int as = stride < 0 ? -stride : stride;
        if (w > 1 && h > 1 && len >= (DWORD)as * (DWORD)h)
          tcb_cam_push(CAM_FMT_BGRA, stride < 0 ? p + (size_t)as * (size_t)(h - 1) : p, stride, NULL, 0, w, h, 0, g_front);
        IMFMediaBuffer_Unlock(bf);
      }
      IMFMediaBuffer_Release(bf);
    }
    IMFSample_Release(sm);
  }
end:
  if (FAILED(hr) || n == 0) fprintf(stderr, "[camera] Media Foundation: %u camera(s), erro 0x%08lx\n", (unsigned)n, (unsigned long)hr);
  if (mt) IMFMediaType_Release(mt);
  if (rd) IMFSourceReader_Release(rd);
  if (src) { IMFMediaSource_Shutdown(src); IMFMediaSource_Release(src); }
  for (UINT32 i = 0; i < n; i++) IMFActivate_Release(dev[i]);
  if (dev) CoTaskMemFree(dev);
  if (at) IMFAttributes_Release(at);
  if (com) CoUninitialize();
  return 0;
}
static bool c_open(bool front) {
  if (!load()) return false;
  g_stop = 0; g_front = front;
  g_th = (HANDLE)_beginthreadex(NULL, 0, run, NULL, 0, NULL);
  return g_th != NULL;
}
static void c_close(void) {
  InterlockedExchange(&g_stop, 1);
  if (g_th) { WaitForSingleObject(g_th, 2000); CloseHandle(g_th); g_th = NULL; }
}
static const TcbCamDriver D = { "webcam", c_open, c_close, NULL, c_sides };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
