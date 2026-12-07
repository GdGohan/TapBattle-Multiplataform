/* j2c v4: DumpMigrator (de DumpMigrator.java) */
#ifndef J2C_DUMPMIGRATOR_H
#define J2C_DUMPMIGRATOR_H

typedef struct DumpMigrator {
    int32_t __cls;
} DumpMigrator;

extern const char * DumpMigrator_MARKER;
extern const char * DumpMigrator_CURRENT;
extern const char * DumpMigrator_BACKUP_DIR;

void DumpMigrator___init(DumpMigrator *self);
DumpMigrator *DumpMigrator_new(void);
bool DumpMigrator_isCurrent(File * packFolder);
void DumpMigrator_markCurrent(File * packFolder);
Result * DumpMigrator_migrateIfNeeded(File * packFolder, const char * pacName);
void DumpMigrator_migrateDir(File * dir, File * packRoot, const char * pac, File * backupRoot, Result * r);
void DumpMigrator_migrateText(File * f, File * dir, File * packRoot, const char * pac, const char * folderPack, File * backupRoot, Result * r);
const char * DumpMigrator_folderPackForCnv(const char * folderPack, const char * pac);
int8_t * DumpMigrator_buildLegacyDac(const char * text);
bool DumpMigrator_looksLikeNewDac(const char * t);
const char * DumpMigrator_verify(int32_t segKind, const char * folderPack, const char * fileName, int8_t * newText, int8_t * legacyBin);
void DumpMigrator_migrateSpr(File * sprDir, File * packRoot, File * backupRoot, Result * r);
void DumpMigrator_backupFile(File * f, File * packRoot, File * backupRoot);
void DumpMigrator_backupCompiledSiblings(File * txt, File * packRoot, File * backupRoot);
const char * DumpMigrator_relative(File * root, File * f);
void DumpMigrator_markSkipped(Result * r, const char * name, const char * why);
void DumpMigrator_writeReport(File * backupRoot, const char * pac, Result * r);
void DumpMigrator_log(const char * s);
int8_t * DumpMigrator_readAll(File * f);
void DumpMigrator_writeAll(File * f, int8_t * data);
void DumpMigrator_deleteTree(File * f);
void DumpMigrator__clinit(void);
#endif
