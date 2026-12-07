/* j2c v4: GameData_anon2 */
#include "j2c_all.h"

void GameData_anon2___init(GameData_anon2 *self) {
    if (!self) return;
}

GameData_anon2 *GameData_anon2_new(GameData *j2c_outer) {
    GameData_anon2 *self = (GameData_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(GameData_anon2));
    if (!self) return NULL;
    self->__cls = GameData_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    GameData_anon2___init(self);
    return self;
}

/* parcial: 3 TODO */
int32_t GameData_anon2_compare(GameData_anon2 *self, ZipEntry * a, ZipEntry * b) {
    return J2C_TODO("metodo de objeto sem tipo", "compareToIgnoreCase");
}

