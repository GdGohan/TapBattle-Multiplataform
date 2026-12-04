/* j2c v4: SketchwareUtil */
#include "j2c_all.h"

int32_t SketchwareUtil_TOP;
int32_t SketchwareUtil_CENTER;
int32_t SketchwareUtil_BOTTOM;
void SketchwareUtil___init(SketchwareUtil *self) {
    if (!self) return;
}

SketchwareUtil *SketchwareUtil_new(void) {
    SketchwareUtil *self = (SketchwareUtil *)J2C_OBJECT_CALLOC(1, sizeof(SketchwareUtil));
    if (!self) return NULL;
    self->__cls = SketchwareUtil_CLSID;
    SketchwareUtil___init(self);
    return self;
}

/* parcial: 6 TODO */
void SketchwareUtil_CustomToast(Context * context, const char * str, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5) {
    Toast * makeText = Toast_makeText(context, str, 0);
    View * view = J2C_TODO("API externa sem esse metodo", "Toast.getView");
    TextView * textView = ((TextView *)(View_findViewById(view, 0x0102000b)));
    TextView_setTextSize(textView, i2);
    TextView_setTextColor(textView, i);
    TextView_setGravity(textView, 17);
    GradientDrawable * gradientDrawable = GradientDrawable_new();
    GradientDrawable_setColor(gradientDrawable, i3);
    GradientDrawable_setCornerRadius(gradientDrawable, i4);
    J2C_TODO("API externa sem esse metodo", "View.setBackgroundDrawable");
    View_setPadding(view, 15, 10, 15, 10);
    J2C_TODO("API externa sem esse metodo", "View.setElevation");
    switch (i5) {
    case 1:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    case 2:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    case 3:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    }
    Toast_show(makeText);
}

/* parcial: 8 TODO */
void SketchwareUtil_CustomToastWithIcon(Context * context, const char * str, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5, int32_t i6) {
    Toast * makeText = Toast_makeText(context, str, 0);
    View * view = J2C_TODO("API externa sem esse metodo", "Toast.getView");
    TextView * textView = ((TextView *)(View_findViewById(view, 0x0102000b)));
    TextView_setTextSize(textView, i2);
    TextView_setTextColor(textView, i);
    J2C_TODO("API externa sem esse metodo", "TextView.setCompoundDrawablesWithIntrinsicBounds");
    TextView_setGravity(textView, 17);
    J2C_TODO("API externa sem esse metodo", "TextView.setCompoundDrawablePadding");
    GradientDrawable * gradientDrawable = GradientDrawable_new();
    GradientDrawable_setColor(gradientDrawable, i3);
    GradientDrawable_setCornerRadius(gradientDrawable, i4);
    J2C_TODO("API externa sem esse metodo", "View.setBackgroundDrawable");
    View_setPadding(view, 10, 10, 10, 10);
    J2C_TODO("API externa sem esse metodo", "View.setElevation");
    switch (i5) {
    case 1:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    case 2:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    case 3:
        J2C_TODO("API externa sem esse metodo", "Toast.setGravity");
        break;
    }
    Toast_show(makeText);
}

/* completo: 0 TODO */
void SketchwareUtil_sortListMap(J2CList * arrayList, const char * str, bool z, bool z2) {
    J2CList_sortCmp(arrayList, (J2CCmpFn)Sk_compare, (void *)Sk_new(z, str, z2), J2C_K_PTR);
}

/* parcial: 9 TODO */
void SketchwareUtil_CropImage(Activity * activity, const char * str, int32_t i) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Intent * intent = J2C_TODO("new de classe externa", "Intent");
    J2C_TODO("metodo de objeto externo", "Intent.setDataAndType");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Intent.putExtra");
    J2C_TODO("metodo de objeto externo", "Activity.startActivityForResult");
}

/* completo: 0 TODO */
bool SketchwareUtil_isConnected(Context * context) {
    NetworkInfo * activeNetworkInfo = ConnectivityManager_getActiveNetworkInfo(((ConnectivityManager *)(Context_getSystemService(context, "connectivity"))));
    return ((activeNetworkInfo != NULL) && j2c_virt_isConnected_0((void *)(activeNetworkInfo)));
}

/* parcial: 1 TODO */
const char * SketchwareUtil_copyFromInputStream(InputStream * inputStream) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * byteArrayOutputStream = ByteArrayOutputStream_new();
            int8_t * bArr = J2C_NEWARR(int8_t, 1024);
            while (true) {
                {
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_IOException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        int32_t read = InputStream_readArray(inputStream, bArr);
                        if ((read == (-1))) {
                            {
                            J2C_ex_pop(&j2c_tf2);
                            break;
                            }
                        }
                        ByteArrayOutputStream_write(byteArrayOutputStream, bArr, 0, read);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_IOException)) {
                            void * e = j2c_te2;
                            (void)e;
                        }
                    }
                }
                }
            }
            ByteArrayOutputStream_close(byteArrayOutputStream);
            InputStream_close(inputStream);
            const char * j2c_return_3 = J2C_TODO("API externa sem esse metodo", "ByteArrayOutputStream.toString");
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* parcial: 1 TODO */
void SketchwareUtil_hideKeyboard(Context * context) {
    J2C_TODO("metodo de objeto externo", "InputMethodManager.toggleSoftInput");
}

/* parcial: 1 TODO */
void SketchwareUtil_showKeyboard(Context * context) {
    J2C_TODO("metodo de objeto externo", "InputMethodManager.toggleSoftInput");
}

/* completo: 0 TODO */
void SketchwareUtil_showMessage(Context * context, const char * str) {
    Toast_show(Toast_makeText(context, str, 0));
}

/* completo: 0 TODO */
int32_t SketchwareUtil_getLocationX(View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[0];
}

/* completo: 0 TODO */
int32_t SketchwareUtil_getLocationY(View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[1];
}

/* parcial: 2 TODO */
int32_t SketchwareUtil_getRandom(int32_t i, int32_t i2) {
    return (J2C_TODO("metodo de objeto externo", "Random.nextInt") + i);
}

/* parcial: 1 TODO */
J2CList * SketchwareUtil_getCheckedItemPositionsToArray(ListView * listView) {
    J2CList * arrayList = J2CList_new();
    SparseBooleanArray * checkedItemPositions = J2C_TODO("API externa sem esse metodo", "ListView.getCheckedItemPositions");
    for (int32_t i = 0; (i < SparseBooleanArray_size(checkedItemPositions)); (i++)) {
        {
        if (SparseBooleanArray_valueAt(checkedItemPositions, i)) {
            {
            J2CList_add(arrayList, J2C_boxd(SparseBooleanArray_keyAt(checkedItemPositions, i)));
            }
        }
        }
    }
    return arrayList;
}

/* parcial: 1 TODO */
float SketchwareUtil_getDip(Context * context, int32_t i) {
    return TypedValue_applyDimension(1, i, ap_displayMetrics());
}

/* parcial: 1 TODO */
int32_t SketchwareUtil_getDisplayWidthPixels(Context * context) {
    return ap_displayMetrics()->widthPixels;
}

/* parcial: 1 TODO */
int32_t SketchwareUtil_getDisplayHeightPixels(Context * context) {
    return ap_displayMetrics()->heightPixels;
}

/* parcial: 2 TODO */
void SketchwareUtil_getAllKeysFromMap(J2CMap * map, J2CList * arrayList) {
    if ((arrayList != NULL)) {
        {
        J2CList_clear(arrayList);
        if (((map != NULL) && (J2CMap_size(map) >= 1))) {
            {
            J2CIter * it = J2C_TODO("metodo de objeto sem tipo", "iterator");
            while (J2CIter_hasNext(it)) {
                {
                J2CList_add(arrayList, (void *)(J2C_TODO("metodo de objeto externo", "Object.getKey")));
                }
            }
            }
        }
        }
    }
}

void SketchwareUtil__clinit(void) {
    SketchwareUtil_TOP = 1;
    SketchwareUtil_CENTER = 2;
    SketchwareUtil_BOTTOM = 3;
}

