/* j2c v4: touhouflowerstap$1_anon2 */
#include "j2c_all.h"

void touhouflowerstap$1_anon2___init(touhouflowerstap$1_anon2 *self) {
    if (!self) return;
}

touhouflowerstap$1_anon2 *touhouflowerstap$1_anon2_new(touhouflowerstap$1 *j2c_outer) {
    touhouflowerstap$1_anon2 *self = (touhouflowerstap$1_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$1_anon2));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$1_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    touhouflowerstap$1_anon2___init(self);
    return self;
}

/* parcial: 2 TODO */
void touhouflowerstap$1_anon2_onClick(touhouflowerstap$1_anon2 *self, DialogInterface * dialog, int32_t which) {
    J2C_TODO("metodo de objeto externo", "WebView.loadUrl");
}

