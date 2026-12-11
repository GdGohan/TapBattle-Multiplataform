/* j2c v4: DumpCompleteness (de DumpCompleteness.java) */
#ifndef J2C_DUMPCOMPLETENESS_H
#define J2C_DUMPCOMPLETENESS_H

typedef struct DumpCompleteness {
    int32_t __cls;
} DumpCompleteness;

extern const char * DumpCompleteness_MANIFEST;
extern const char * DumpCompleteness_FORMAT_MARKER;

void DumpCompleteness___init(DumpCompleteness *self);
DumpCompleteness *DumpCompleteness_new(void);
bool DumpCompleteness_isComplete(File * folder);
bool DumpCompleteness_hasPayloadFiles(File * folder);
J2CList * DumpCompleteness_fillMissing(File * projectFolder, File * tmpFolder, Extractor * extractor);
void DumpCompleteness_collect(File * dir, const char * prefix, J2CList * out);
J2CList * DumpCompleteness_readManifest(File * manifest);
void DumpCompleteness_writeManifest(File * manifest, J2CList * names);
void DumpCompleteness_copy(File * src, File * dst);
void DumpCompleteness_deleteTree(File * f);
void DumpCompleteness_closeQuietly(Closeable * c);
void DumpCompleteness__clinit(void);
#endif
