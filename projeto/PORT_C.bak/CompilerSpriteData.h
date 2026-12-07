/* j2c v4: CompilerSpriteData (de Compiler.java) */
#ifndef J2C_COMPILERSPRITEDATA_H
#define J2C_COMPILERSPRITEDATA_H

typedef struct CompilerSpriteData {
    int32_t __cls;
    J2CList * _imageList;
    int8_t * * pData;
    J2CList * models2;
    int32_t id;
    bool keepsSource;
    const char * folderPath;
} CompilerSpriteData;


void CompilerSpriteData___init(CompilerSpriteData *self, const char * path);
CompilerSpriteData *CompilerSpriteData_new(const char * path);
bool CompilerSpriteData_Init(CompilerSpriteData *self, GlobalWork * gw, int32_t off, int8_t * src);
#endif
