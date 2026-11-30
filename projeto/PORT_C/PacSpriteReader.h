/* j2c v4: PacSpriteReader (de XMLBattleAnimationEngine.java) */
#ifndef J2C_PACSPRITEREADER_H
#define J2C_PACSPRITEREADER_H

typedef struct PacSpriteReader {
    int32_t __cls;
} PacSpriteReader;

extern J2CMap * PacSpriteReader_cache;

void PacSpriteReader___init(PacSpriteReader *self);
PacSpriteReader *PacSpriteReader_new(void);
Bitmap * PacSpriteReader_getSpriteForSlot(int32_t slot, int32_t sprIndex, int32_t ano, int32_t pat);
Bitmap * PacSpriteReader_getSpriteForPac(const char * pacName, int32_t sprIndex, int32_t ano, int32_t pat);
Bitmap * PacSpriteReader_getSprite(const char * pacPath, int32_t index);
int32_t PacSpriteReader_s16be(int8_t * b, int32_t p);
int32_t PacSpriteReader_s16le(int8_t * b, int32_t p);
Bitmap * PacSpriteReader_crop(PacData * d, int32_t index, int32_t ano, int32_t pat);
int32_t PacSpriteReader_imgOfAno(int8_t * dac, int32_t ano, int32_t pat);
int8_t * PacSpriteReader_decrypt(int8_t * bytes);
PacData * PacSpriteReader_parsePac(int8_t * raw, bool isChar);
Bitmap * PacSpriteReader_decode(int8_t * b, int32_t off, int32_t len);
void PacSpriteReader_parseTable(int8_t * src, PacData * d);
void PacSpriteReader_parseZip(int8_t * zip, PacData * d);
PacData * PacSpriteReader_fromDump(const char * pacFileName, PacData * fallback);
File * PacSpriteReader_findCnvFile(File * dir);
int32_t * * PacSpriteReader_parseCnvTxt(File * file);
int32_t PacSpriteReader_extractValue(const char * line, const char * key);
void PacSpriteReader__clinit(void);
#endif
