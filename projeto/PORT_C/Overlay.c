/* j2c v4: Overlay */
#include "j2c_all.h"

void Overlay___init(Overlay *self, Activity * a, Nav * nav) {
    if (!self) return;
    (self->activity = a);
    (self->root = FrameLayout_new());
    View_setBackgroundColor(self->root, 4278190080);
    View_setClickable(self->root, true);
    J2C_TODO("API externa sem esse metodo", "FrameLayout.setFocusable");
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

/* parcial: 1 TODO */
Overlay * Overlay_create(Context * ctx, Nav * nav) {
    Activity * a = MenuKit_activityOf(ctx);
    if (((a == NULL) || J2C_TODO("metodo de objeto externo", "Activity.isFinishing"))) {
        return NULL;
    }
    return Overlay_new(a, nav);
}

/* completo: 0 TODO */
bool Overlay_isCancel(int32_t k) {
    return (((k == KeyEvent_KEYCODE_BACK) || (k == KeyEvent_KEYCODE_ESCAPE)) || (k == KeyEvent_KEYCODE_BUTTON_B));
}

/* parcial: 6 TODO */
void Overlay_show(Overlay *self) {
    if (self->shown) {
        return;
    }
    (self->shown = true);
    J2C_TODO("metodo de objeto externo", "Activity.addContentView");
    View_requestFocus(self->root);
    View_post(self->root, (Task)j2c_tramp_Task_run_0, (void *)(Overlay_anon3_new(self)));
}

/* completo: 0 TODO */
void Overlay_dismiss(Overlay *self) {
    if ((!self->shown)) {
        return;
    }
    (self->shown = false);
    ViewGroup * parent = ((ViewGroup *)(View_getParent(self->root)));
    if ((parent != NULL)) {
        ViewGroup_removeView(parent, self->root);
    }
}

