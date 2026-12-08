/* j2c v4: RealPacBuilder (de RealPacBuilder.java) */
#ifndef J2C_REALPACBUILDER_H
#define J2C_REALPACBUILDER_H

typedef struct RealPacBuilder {
    int32_t __cls;
} RealPacBuilder;

extern int32_t RealPacBuilder_TYPE_PNG;
extern int32_t RealPacBuilder_TYPE_ACT;
extern int32_t RealPacBuilder_TYPE_BIN;
extern int32_t RealPacBuilder_TYPE_CNV;
extern int32_t RealPacBuilder_TYPE_DAC;
extern int32_t RealPacBuilder_TYPE_GDT;
extern int32_t RealPacBuilder_TYPE_SPR;
extern int32_t RealPacBuilder_TYPE_WAV;
extern int32_t RealPacBuilder_TYPE_VID;
extern int32_t RealPacBuilder_TYPE_WEBP;
extern Comparator * RealPacBuilder_BY_NAME;

void RealPacBuilder___init(RealPacBuilder *self);
RealPacBuilder *RealPacBuilder_new(void);
void RealPacBuilder_buildSingle(File * packDir, File * outRoot, ProgressCallback * cb);
int8_t * RealPacBuilder_packFolder(File * folder);
int32_t RealPacBuilder_detectType(const char * lowerName);
int8_t * RealPacBuilder_packFolderToBytes(File * folder, const char * currentPacName, ProgressCallback * cb);
int8_t * RealPacBuilder_packSpr(File * dir);
int8_t * RealPacBuilder_assemble(J2CList * segments, J2CList * types);
void RealPacBuilder_writeUint32LE(OutputStream * os, int32_t v);
int8_t * RealPacBuilder_readBytes(File * f);
void RealPacBuilder_saveBytes(File * f, int8_t * data);
void RealPacBuilder__clinit(void);
#endif
