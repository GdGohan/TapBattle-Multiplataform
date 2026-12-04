/* cam_android.c - camera do celular: a captura fica em TcbCamera.java (platforms/android/java), que entrega NV21 por onFrame. */
#ifdef __ANDROID__
#include <jni.h>
#include <SDL.h>
#include "tcb_camera.h"

static jclass g_cls;
static JNIEnv *env_class(void) {
  JNIEnv *e = (JNIEnv *)SDL_AndroidGetJNIEnv(); if (!e) return NULL;
  if (!g_cls) {
    jclass c = (*e)->FindClass(e, "org/libsdl/app/TcbCamera");
    if ((*e)->ExceptionCheck(e)) (*e)->ExceptionClear(e);
    if (!c) return NULL;
    g_cls = (jclass)(*e)->NewGlobalRef(e, c); (*e)->DeleteLocalRef(e, c);
  }
  return e;
}
static bool c_open(bool front) {
  JNIEnv *e = env_class(); if (!e) return false;
  jobject act = (jobject)SDL_AndroidGetActivity();
  jmethodID m = (*e)->GetStaticMethodID(e, g_cls, "open", "(Landroid/app/Activity;Z)Z");
  bool ok = m && act && (*e)->CallStaticBooleanMethod(e, g_cls, m, act, (jboolean)front);
  if ((*e)->ExceptionCheck(e)) { (*e)->ExceptionClear(e); ok = false; }
  if (act) (*e)->DeleteLocalRef(e, act);
  return ok;
}
static void call(const char *name) {
  JNIEnv *e = env_class(); if (!e) return;
  jmethodID m = (*e)->GetStaticMethodID(e, g_cls, name, "()V"); if (m) (*e)->CallStaticVoidMethod(e, g_cls, m);
  if ((*e)->ExceptionCheck(e)) (*e)->ExceptionClear(e);
}
static void c_close(void) { call("close"); }
static void c_poll(void) { static int n; if (++n % 30 == 0) call("retry"); }        /* a permissao chega depois do pedido; tambem gira com o aparelho */

JNIEXPORT void JNICALL Java_org_libsdl_app_TcbCamera_onFrame(JNIEnv *e, jclass c, jbyteArray data, jint w, jint h, jint rot, jboolean mirror) {
  (void)c;
  if ((*e)->GetArrayLength(e, data) < w * h * 3 / 2) return;
  const uint8_t *p = (const uint8_t *)(*e)->GetPrimitiveArrayCritical(e, data, NULL); if (!p) return;
  tcb_cam_push(CAM_FMT_NV21, p, w, p + (size_t)w * (size_t)h, w, w, h, rot, mirror);
  (*e)->ReleasePrimitiveArrayCritical(e, data, (void *)p, JNI_ABORT);
}
static int c_sides(void) {
  JNIEnv *e = env_class(); if (!e) return 0;
  jmethodID m = (*e)->GetStaticMethodID(e, g_cls, "sides", "()I"); int r = m ? (int)(*e)->CallStaticIntMethod(e, g_cls, m) : 0;
  if ((*e)->ExceptionCheck(e)) { (*e)->ExceptionClear(e); r = 0; }
  return r;
}
static const TcbCamDriver D = { "android", c_open, c_close, c_poll, c_sides };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
