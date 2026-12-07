/* j2c v4: DbExtractor (de DbExtractor.java) */
#ifndef J2C_DBEXTRACTOR_H
#define J2C_DBEXTRACTOR_H

typedef struct DbExtractor {
    int32_t __cls;
} DbExtractor;


void DbExtractor___init(DbExtractor *self);
DbExtractor *DbExtractor_new(void);
void DbExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
void DbExtractor_extractDb(int8_t * data, File * baseOut);
void DbExtractor_dumpDirectory(DirectoryNode * dir, File * outDir);
void DbExtractor_extractDocument(DocumentNode * doc, File * outFile);
void DbExtractor_extractEmbeddedAssets(int8_t * data, File * dir, const char * baseName);
void DbExtractor_tryGenerateTxt(int8_t * data, File * binFile);
int32_t DbExtractor_findSignature(int8_t * data, int8_t * sig);
void DbExtractor_saveSlice(int8_t * data, int32_t off, int32_t len, File * out);
const char * DbExtractor_sanitize(const char * s);
#endif
