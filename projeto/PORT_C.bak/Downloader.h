/* j2c v4: Downloader (de Downloader.java) */
#ifndef J2C_DOWNLOADER_H
#define J2C_DOWNLOADER_H

typedef struct Downloader {
    int32_t __cls;
} Downloader;

extern Downloader * Downloader_instance;

void Downloader___init(Downloader *self);
Downloader *Downloader_new(void);
Downloader * Downloader_getInstance(void);
void Downloader_Clear(Downloader *self);
int8_t * Downloader_GetData(Downloader *self);
int32_t Downloader_GetSize(Downloader *self);
void Downloader_SetAPI(Downloader *self, int32_t i);
bool Downloader_SetURL(Downloader *self, const char * str);
bool Downloader_isDownload(Downloader *self);
void Downloader__clinit(void);
#endif
