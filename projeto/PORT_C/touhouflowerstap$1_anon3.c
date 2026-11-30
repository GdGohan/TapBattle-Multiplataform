/* j2c v4: touhouflowerstap$1_anon3 */
#include "j2c_all.h"

void touhouflowerstap$1_anon3___init(touhouflowerstap$1_anon3 *self) {
    if (!self) return;
}

touhouflowerstap$1_anon3 *touhouflowerstap$1_anon3_new(touhouflowerstap$1 *j2c_outer) {
    touhouflowerstap$1_anon3 *self = (touhouflowerstap$1_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$1_anon3));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$1_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    touhouflowerstap$1_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void touhouflowerstap$1_anon3_onClick(touhouflowerstap$1_anon3 *self, DialogInterface * dialog, int32_t which) {
    j2c_virt_dismiss_0((void *)(dialog));
    touhouflowerstap$1_exit(self->j2c_outer);
}

