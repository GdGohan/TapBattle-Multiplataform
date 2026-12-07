/* j2c v4: touhouflowerstap$1_anon1 */
#include "j2c_all.h"

void touhouflowerstap$1_anon1___init(touhouflowerstap$1_anon1 *self) {
    if (!self) return;
}

touhouflowerstap$1_anon1 *touhouflowerstap$1_anon1_new(touhouflowerstap$1 *j2c_outer) {
    touhouflowerstap$1_anon1 *self = (touhouflowerstap$1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$1_anon1));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->onComplete = touhouflowerstap$1_anon1_anon1_new(self);
    touhouflowerstap$1_anon1___init(self);
    return self;
}

/* parcial: 20 TODO */
void touhouflowerstap$1_anon1_onDownloadStart(touhouflowerstap$1_anon1 *self, const char * url, const char * userAgent, const char * contentDisposition, const char * mimeType, int64_t contentLength) {
    Request * request = J2C_TODO("new de classe externa", "Request");
    J2C_TODO("metodo de objeto externo", "Request.setTitle");
    J2C_TODO("metodo de objeto externo", "Request.setDescription");
    J2C_TODO("metodo de objeto externo", "Request.setNotificationVisibility");
    J2C_TODO("metodo de objeto externo", "Request.setDestinationInExternalPublicDir");
    DownloadManager * downloadManager = ((DownloadManager *)(J2C_TODO("metodo inexistente", "touhouflowerstap$1.getSystemService")));
    J2C_TODO("metodo de objeto externo", "DownloadManager.enqueue");
    Toast_show(Toast_makeText(J2C_TODO("metodo inexistente", "touhouflowerstap$1.getApplicationContext"), "Downloading...", 0));
    J2C_TODO("metodo inexistente", "touhouflowerstap$1.registerReceiver");
}

