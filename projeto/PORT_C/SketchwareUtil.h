/* j2c v4: SketchwareUtil (de SketchwareUtil.java) */
#ifndef J2C_SKETCHWAREUTIL_H
#define J2C_SKETCHWAREUTIL_H

typedef struct SketchwareUtil {
    int32_t __cls;
} SketchwareUtil;

extern int32_t SketchwareUtil_TOP;
extern int32_t SketchwareUtil_CENTER;
extern int32_t SketchwareUtil_BOTTOM;

void SketchwareUtil___init(SketchwareUtil *self);
SketchwareUtil *SketchwareUtil_new(void);
void SketchwareUtil_CustomToast(Context * context, const char * str, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5);
void SketchwareUtil_CustomToastWithIcon(Context * context, const char * str, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, int32_t i6);
void SketchwareUtil_sortListMap(J2CList * arrayList, const char * str, bool z, bool z2);
void SketchwareUtil_CropImage(Activity * activity, const char * str, int32_t i);
bool SketchwareUtil_isConnected(Context * context);
const char * SketchwareUtil_copyFromInputStream(InputStream * inputStream);
void SketchwareUtil_hideKeyboard(Context * context);
void SketchwareUtil_showKeyboard(Context * context);
void SketchwareUtil_showMessage(Context * context, const char * str);
int32_t SketchwareUtil_getLocationX(View * view);
int32_t SketchwareUtil_getLocationY(View * view);
int32_t SketchwareUtil_getRandom(int32_t i, int32_t i2);
J2CList * SketchwareUtil_getCheckedItemPositionsToArray(ListView * listView);
float SketchwareUtil_getDip(Context * context, int32_t i);
int32_t SketchwareUtil_getDisplayWidthPixels(Context * context);
int32_t SketchwareUtil_getDisplayHeightPixels(Context * context);
void SketchwareUtil_getAllKeysFromMap(J2CMap * map, J2CList * arrayList);
void SketchwareUtil__clinit(void);
#endif
