/* j2c v4: PrivGameData (de PrivGameData.java) */
#ifndef J2C_PRIVGAMEDATA_H
#define J2C_PRIVGAMEDATA_H

typedef struct PrivGameData {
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
} PrivGameData;

extern ByteBuffer * PrivGameData_temporalFile;
extern int32_t PrivGameData_temporalFile_size;
extern int32_t PrivGameData_m;
extern int32_t PrivGameData_j;
extern int32_t PrivGameData_k;
extern int32_t PrivGameData_l;
extern int32_t PrivGameData_p;
extern int32_t PrivGameData_iext;
extern int32_t PrivGameData_q;
extern int32_t PrivGameData_r;
extern int32_t PrivGameData_n;
extern int32_t PrivGameData_o;
extern int32_t PrivGameData_f;
extern int32_t PrivGameData_c;
extern int32_t PrivGameData_b;
extern int32_t PrivGameData_d;
extern int32_t PrivGameData_e;
extern int32_t PrivGameData_g;
extern int32_t PrivGameData_h;
extern bool PrivGameData_isPriv;

void PrivGameData___init(PrivGameData *self);
PrivGameData *PrivGameData_new(void);
bool PrivGameData_Init__0(PrivGameData *self, GlobalWork * var1, ByteBuffer * var2, int32_t var3, int32_t var4);
bool PrivGameData_Init__1(PrivGameData *self, GlobalWork * var1, const char * var2, int32_t var3, int32_t var4);
bool PrivGameData_binCnv(PrivGameData *self, int32_t var1, ByteBuffer * var2, int32_t var3);
bool PrivGameData_decodeData(PrivGameData *self, GlobalWork * var1, int32_t var2, ByteBuffer * var3, int32_t var4, int32_t var5, int32_t var6, int32_t var7);
GameData * PrivGameData_newGameDataInstance(void);
void PrivGameData__clinit(void);
#endif
