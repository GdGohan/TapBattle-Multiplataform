/* j2c v4: ExtraModes_anon1 */
#include "j2c_all.h"

void ExtraModes_anon1___init(ExtraModes_anon1 *self) {
    if (!self) return;
}

ExtraModes_anon1 *ExtraModes_anon1_new(void) {
    ExtraModes_anon1 *self = (ExtraModes_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon1));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon1_CLSID;
    ExtraModes_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
bool ExtraModes_anon1_onKey(ExtraModes_anon1 *self, DialogInterface * di, int32_t keyCode, KeyEvent * ev) {
    if ((keyCode != KeyEvent_KEYCODE_BACK)) {
        return false;
    }
    if ((KeyEvent_getAction(ev) == KeyEvent_ACTION_UP)) {
        ExtraModes_onBack();
    }
    return true;
}

