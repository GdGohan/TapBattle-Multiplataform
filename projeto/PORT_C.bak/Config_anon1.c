/* j2c v4: Config_anon1 */
#include "j2c_all.h"

void Config_anon1___init(Config_anon1 *self) {
    if (!self) return;
}

Config_anon1 *Config_anon1_new(Config *j2c_outer) {
    Config_anon1 *self = (Config_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Config_anon1));
    if (!self) return NULL;
    self->__cls = Config_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Config_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Config_anon1_onClick(Config_anon1 *self, View * v) {
    Config_resetPositions(self->j2c_outer);
}

