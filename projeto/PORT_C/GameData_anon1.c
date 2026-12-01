/* j2c v4: GameData_anon1 */
#include "j2c_all.h"

void GameData_anon1___init(GameData_anon1 *self) {
    if (!self) return;
}

GameData_anon1 *GameData_anon1_new(GameData *j2c_outer) {
    GameData_anon1 *self = (GameData_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(GameData_anon1));
    if (!self) return NULL;
    self->__cls = GameData_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    GameData_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t GameData_anon1_compare(GameData_anon1 *self, File * a, File * b) {
    return J2C_cmpStrIC(File_getName(a), File_getName(b));
}

