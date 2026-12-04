/* j2c v4: NetFile */
#include "j2c_all.h"
#include "tcb_http.h"
static TcbDl *s_dl;

void NetFile___init(NetFile *self) {
    if (!self) return;
}

NetFile *NetFile_new(void) {
    NetFile *self = (NetFile *)J2C_OBJECT_CALLOC(1, sizeof(NetFile));
    if (!self) return NULL;
    self->__cls = NetFile_CLSID;
    NetFile___init(self);
    return self;
}

bool NetFile_netAvailable(void) { return tcb_http_available() != 0; }

void NetFile_netBegin(const char * url, const char * path) {
    tcb_dl_drop(&s_dl);
    s_dl = tcb_dl_new(url, path);
    if (s_dl != NULL) Thread_start(Thread_new((Task)tcb_dl_run, s_dl));
}

int32_t NetFile_netState(void) { return tcb_dl_poll(&s_dl); }

void NetFile_netCancel(void) { tcb_dl_drop(&s_dl); }

