/* j2c v4: GamePad */
#include "j2c_all.h"

void GamePad___init(GamePad *self, Controller * var1) {
    if (!self) return;
    (self->this$0 = var1);
    (self->buttonObj = J2C_NEWARR(ButtonObject *, 10));
    for (int32_t var2 = 0; (var2 < 10); (++var2)) {
        {
        (self->buttonObj[var2] = ButtonObject_new(self->j2c_outer, var1));
        }
    }
    (self->buttonCount = 0);
}

GamePad *GamePad_new(Controller *j2c_outer, Controller * var1) {
    GamePad *self = (GamePad *)J2C_OBJECT_CALLOC(1, sizeof(GamePad));
    if (!self) return NULL;
    self->__cls = GamePad_CLSID;
    self->j2c_outer = j2c_outer;
    GamePad___init(self, var1);
    return self;
}

