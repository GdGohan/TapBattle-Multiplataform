/* j2c v4: PacBuilder (de PacBuilder.java) */
#ifndef J2C_PACBUILDER_H
#define J2C_PACBUILDER_H

typedef struct PacBuilder {
    int32_t __cls;
} PacBuilder;

extern bool PacBuilder_isApp;
extern int32_t PacBuilder_IO_BUFFER;

void PacBuilder___init(PacBuilder *self);
PacBuilder *PacBuilder_new(void);
void PacBuilder_build__0(const char * folderPath);
void PacBuilder_build__1(const char * folderPath, ProgressCallback * cb, File * pacOutRoot);
void PacBuilder_build__2(const char * folderPath, ProgressCallback * cb, File * pacOutRoot, ErrorReporter * reporter);
int32_t PacBuilder_countBuildableItems(File * * files);
void PacBuilder_cleanProjectFolder(File * pacFolder);
bool PacBuilder_isTextualBin(File * f);
void PacBuilder_promoteTextualBins(File * dir);
bool PacBuilder_hasSiblingIgnoreCase(File * * files, const char * name);
void PacBuilder_copyFile(File * from, File * to);
void PacBuilder_cleanGeneratedBinaries(File * dir);
const char * PacBuilder_stripTxtExtension(const char * name);
void PacBuilder_writeFile(File * target, int8_t * data);
int8_t * PacBuilder_buildDacBinary__0(int8_t * dump);
int8_t * PacBuilder_buildDacBinary__1(File * dumpFile);
int8_t * PacBuilder_buildDacBinary__2(File * dumpFile, ErrorReporter * reporter, const char * packName);
int8_t * PacBuilder_buildDacBinary__3(int8_t * dump, ErrorReporter * reporter, const char * fileName, const char * packName);
const char * PacBuilder_readFastText(InputStream * in);
int8_t * PacBuilder_readFast(File * f);
int32_t PacBuilder_descobrirAnoCount(int8_t * bytes);
void PacBuilder__clinit(void);
#endif
