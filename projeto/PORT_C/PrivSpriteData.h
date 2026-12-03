/* j2c v4: PrivSpriteData (de PrivGameData.java) */
#ifndef J2C_PRIVSPRITEDATA_H
#define J2C_PRIVSPRITEDATA_H

typedef struct PrivSpriteData {
    int32_t __cls;
    J2CList * _imageList;
    int8_t * * pData;
    J2CList * models2;
    int32_t id;
    bool keepsSource;
} PrivSpriteData;


void PrivSpriteData___init(PrivSpriteData *self);
PrivSpriteData *PrivSpriteData_new(void);
bool PrivSpriteData_Init(PrivSpriteData *self, GlobalWork * var1, int32_t var2, ByteBuffer * var3);
#endif
