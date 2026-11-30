/* j2c v4: smap */
#include "j2c_all.h"

void smap___init(smap *self) {
    if (!self) return;
}

smap *smap_new(void) {
    smap *self = (smap *)J2C_OBJECT_CALLOC(1, sizeof(smap));
    if (!self) return NULL;
    self->__cls = smap_CLSID;
    self->_timer = Timer_new();
    self->detectm = J2CList_new();
    self->detectmusic = "";
    self->playing = 0.0;
    self->song = 0.0;
    self->song2 = "";
    self->song4 = J2CMap_new();
    self->song5 = false;
    self->test2cache = "";
    self->testcache = false;
    smap___init(self);
    return self;
}

/* parcial: 84 TODO */
void smap_initialize(smap *self, Bundle * bundle) {
    (self->linear2 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button1 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button2 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button3 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button4 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button5 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->linear5 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->linear4 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button16 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button17 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button18 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button19 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button20 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->seekbar1 = ((SeekBar *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button10 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button11 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button12 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button13 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button14 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button15 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->nm = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    View_setOnClickListener(self->nm, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon1_new(self)));
    View_setOnClickListener(self->button1, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon2_new(self)));
    View_setOnClickListener(self->button2, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon3_new(self)));
    View_setOnClickListener(self->button3, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon4_new(self)));
    View_setOnClickListener(self->button4, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon5_new(self)));
    View_setOnClickListener(self->button5, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon6_new(self)));
    View_setOnClickListener(self->button16, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon7_new(self)));
    View_setOnClickListener(self->button17, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon8_new(self)));
    View_setOnClickListener(self->button18, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon9_new(self)));
    View_setOnClickListener(self->button19, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon10_new(self)));
    View_setOnClickListener(self->button20, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon11_new(self)));
    SeekBar_setOnSeekBarChangeListener(self->seekbar1, (OnSeekBarChangeCb)j2c_tramp_OnSeekBarChangeCb_onProgressChanged_3, (void *)(smap_anon12_new(self)));
    View_setOnClickListener(self->button10, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon13_new(self)));
    View_setOnClickListener(self->button11, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon14_new(self)));
    View_setOnClickListener(self->button12, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon15_new(self)));
    View_setOnClickListener(self->button13, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon16_new(self)));
    View_setOnClickListener(self->button14, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon17_new(self)));
    View_setOnClickListener(self->button15, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(smap_anon18_new(self)));
}

/* completo: 0 TODO */
void smap_initializeLogic(smap *self) {
}

/* completo: 0 TODO */
void smap__MediaPSet(smap *self) {
}

/* completo: 0 TODO */
void smap__MediaPlayer(smap *self) {
}

/* parcial: 2 TODO */
J2CList * smap_getCheckedItemPositionsToArray(smap *self, ListView * listView) {
    J2CList * arrayList = J2CList_new();
    SparseBooleanArray * checkedItemPositions = J2C_TODO("API externa sem esse metodo", "ListView.getCheckedItemPositions");
    for (int32_t i = 0; (i < SparseBooleanArray_size(checkedItemPositions)); (i++)) {
        {
        if (SparseBooleanArray_valueAt(checkedItemPositions, i)) {
            {
            J2CList_add(arrayList, J2C_boxd(J2C_TODO("Java boxed static API", "Double.valueOf")));
            }
        }
        }
    }
    return arrayList;
}

/* parcial: 2 TODO */
float smap_getDip(smap *self, int32_t i) {
    return TypedValue_applyDimension(1, ((float)(i)), J2C_TODO("metodo de objeto sem tipo", "getDisplayMetrics"));
}

/* parcial: 3 TODO */
int32_t smap_getDisplayHeightPixels(smap *self) {
    return J2C_TODO("campo de objeto sem tipo", "heightPixels");
}

/* parcial: 3 TODO */
int32_t smap_getDisplayWidthPixels(smap *self) {
    return J2C_TODO("campo de objeto sem tipo", "widthPixels");
}

/* completo: 0 TODO */
int32_t smap_getLocationX(smap *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[0];
}

/* completo: 0 TODO */
int32_t smap_getLocationY(smap *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[1];
}

/* parcial: 2 TODO */
int32_t smap_getRandom(smap *self, int32_t i, int32_t i2) {
    return (J2C_TODO("metodo de objeto externo", "Random.nextInt") + i);
}

/* parcial: 5 TODO */
void smap_onCreate(smap *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "setContentView");
    smap_initialize(self, bundle);
    smap_initializeLogic(self);
}

/* parcial: 7 TODO */
void smap_onStop(smap *self) {
    J2C_TODO("super sem base traduzida");
    if (self->song5) {
        {
        (self->song5 = false);
        MediaPlayer_pause(self->mp);
        J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
        return;
        }
    }
    (self->song5 = false);
    File * file = File_new2(J2C_TODO("metodo desconhecido", "getCacheDir"), "bgm_00.ogg");
    if ((!File_exists(file))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                InputStream * open = J2C_TODO("metodo de objeto sem tipo", "open");
                FileOutputStream * fileOutputStream = FileOutputStream_new(file);
                int8_t * bArr = J2C_NEWARR(int8_t, 1024);
                while (true) {
                    {
                    int32_t read = InputStream_readArray(open, bArr);
                    if ((read == (-1))) {
                        {
                        break;
                        }
                    }
                    OutputStream_write(((OutputStream *)(fileOutputStream)), bArr, 0, read);
                    }
                }
                InputStream_close(open);
                FileOutputStream_close(fileOutputStream);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    (file = AndroidData_getFile(self, "bgm_00.ogg"));
                }
            }
        }
        }
    }
    (self->mp = MediaPlayer_create(J2C_TODO("metodo desconhecido", "getApplicationContext"), Uri_fromFile(File_new(File_getAbsolutePath(file)))));
    MediaPlayer_start(self->mp);
    MediaPlayer_reset(self->mp);
    J2C_TODO("API externa sem esse metodo", "SeekBar.setProgress");
}

/* parcial: 1 TODO */
void smap_showMessage(smap *self, const char * str) {
    Toast_show(Toast_makeText(J2C_TODO("metodo desconhecido", "getApplicationContext"), str, 0));
}

