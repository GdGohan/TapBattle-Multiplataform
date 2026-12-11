/* j2c v4: Compiler (de Compiler.java) */
#ifndef J2C_COMPILER_H
#define J2C_COMPILER_H

typedef struct Compiler {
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
} Compiler;

extern const char * Compiler_MainPath;
extern const char * Compiler_sufix;
extern int32_t Compiler_TYPE_PNG;
extern int32_t Compiler_TYPE_ACT;
extern int32_t Compiler_TYPE_BIN;
extern int32_t Compiler_TYPE_CNV;
extern int32_t Compiler_TYPE_DAC;
extern int32_t Compiler_TYPE_SPR;
extern int32_t Compiler_TYPE_WAV;

void Compiler___init(Compiler *self);
Compiler *Compiler_new(void);
void Compiler_waitForExtraction(Compiler *self, const char * pacName);
GameData * Compiler_loadOriginalPac(Compiler *self, GlobalWork * gw, const char * pacName, int32_t cnvType, int32_t loadFilter);
bool Compiler_startCompile__0(Compiler *self, GlobalWork * gw, TCBManajer * tm, int32_t slot, int32_t i);
bool Compiler_startCompile__1(Compiler *self, GlobalWork * gw, TCBManajer * tm, int32_t slot, int32_t i, int8_t * src);
bool Compiler_startCompileSub(Compiler *self, GlobalWork * gw, TCBManajer * tm, GameData * target, int32_t slot, const char * sub, int32_t i, int8_t * src);
bool Compiler_pacUsable(Compiler *self, const char * pacName);
bool Compiler_hasDumpFiles(File * dir);
GameData * Compiler_loadSpecial(Compiler *self, GlobalWork * gw, const char * pacName, int32_t cnvType, int32_t loadFilter);
GameData * Compiler_loadFromProjectFolder(Compiler *self, GlobalWork * gw, const char * name, int32_t cnvType, int32_t loadFilter);
int8_t * Compiler_getFileBytesByType(Compiler *self, File * folder, const char * idx, int32_t type);
void * Compiler_getReflectedField(Compiler *self, void * obj, const char * fieldName);
void Compiler_cleanProjectFolder(Compiler *self, const char * path, const char * pacName);
int8_t * Compiler_readFullFile(Compiler *self, File * f);
int8_t * Compiler_readHeader(Compiler *self, File * f, int32_t size);
void Compiler__clinit(void);
#endif
