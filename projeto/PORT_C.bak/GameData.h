/* j2c v4: GameData (de GameData.java) */
#ifndef J2C_GAMEDATA_H
#define J2C_GAMEDATA_H

typedef struct GameData {
    int32_t __cls;
    bool keepsSource;
    const char * NAME;
    const char * SUB;
    int8_t * * data;
    int32_t iSoundCount;
    J2CList * imageList;
    int16_t * piGameData;
    int8_t * fmtArr;
    bool fmtVal;
    int32_t * piGameDataPos;
    int32_t * piGameDataXSize;
    int32_t * piGameDataYSize;
    int8_t * * sound;
    SpriteData * sprite;
    J2CList * models;
    int32_t id;
    int32_t imglistsize;
    int32_t newimglistsize;
} GameData;

extern int32_t GameData_SOUND_MAX;
extern int32_t GameData_TYPE_ACT;
extern int32_t GameData_TYPE_BIN;
extern int32_t GameData_TYPE_CNV;
extern int32_t GameData_TYPE_DAC;
extern int32_t GameData_TYPE_MAX;
extern J2CList * GameData_obj;
extern J2CList * GameData_mtl;
extern J2CList * GameData_obj2;
extern J2CList * GameData_mtl2;
extern GameData * GameData_temp;
extern SpriteData * GameData_temp2;
extern int8_t * GameData_key1;
extern int8_t * GameData_key2;

void GameData___init(GameData *self);
GameData *GameData_new(void);
bool GameData_isExpandedTime(GameData *self);
bool GameData_isGIF(int8_t * data);
bool GameData_isAPNG(int8_t * data);
bool GameData_isVideo(int8_t * data);
bool GameData_isTexture(int8_t * data);
bool GameData_isTextureEntry(int8_t * b, int32_t tag, int32_t off, int32_t len);
bool GameData_binCnv__0(GameData *self, int8_t * bArr, int32_t i, int32_t i2);
bool GameData_binCnv__1(GameData *self, int32_t i, int8_t * bArr, int32_t i2, int32_t i3);
void GameData_releaseTables(GameData *self);
void GameData_Dispose(GameData *self, GlobalWork * globalWork);
bool GameData_Init__0(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2);
bool GameData_Init__1(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2);
bool GameData_decodeData(GameData *self, GlobalWork * globalWork, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, int32_t i4, int32_t i5);
int8_t * GameData_getData(GameData *self, int32_t i);
int32_t GameData_getImage(GameData *self, int32_t i);
int32_t GameData_getImageHeight(GameData *self, int32_t i);
int32_t GameData_getImageWidth(GameData *self, int32_t i);
int32_t GameData_getSoundCount(GameData *self);
int8_t * GameData_getSoundData(GameData *self, int32_t i);
SpriteData * GameData_getSprite(GameData *self);
bool GameData_InitSlot(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2);
bool GameData_Init2(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2);
bool GameData_InitSub(GameData *self, GlobalWork * globalWork, const char * str, const char * sub, int32_t i, int32_t i2);
int8_t * GameData_findNestedZip(int8_t * outer, const char * sub);
int8_t * GameData_readPacBytes(GameData *self, const char * str);
bool GameData_isZip(int8_t * data);
bool GameData_isZipFast(File * file);
int8_t * GameData_hexStringToByteArray(const char * str);
int8_t * GameData_xorDecrypt(GameData *self, int8_t * bArr, int8_t * bArr2);
void GameData_xorInPlace(int8_t * data, int8_t * key);
bool GameData_startsWith(int8_t * data, int8_t * prefix);
bool GameData_InitFromFolder(GameData *self, GlobalWork * globalWork, File * folder, int32_t i);
bool GameData_isDumpTextFile(const char * lowerName);
bool GameData_InitFromZip__0(GameData *self, GlobalWork * globalWork, int8_t * zip, int32_t i, const char * str);
bool GameData_InitFromZip__1(GameData *self, GlobalWork * globalWork, int8_t * zip, int32_t i, const char * str, const char * sub);
bool GameData_contains(GameData *self, J2CList * list, int8_t * data);
int8_t * GameData_fileToBytes(File * file);
const char * GameData_detectOBJorMTL(int8_t * data);
void GameData__clinit(void);
#endif
