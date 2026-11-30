#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a,b,e) (fabsf((float)(a)-(float)(b)) <= (e))
static void wr(const char *p, const char *t) { FILE *f = fopen(p, "wb"); fputs(t, f); fclose(f); }
int main(void) {
  system("rm -rf /tmp/apsys && mkdir -p /tmp/apsys");
  Context *c = Context_new("/tmp/apsys/app", "com.gdgohan.tapbattle.apk");
  DisplayMetrics dm; Context_getDisplayMetrics(c, &dm); CHECK(dm.widthPixels == 480 && dm.heightPixels == 272 && dm.density == 1.f);
  Display_configure(0, 0, 2.f); Context_getDisplayMetrics(c, &dm); CHECK(dm.density == 2.f && dm.densityDpi == 320);
  CHECK(NEAR(TypedValue_applyDimension(TypedValue_COMPLEX_UNIT_DIP, 10, &dm), 20, 1e-4f) && NEAR(TypedValue_applyDimension(TypedValue_COMPLEX_UNIT_PX, 10, &dm), 10, 1e-4f) && NEAR(TypedValue_applyDimension(TypedValue_COMPLEX_UNIT_IN, 1, &dm), 320, 1e-3f));
  CHECK(Context_getOrientation(c) == Configuration_ORIENTATION_LANDSCAPE && UiModeManager_getCurrentModeType() != Configuration_UI_MODE_TYPE_TELEVISION && !KeyguardManager_inKeyguardRestrictedInputMode());
  Vibrator_vibrate(50); CHECK(!Vibrator_hasVibrator());
  CHECK(Runtime_maxMemory() > 0 && Runtime_availableProcessors() == 1 && Process_myPid() > 0);
  CHECK(Context_checkSelfPermission(c, "android.permission.WRITE_EXTERNAL_STORAGE") == PackageManager_PERMISSION_GRANTED);
  Context_setVersion("2.5", 25); PackageInfo pi; Context_getPackageInfo(c, &pi); CHECK(!strcmp(pi.versionName, "2.5") && pi.versionCode == 25 && !strcmp(pi.packageName, "com.gdgohan.tapbattle.apk"));
  CHECK(Context_getSystemService(c, Context_STORAGE_SERVICE) != NULL && Context_getSystemService(c, Context_INPUT_SERVICE) != NULL && Context_getSystemService(c, "download") == NULL);
  int ids[4]; int n = InputManager_getInputDeviceIds(ids, 4); InputDevice dev; CHECK(n == 1 && InputManager_getInputDevice(ids[0], &dev) && (dev.sources & InputDevice_SOURCE_GAMEPAD) == InputDevice_SOURCE_GAMEPAD && (dev.sources & InputDevice_SOURCE_JOYSTICK) == InputDevice_SOURCE_JOYSTICK && !InputManager_getInputDevice(9, &dev));
  InputManager_getInputDevice(1, &dev); InputDevice_MotionRange r; CHECK(InputDevice_getMotionRange(&dev, MotionEvent_AXIS_X, dev.sources, &r) && r.min == -1 && r.max == 1 && r.flat > 0 && !InputDevice_getMotionRange(&dev, MotionEvent_AXIS_Z, dev.sources, &r));
  /* Fs */
  Fs_mkdirs("/tmp/apsys/a/b/c"); CHECK(Fs_isDirectory("/tmp/apsys/a/b/c") && Fs_mkdirs("/tmp/apsys/a/b/c"));
  wr("/tmp/apsys/a/f1.txt", "um"); wr("/tmp/apsys/a/b/f2.txt", "doisdois"); wr("/tmp/apsys/a/b/c/f3.txt", "x");
  CHECK(Fs_length("/tmp/apsys/a/b/f2.txt") == 8 && Fs_length("/tmp/apsys/nada") == -1 && Fs_exists("/tmp/apsys/a/f1.txt") && !Fs_isDirectory("/tmp/apsys/a/f1.txt"));
  CHECK(Fs_copyDirectory("/tmp/apsys/a", "/tmp/apsys/copia") && Fs_length("/tmp/apsys/copia/b/f2.txt") == 8 && Fs_exists("/tmp/apsys/copia/b/c/f3.txt"));
  int cnt; char **l = Fs_list("/tmp/apsys/copia", &cnt); CHECK(cnt == 2 && !strcmp(l[0], "b") && !strcmp(l[1], "f1.txt")); AssetManager_freeList(l, cnt);
  CHECK(Fs_copyFile("/tmp/apsys/a/f1.txt", "/tmp/apsys/novo/dir/f1.txt") && Fs_length("/tmp/apsys/novo/dir/f1.txt") == 2);          /* cria pais */
  CHECK(Fs_moveFile("/tmp/apsys/novo/dir/f1.txt", "/tmp/apsys/mov/x.txt") && !Fs_exists("/tmp/apsys/novo/dir/f1.txt") && Fs_exists("/tmp/apsys/mov/x.txt"));
  CHECK(Fs_moveDirectory("/tmp/apsys/copia", "/tmp/apsys/dest") && !Fs_exists("/tmp/apsys/copia") && Fs_exists("/tmp/apsys/dest/b/c/f3.txt"));
  CHECK(Fs_isDirectoryNotEmpty("/tmp/apsys/dest") && !Fs_isDirectoryNotEmpty("/tmp/apsys/a/b/c") == false);
  CHECK(!Fs_delete("/tmp/apsys/dest") && Fs_deleteRecursive("/tmp/apsys/dest") && !Fs_exists("/tmp/apsys/dest"));
  char j[64]; CHECK(!strcmp(Fs_join(j, sizeof j, "ms0:/PSP", "/GAME"), "ms0:/PSP/GAME") && !strcmp(Fs_join(j, sizeof j, "a/", "b"), "a/b"));
  /* Uri / content / fd */
  Uri u = Uri_fromFile("/tmp/apsys/a/f1.txt"); FILE *f = ContentResolver_openInputStream(&u); char buf[8] = {0}; CHECK(f && fread(buf, 1, 7, f) == 2 && !strcmp(buf, "um")); fclose(f);
  Uri cu = Uri_parse("content://media/external/video/media"); CHECK(ContentResolver_openInputStream(&cu) == NULL); Uri w = ContentUris_withAppendedId(&cu, 42); CHECK(!strcmp(Uri_toString(&w), "content://media/external/video/media/42"));
  Uri o = Uri_fromFile("/tmp/apsys/out.txt"); f = ContentResolver_openOutputStream(&o, false); fputs("abc", f); fclose(f); f = ContentResolver_openOutputStream(&o, true); fputs("def", f); fclose(f); CHECK(Fs_length("/tmp/apsys/out.txt") == 6);
  AssetFileDescriptor fd; CHECK(AssetFileDescriptor_fromPath("/tmp/apsys/a/b/f2.txt", &fd) && fd.length == 8 && fd.startOffset == 0); AssetFileDescriptor_close(&fd);
  /* FileAccessHelper -> cache (armazenamento externo = ./sdcard no host) */
  system("rm -rf ./sdcard && mkdir -p ./sdcard/Documents/TFTB/sub && echo v > ./sdcard/Documents/TFTB/Video.dac && echo s > ./sdcard/Documents/TFTB/sub/a.bin");
  CHECK(FileAccess_copyFileFromPublicPath(c, "Documents/TFTB/Video.dac")); char p[600]; Fs_join(p, sizeof p, Context_getCacheDir(c), "Video.dac"); CHECK(Fs_exists(p));
  CHECK(FileAccess_copyFolderFromPublicPath(c, "Documents/TFTB")); Fs_join(p, sizeof p, Context_getCacheDir(c), "Documents/TFTB/sub/a.bin"); CHECK(Fs_exists(p));
  CHECK(!FileAccess_copyFileFromPublicPath(c, "Documents/TFTB/naoexiste")); system("rm -rf ./sdcard");
  printf("%d verificacoes, %d falhas\n", checks, fails); return fails != 0;
}
