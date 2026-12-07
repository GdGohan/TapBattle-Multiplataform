/* j2c v4: touhouflowerstap$1_anon1_anon1 */
#include "j2c_all.h"

void touhouflowerstap$1_anon1_anon1___init(touhouflowerstap$1_anon1_anon1 *self) {
    if (!self) return;
}

touhouflowerstap$1_anon1_anon1 *touhouflowerstap$1_anon1_anon1_new(touhouflowerstap$1_anon1 *j2c_outer) {
    touhouflowerstap$1_anon1_anon1 *self = (touhouflowerstap$1_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$1_anon1_anon1));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$1_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    touhouflowerstap$1_anon1_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void touhouflowerstap$1_anon1_anon1_onReceive(touhouflowerstap$1_anon1_anon1 *self, Context * context, Intent * intent) {
    Toast_show(Toast_makeText(J2C_TODO("metodo inexistente", "touhouflowerstap$1_anon1_anon1.getApplicationContext"), "Downloading Complete", 0));
}

