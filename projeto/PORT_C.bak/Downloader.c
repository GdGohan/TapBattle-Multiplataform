/* j2c v4: Downloader */
#include "j2c_all.h"

Downloader * Downloader_instance;
void Downloader___init(Downloader *self) {
    if (!self) return;
}

Downloader *Downloader_new(void) {
    Downloader *self = (Downloader *)J2C_OBJECT_CALLOC(1, sizeof(Downloader));
    if (!self) return NULL;
    self->__cls = Downloader_CLSID;
    Downloader___init(self);
    return self;
}

/* completo: 0 TODO */
Downloader * Downloader_getInstance(void) {
    if ((Downloader_instance == NULL)) {
        {
        (Downloader_instance = Downloader_new());
        }
    }
    return Downloader_instance;
}

/* completo: 0 TODO */
void Downloader_Clear(Downloader *self) {
}

/* completo: 0 TODO */
int8_t * Downloader_GetData(Downloader *self) {
    return J2C_NEWARR(int8_t, 0);
}

/* completo: 0 TODO */
int32_t Downloader_GetSize(Downloader *self) {
    return 0;
}

/* completo: 0 TODO */
void Downloader_SetAPI(Downloader *self, int32_t i) {
}

/* completo: 0 TODO */
bool Downloader_SetURL(Downloader *self, const char * str) {
    return false;
}

/* completo: 0 TODO */
bool Downloader_isDownload(Downloader *self) {
    return true;
}

void Downloader__clinit(void) {
    Downloader_instance = NULL;
}

