/* j2c v4: MenuStage */
#include "j2c_all.h"

const char * MenuStage_TAG;
int32_t MenuStage_iBackNoS;
bool MenuStage_mshow3;
Gate * MenuStage_gate;
void MenuStage___init(MenuStage *self) {
    if (!self) return;
}

MenuStage *MenuStage_new(void) {
    MenuStage *self = (MenuStage *)J2C_OBJECT_CALLOC(1, sizeof(MenuStage));
    if (!self) return NULL;
    self->__cls = MenuStage_CLSID;
    MenuStage___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuStage_await(void) {
    Gate_await(MenuStage_gate);
}

/* completo: 0 TODO */
void MenuStage_MBackno(Context * context) {
    (MenuStage_iBackNoS = (-1));
    (MenuStage_mshow3 = true);
    Gate_begin(MenuStage_gate);
    MenuKit_runOnUi(MenuStage_anon1_new(context));
}

/* completo: 0 TODO */
void MenuStage_complete(int32_t stageId) {
    (MenuStage_iBackNoS = stageId);
    (MenuStage_mshow3 = false);
    Gate_end(MenuStage_gate);
}

void MenuStage__clinit(void) {
    MenuStage_TAG = "MenuStage";
    MenuStage_iBackNoS = (-1);
    MenuStage_mshow3 = true;
    MenuStage_gate = Gate_new();
}

