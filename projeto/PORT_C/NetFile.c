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

/* completo: 0 TODO */
bool NetFile_netAvailable(void) { return tcb_http_available() != 0; }

/* completo: 0 TODO */
void NetFile_netBegin(const char * url, const char * path) {
    tcb_dl_drop(&s_dl);
    s_dl = tcb_dl_new(url, path);
    if (s_dl != NULL) Thread_start(Thread_new((Task)tcb_dl_run, s_dl));
}

/* completo: 0 TODO */
int32_t NetFile_netState(void) { return tcb_dl_poll(&s_dl); }

/* completo: 0 TODO */
void NetFile_netCancel(void) { tcb_dl_drop(&s_dl); }

/* completo: 0 TODO */
void NetFile_saveIcon(const char * src, const char * dst, int32_t x, int32_t y, int32_t size) {
    Bitmap *b = BitmapFactory_decodeFile(src, NULL), *c;
    if (b == NULL) return;
    int32_t w = Bitmap_getWidth(b), h = Bitmap_getHeight(b);
    if (x < 0 || x >= w) x = 0;
    if (y < 0 || y >= h) y = 0;
    if (size > w - x) size = w - x;
    if (size > h - y) size = h - y;
    c = size > 0 ? Bitmap_createBitmapSub(b, x, y, size, size) : NULL;
    if (c != NULL) { Bitmap_compressToFile(c, Bitmap_CompressFormat_PNG, 100, dst); if (c != b) Bitmap_recycle(c); }
    Bitmap_recycle(b);
}

