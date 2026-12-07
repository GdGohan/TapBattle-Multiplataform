/* j2c v4: FileAccessHelper */
#include "j2c_all.h"

void FileAccessHelper___init(FileAccessHelper *self, Context * context) {
    if (!self) return;
    (self->context = context);
    (self->cacheDir = Context_getCacheDir(context));
}

FileAccessHelper *FileAccessHelper_new(Context * context) {
    FileAccessHelper *self = (FileAccessHelper *)J2C_OBJECT_CALLOC(1, sizeof(FileAccessHelper));
    if (!self) return NULL;
    self->__cls = FileAccessHelper_CLSID;
    FileAccessHelper___init(self, context);
    return self;
}

/* parcial: 21 TODO */
void FileAccessHelper_copyFileFromFullPublicPath(FileAccessHelper *self, const char * fullRelativePath) {
    Uri * collectionUri = FileAccessHelper_getCollectionUriFromPath(self, fullRelativePath);
    ContentResolver * resolver = J2C_TODO("API externa sem esse metodo", "Context.getContentResolver");
    const char * * pathParts = FileAccessHelper_splitPath(self, fullRelativePath);
    const char * baseFolder = pathParts[0];
    const char * relativeFolder = pathParts[1];
    const char * fileName = pathParts[2];
    const char * selection = NULL;
    const char * * selectionArgs;
    if ((!Str_isEmpty(relativeFolder))) {
        {
        (selection = J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(J2C_TODO("campo de objeto sem tipo", "DISPLAY_NAME"))), "=? AND "), Str_valueOfI((int32_t)(J2C_TODO("campo de objeto sem tipo", "RELATIVE_PATH")))), " LIKE ?"));
        (selectionArgs = J2C_ARRLIT(const char *, 2, J2C_strkeep(fileName), J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(baseFolder, "/"), relativeFolder), "%"))));
        }
    } else {
        {
        (selection = J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(J2C_TODO("campo de objeto sem tipo", "DISPLAY_NAME"))), "=? AND "), Str_valueOfI((int32_t)(J2C_TODO("campo de objeto sem tipo", "RELATIVE_PATH")))), " LIKE ?"));
        (selectionArgs = J2C_ARRLIT(const char *, 2, J2C_strkeep(fileName), J2C_strkeep(J2C_concat(baseFolder, "/%"))));
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            Cursor * cursor = J2C_TODO("API externa sem esse metodo", "ContentResolver.query");
            if (((cursor != NULL) && J2C_TODO("metodo de objeto externo", "Cursor.moveToFirst"))) {
                {
                int64_t id = J2C_TODO("metodo de objeto externo", "Cursor.getLong");
                Uri * fileUri = ContentUris_withAppendedId(collectionUri, id);
                File * targetFile = File_new2(self->cacheDir, fileName);
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = {  };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 0);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        InputStream * in = ContentResolver_openInputStreamJava(resolver, fileUri);
                        OutputStream * out = FileOutputStream_new(targetFile);
                        int8_t * buffer = J2C_NEWARR(int8_t, 8192);
                        int32_t volatile len;
                        while (((len = InputStream_readArray(in, buffer)) != (-1))) {
                            {
                            OutputStream_write(out, buffer, 0, len);
                            }
                        }
                        OutputStream_close(out);
                        InputStream_close(in);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                    }
                }
                }
            } else {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Arquivo não encontrado: ", fullRelativePath)))))) { J2C_TODO("close de recurso sem stub", "Cursor"); J2C_ex_pop(&j2c_tf1); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            J2C_TODO("close de recurso sem stub", "Cursor");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
}

/* parcial: 17 TODO */
void FileAccessHelper_copyFolderFromFullPublicPath(FileAccessHelper *self, const char * fullRelativeFolderPath) {
    Uri * collectionUri = FileAccessHelper_getCollectionUriFromPath(self, fullRelativeFolderPath);
    ContentResolver * resolver = J2C_TODO("API externa sem esse metodo", "Context.getContentResolver");
    const char * * pathParts = FileAccessHelper_splitPath(self, fullRelativeFolderPath);
    const char * baseFolder = pathParts[0];
    const char * relativeFolder = pathParts[1];
    const char * targetPath = J2C_concat(J2C_concat(baseFolder, "/"), relativeFolder);
    const char * selection = J2C_concat(Str_valueOfI((int32_t)(J2C_TODO("campo de objeto sem tipo", "RELATIVE_PATH"))), " LIKE ?");
    const char * * selectionArgs = J2C_ARRLIT(const char *, 1, J2C_strkeep(J2C_concat(targetPath, "%")));
    File * targetDir = File_new2(self->cacheDir, relativeFolder);
    if ((!File_exists(targetDir))) {
        {
        if ((!File_mkdirs(targetDir))) {
            {
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Falha ao criar pasta no cache: ", File_getAbsolutePath(targetDir))))))) return;   /* ninguem captura: sai como o Java (sem o crash) */
            }
        }
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            Cursor * cursor = J2C_TODO("API externa sem esse metodo", "ContentResolver.query");
            if (((cursor != NULL) && J2C_TODO("metodo de objeto externo", "Cursor.moveToFirst"))) {
                {
                do {
                    {
                    int64_t id = J2C_TODO("metodo de objeto externo", "Cursor.getLong");
                    const char * name = J2C_TODO("metodo de objeto externo", "Cursor.getString");
                    Uri * fileUri = ContentUris_withAppendedId(collectionUri, id);
                    File * targetFile = File_new2(targetDir, name);
                    {
                        J2CExFrame j2c_tf2;
                        static const int32_t j2c_tc2[] = {  };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 0);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            InputStream * in = ContentResolver_openInputStreamJava(resolver, fileUri);
                            OutputStream * out = FileOutputStream_new(targetFile);
                            int8_t * buffer = J2C_NEWARR(int8_t, 8192);
                            int32_t volatile len;
                            while (((len = InputStream_readArray(in, buffer)) != (-1))) {
                                {
                                OutputStream_write(out, buffer, 0, len);
                                }
                            }
                            OutputStream_close(out);
                            InputStream_close(in);
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                        }
                    }
                    }
                } while (J2C_TODO("metodo de objeto externo", "Cursor.moveToNext"));
                }
            } else {
                {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Nenhum arquivo encontrado na pasta: ", fullRelativeFolderPath)))))) { J2C_TODO("close de recurso sem stub", "Cursor"); J2C_ex_pop(&j2c_tf1); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
            }
            J2C_TODO("close de recurso sem stub", "Cursor");
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
}

/* completo: 0 TODO */
File * FileAccessHelper_getFileInCache(FileAccessHelper *self, const char * fileName) {
    const char * * parts = Str_splitMax(fileName, "/", 2);
    File * targetFile = File_new2(self->cacheDir, ((J2C_ALEN(parts) < 2) ? fileName : parts[1]));
    return (File_exists(targetFile) ? targetFile : NULL);
}

/* completo: 0 TODO */
File * FileAccessHelper_getFolderInCache(FileAccessHelper *self, const char * folderName) {
    const char * * parts = Str_splitMax(folderName, "/", 2);
    File * targetDir = File_new2(self->cacheDir, ((J2C_ALEN(parts) < 2) ? folderName : parts[1]));
    return ((File_exists(targetDir) && File_isDirectory(targetDir)) ? targetDir : NULL);
}

/* completo: 0 TODO */
void FileAccessHelper_clearCache(FileAccessHelper *self) {
    FileAccessHelper_deleteRecursive(self, self->cacheDir);
}

/* completo: 0 TODO */
void FileAccessHelper_deleteRecursive(FileAccessHelper *self, File * fileOrDir) {
    if (File_isDirectory(fileOrDir)) {
        {
        File * * children = File_listFiles(fileOrDir);
        if ((children != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(children); j2c_iNone++) {
                File * child = children[j2c_iNone];
                {
                FileAccessHelper_deleteRecursive(self, child);
                }
            }
            }
        }
        }
    }
    File_delete(fileOrDir);
}

/* parcial: 18 TODO */
Uri * FileAccessHelper_getCollectionUriFromPath(FileAccessHelper *self, const char * fullRelativePath) {
    const char * lower = Str_toLower(fullRelativePath);
    if (Str_startsWith(lower, "documents/")) {
        {
        return J2C_TODO("metodo de objeto sem tipo", "getContentUri");
        }
    } else if ((Str_startsWith(lower, "download/") || Str_startsWith(lower, "downloads/"))) {
        {
        return J2C_TODO("campo de objeto sem tipo", "EXTERNAL_CONTENT_URI");
        }
    } else if ((Str_startsWith(lower, "pictures/") || Str_startsWith(lower, "images/"))) {
        {
        return J2C_TODO("campo de objeto sem tipo", "EXTERNAL_CONTENT_URI");
        }
    } else if ((Str_startsWith(lower, "music/") || Str_startsWith(lower, "audio/"))) {
        {
        return J2C_TODO("campo de objeto sem tipo", "EXTERNAL_CONTENT_URI");
        }
    } else if (Str_startsWith(lower, "video/")) {
        {
        return J2C_TODO("campo de objeto sem tipo", "EXTERNAL_CONTENT_URI");
        }
    } else {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat("Pasta pública não reconhecida: ", fullRelativePath)))))) return (Uri *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
}

/* completo: 0 TODO */
const char * * FileAccessHelper_splitPath(FileAccessHelper *self, const char * fullRelativePath) {
    const char * * parts = Str_splitMax(fullRelativePath, "/", 2);
    const char * baseFolder = NULL;
    {
        const char *j2c_switch_string_1 = Str_toLower(parts[0]);
        int32_t j2c_switch_index_1 = -1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "documents") == 0) j2c_switch_index_1 = 0;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "download") == 0) j2c_switch_index_1 = 1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "downloads") == 0) j2c_switch_index_1 = 2;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "pictures") == 0) j2c_switch_index_1 = 3;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "images") == 0) j2c_switch_index_1 = 4;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "music") == 0) j2c_switch_index_1 = 5;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "audio") == 0) j2c_switch_index_1 = 6;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "video") == 0) j2c_switch_index_1 = 7;
        switch (j2c_switch_index_1) {
        case 0:
            (baseFolder = Environment_DIRECTORY_DOCUMENTS);
            break;
        case 1:
        case 2:
            (baseFolder = Environment_DIRECTORY_DOWNLOADS);
            break;
        case 3:
        case 4:
            (baseFolder = Environment_DIRECTORY_PICTURES);
            break;
        case 5:
        case 6:
            (baseFolder = Environment_DIRECTORY_MUSIC);
            break;
        case 7:
            (baseFolder = Environment_DIRECTORY_MOVIES);
            break;
        default:
            if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat("Pasta pública desconhecida: ", parts[0])))))) return (const char * *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    const char * relativeFolder = "";
    const char * fileName = "";
    if ((J2C_ALEN(parts) > 1)) {
        {
        int32_t lastSlash = Str_lastIndexOfCharFrom(parts[1], '/', Str_len(parts[1]) - 1);
        if ((lastSlash != (-1))) {
            {
            (relativeFolder = Str_sub2(parts[1], 0, (lastSlash + 1)));
            (fileName = Str_sub(parts[1], (lastSlash + 1)));
            }
        } else {
            {
            (fileName = parts[1]);
            }
        }
        }
    }
    return J2C_ARRLIT(const char *, 3, J2C_strkeep(baseFolder), J2C_strkeep(relativeFolder), J2C_strkeep(fileName));
}

