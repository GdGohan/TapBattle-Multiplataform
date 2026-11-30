/* j2c v4: MusicMenu */
#include "j2c_all.h"

const char * MusicMenu_TAG;
int32_t MusicMenu_PREVIEW_MS;
int32_t MusicMenu_FADE_IN_MS;
int32_t MusicMenu_FADE_OUT_MS;
int32_t MusicMenu_TICK_MS;
void MusicMenu___init(MusicMenu *self) {
    if (!self) return;
}

MusicMenu *MusicMenu_new(void) {
    MusicMenu *self = (MusicMenu *)J2C_OBJECT_CALLOC(1, sizeof(MusicMenu));
    if (!self) return NULL;
    self->__cls = MusicMenu_CLSID;
    MusicMenu___init(self);
    return self;
}

/* completo: 0 TODO */
void MusicMenu_show(Context * ctx, const char * current, float volume, Listener * listener) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Screen_show(Screen_new(ctx, current, volume, listener));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_ef(MusicMenu_TAG, "Falha ao abrir o menu de música", t);
                j2c_virt_onCancel_0((void *)(listener));
                j2c_virt_onClosed_0((void *)(listener));
            }
        }
    }
}

void MusicMenu__clinit(void) {
    MusicMenu_TAG = "MusicMenu";
    MusicMenu_PREVIEW_MS = 12000;
    MusicMenu_FADE_IN_MS = 300;
    MusicMenu_FADE_OUT_MS = 1000;
    MusicMenu_TICK_MS = 80;
}

