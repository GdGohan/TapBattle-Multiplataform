/* j2c v4: touhouflowerstap$2 */
#include "j2c_all.h"

void touhouflowerstap$2___init(touhouflowerstap$2 *self, touhouflowerstap$1 * touhouflowerstap_1) {
    if (!self) return;
    (self->this$0 = touhouflowerstap_1);
}

touhouflowerstap$2 *touhouflowerstap$2_new(touhouflowerstap$1 * touhouflowerstap_1) {
    touhouflowerstap$2 *self = (touhouflowerstap$2 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$2));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$2_CLSID;
    touhouflowerstap$2___init(self, touhouflowerstap_1);
    return self;
}

/* parcial: 1 TODO */
void touhouflowerstap$2_onPageFinished(touhouflowerstap$2 *self, WebView * webView, const char * str) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 1 TODO */
void touhouflowerstap$2_onPageStarted(touhouflowerstap$2 *self, WebView * webView, const char * str, Bitmap * bitmap) {
    J2C_TODO("super sem base traduzida");
}

