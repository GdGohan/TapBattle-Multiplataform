/* j2c v4: FileAccessHelper (de FileAccessHelper.java) */
#ifndef J2C_FILEACCESSHELPER_H
#define J2C_FILEACCESSHELPER_H

typedef struct FileAccessHelper {
    int32_t __cls;
    Context * context;
    File * cacheDir;
} FileAccessHelper;


void FileAccessHelper___init(FileAccessHelper *self, Context * context);
FileAccessHelper *FileAccessHelper_new(Context * context);
void FileAccessHelper_copyFileFromFullPublicPath(FileAccessHelper *self, const char * fullRelativePath);
void FileAccessHelper_copyFolderFromFullPublicPath(FileAccessHelper *self, const char * fullRelativeFolderPath);
File * FileAccessHelper_getFileInCache(FileAccessHelper *self, const char * fileName);
File * FileAccessHelper_getFolderInCache(FileAccessHelper *self, const char * folderName);
void FileAccessHelper_clearCache(FileAccessHelper *self);
void FileAccessHelper_deleteRecursive(FileAccessHelper *self, File * fileOrDir);
Uri * FileAccessHelper_getCollectionUriFromPath(FileAccessHelper *self, const char * fullRelativePath);
const char * * FileAccessHelper_splitPath(FileAccessHelper *self, const char * fullRelativePath);
#endif
