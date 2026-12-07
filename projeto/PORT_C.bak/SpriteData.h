/* j2c v4: SpriteData (de GameData.java) */
#ifndef J2C_SPRITEDATA_H
#define J2C_SPRITEDATA_H

typedef struct SpriteData {
    int32_t __cls;
    J2CList * _imageList;
    int8_t * * pData;
    J2CList * models2;
    int32_t id;
    bool keepsSource;
} SpriteData;


void SpriteData___init(SpriteData *self);
SpriteData *SpriteData_new(void);
J2CList * SpriteData_getImageList(SpriteData *self);
void SpriteData_Clear(SpriteData *self, GlobalWork * globalWork);
void SpriteData_Dispose(SpriteData *self, GlobalWork * globalWork);
bool SpriteData_Init__0(SpriteData *self, GlobalWork * globalWork, int32_t i, ByteBuffer * byteBuffer);
bool SpriteData_Init__1(SpriteData *self, GlobalWork * globalWork, int8_t * bArr);
bool SpriteData_Init__2(SpriteData *self, GlobalWork * globalWork, int32_t i, int8_t * bArr);
bool SpriteData_Init__3(SpriteData *self, GlobalWork * globalWork, File * folder);
bool SpriteData_InitZip(SpriteData *self, GlobalWork * globalWork, ByteArrayInputStream * sprZip);
bool SpriteData_contains(SpriteData *self, J2CList * list, int8_t * data);
int8_t * SpriteData_getData__0(SpriteData *self);
int8_t * SpriteData_getData__1(SpriteData *self, int32_t i);
int32_t SpriteData_getImage(SpriteData *self, int32_t i);
int32_t SpriteData_getImageHeight(SpriteData *self, int32_t i);
int32_t SpriteData_getImageWidth(SpriteData *self, int32_t i);
#endif
