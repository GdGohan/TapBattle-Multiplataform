/* j2c v4: Overlay */
#include "j2c_all.h"

void Overlay___init(Overlay *self, Activity * a, Nav * nav) {
    if (!self) return;
    (self->activity = a);
    (self->root = FrameLayout_new());
    View_setBackgroundColor(self->root, 4278190080);
    View_setClickable(self->root, true);
    View_setFocusable(self->root, true);
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setFocusableInTouchMode");
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setDescendantFocusability");
    View_setOnKeyListener(self->root, (OnViewKeyCb)j2c_tramp_OnViewKeyCb_onKey_3, (void *)(Overlay_anon1_new(self, nav)));
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setOnGenericMotionListener");
}

Overlay *Overlay_new(Activity * a, Nav * nav) {
    Overlay *self = (Overlay *)J2C_OBJECT_CALLOC(1, sizeof(Overlay));
    if (!self) return NULL;
    self->__cls = Overlay_CLSID;
    Overlay___init(self, a, nav);
    return self;
}

Overlay * Overlay_create(Context * ctx, Nav * nav) {
    (void)ctx;
    /* MusicMenu/Picker/MenuStage montam a tela com Views/Drawables proprios (FxView, Slant, EqView...) que o toolkit de UI ainda nao cobre por inteiro:
     * abrir a camada hoje corrompe o heap. NULL = o menu cancela sozinho (comportamento anterior). TCB_MENUKIT=1 liga para desenvolvimento. */
    if (getenv("TCB_MENUKIT") == NULL) {
        return NULL;
    }
    return Overlay_new(NULL, nav);
}

/* completo: 0 TODO */
bool Overlay_isCancel(int32_t k) {
    return (((k == KeyEvent_KEYCODE_BACK) || (k == KeyEvent_KEYCODE_ESCAPE)) || (k == KeyEvent_KEYCODE_BUTTON_B));
}

/* Camada em tela cheia: vira um Dialog FULLSCREEN sem escurecer, na sobreposicao de UI. O Dialog fica guardado em `activity` (campo sem uso aqui). */
void Overlay_show(Overlay *self) {
    if (self->shown) {
        return;
    }
    (self->shown = true);
    Dialog * d = Dialog_new(NULL);
    Window_addFlags(Dialog_getWindow(d), 1024);
    Dialog_setContentView(d, self->root);
    Dialog_setCancelable(d, false);
    Dialog_show(d);
    (self->activity = (Activity *)d);
    View_requestFocus(self->root);
    View_post(self->root, (Task)j2c_tramp_Task_run_0, (void *)(Overlay_anon3_new(self)));
}

void Overlay_dismiss(Overlay *self) {
    if ((!self->shown)) {
        return;
    }
    (self->shown = false);
    if ((self->activity != NULL)) {
        Dialog * d = (Dialog *)self->activity;
        (self->activity = NULL);
        Dialog_dismiss(d);
    }
}

