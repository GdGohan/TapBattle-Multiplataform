/* j2c v4: Config_anon2 */
#include "j2c_all.h"

void Config_anon2___init(Config_anon2 *self) {
    if (!self) return;
}

Config_anon2 *Config_anon2_new(Config *j2c_outer) {
    Config_anon2 *self = (Config_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Config_anon2));
    if (!self) return NULL;
    self->__cls = Config_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    Config_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Config_anon2_onClick(Config_anon2 *self, View * v) {
    Config_savePositions(self->j2c_outer);
}

