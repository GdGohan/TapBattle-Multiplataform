/* j2c v4: Compiler */
#include "j2c_all.h"

const char * Compiler_MainPath;
const char * Compiler_sufix;
int32_t Compiler_TYPE_PNG;
int32_t Compiler_TYPE_ACT;
int32_t Compiler_TYPE_BIN;
int32_t Compiler_TYPE_CNV;
int32_t Compiler_TYPE_DAC;
int32_t Compiler_TYPE_SPR;
int32_t Compiler_TYPE_WAV;
void Compiler___init(Compiler *self) {
    if (!self) return;
}

/* completo: inicializa os campos herdados de GameData (Java chama super()). */
Compiler *Compiler_new(void) {
    Compiler *self = (Compiler *)J2C_OBJECT_CALLOC(1, sizeof(Compiler));
    if (!self) return NULL;
    self->__cls = Compiler_CLSID;
    self->data = J2C_NEWARR2(int8_t *, 4, 0);
    self->iSoundCount = 0;
    self->imageList = J2CList_new();
    self->piGameData = NULL;
    self->fmtArr = NULL;
    self->fmtVal = false;
    self->piGameDataPos = NULL;
    self->piGameDataXSize = NULL;
    self->piGameDataYSize = NULL;
    self->sound = J2C_NEWARR2(int8_t *, 30, 0);
    self->sprite = NULL;
    self->models = J2CList_new();
    self->id = -1;
    self->imglistsize = 0;
    self->newimglistsize = 0;
    GameData___init((GameData *)self);
    Compiler___init(self);
    return self;
}

/* completo: 0 TODO */
bool Compiler_pacUsable(Compiler *self, const char * pacName) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * b = GameData_readPacBytes(self, pacName);
            bool j2c_return_2 = ((b != NULL) && (J2C_ALEN(b) >= 2));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
bool Compiler_hasDumpFiles(File * dir) {
    File * * kids = ((dir == NULL) ? NULL : File_listFiles(dir));
    if ((kids == NULL)) {
        return false;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
        File * k = kids[j2c_iNone];
        {
        const char * n = File_getName(k);
        if (File_isDirectory(k)) {
            {
            if ((((!Str_startsWith(n, "#")) && (!Str_startsWith(n, "_"))) && Compiler_hasDumpFiles(k))) {
                return true;
            }
            }
        } else if (((!Str_eq(n, ".dumpfmt")) && (!Str_eq(n, ".dumpfiles")))) {
            {
            return true;
            }
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void Compiler_waitForExtraction(Compiler *self, const char * pacName) {
    File * folder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
    for (int32_t attempts = 0; (attempts < 50); (attempts++)) {
        {
        const char * * children = File_list(folder);
        if (((File_isDirectory(folder) && (children != NULL)) && (J2C_ALEN(children) > 0))) {
            return;
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_sleep(100);
        }
    }
    LogUtil_log(J2C_concat(J2C_concat(J2C_concat("Compiler: a extração de ", pacName), ".pac não gerou arquivos em "), File_getAbsolutePath(folder)));
}

/* completo: 0 TODO */
GameData * Compiler_loadOriginalPac(Compiler *self, GlobalWork * gw, const char * pacName, int32_t cnvType, int32_t loadFilter) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * pacBytes = GameData_readPacBytes(self, pacName);
            if ((((pacBytes != NULL) && (J2C_ALEN(pacBytes) >= 2)) && j2c_virt_Init_4_GlobalWork_byteArr_int_int((void *)(self), gw, pacBytes, cnvType, loadFilter))) {
                GameData * j2c_return_2 = self;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            LogUtil_log(J2C_concat(J2C_concat("Compiler.loadSpecial: PAC original indisponível/inválido: ", pacName), ".pac"));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * fallbackError = j2c_te1;
                (void)fallbackError;
                LogUtil_log(J2C_concat("Compiler.loadSpecial: fallback do PAC falhou: ", J2C_ex_toString(fallbackError)));
                J2C_ex_printStackTrace(fallbackError);
            }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
bool Compiler_startCompile__0(Compiler *self, GlobalWork * gw, TCBManajer * tm, int32_t slot, int32_t i) {
    return Compiler_startCompile__1(self, gw, tm, slot, i, NULL);
}

/* completo: 0 TODO */
bool Compiler_startCompile__1(Compiler *self, GlobalWork * gw, TCBManajer * tm, int32_t slot, int32_t i, int8_t * src) {
    if ((Compiler_MainPath == NULL)) {
        (Compiler_MainPath = J2C_strkeep(File_getAbsolutePath(AndroidData_getFile(Utility_activ, ""))));
    }
    Utility_getFolder(Compiler_sufix);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t * idList = tm->IDList;
            int32_t * loadData = TCBManajer_LoadData;
            int32_t * loadFilter = TCBManajer_LoadFilter;
            GameData * chrGameData = tm->ChrGameData[slot];
            const char * pacName = j2c_virt_GetResName2_3((void *)(tm), gw, idList[slot], loadData[slot]);
            if ((pacName == NULL)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            File * projectFolder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
            if ((!File_exists(projectFolder))) {
                {
                PacExtractor_extract__2(Compiler_sufix, Compiler_MainPath, J2C_concat(pacName, ".pac"), src);
                Compiler_waitForExtraction(self, pacName);
                }
            } else {
                {
                DumpMigrator_migrateIfNeeded(projectFolder, pacName);
                Compiler_cleanProjectFolder(self, J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
                }
            }
            PacBuilder_build__0(File_getAbsolutePath(projectFolder));
            if ((Str_eqIC(pacName, "gamedata") || Str_eqIC(pacName, "text00"))) {
                {
                bool j2c_return_3 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            bool okF = GameData_InitFromFolder(chrGameData, gw, projectFolder, i);
            bool j2c_return_4 = okF;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat("Compiler: ", J2C_ex_toString(e)));
                J2C_ex_printStackTrace(e);
            }
        }
    }
    return false;
}

/* parcial: 6 TODO */
bool Compiler_startCompileSub(Compiler *self, GlobalWork * gw, TCBManajer * tm, GameData * target, int32_t slot, const char * sub, int32_t i, int8_t * src) {
    if ((Compiler_MainPath == NULL)) {
        (Compiler_MainPath = J2C_strkeep(File_getAbsolutePath(AndroidData_getFile(Utility_activ, ""))));
    }
    Utility_getFolder(Compiler_sufix);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * pacName = j2c_virt_GetResName2_3((void *)(tm), gw, tm->IDList[slot], TCBManajer_LoadData[slot]);
            if ((pacName == NULL)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            File * projectFolder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
            if ((!File_exists(projectFolder))) {
                {
                PacExtractor_extract__2(Compiler_sufix, Compiler_MainPath, J2C_concat(pacName, ".pac"), src);
                Compiler_waitForExtraction(self, pacName);
                }
            } else {
                {
                DumpMigrator_migrateIfNeeded(projectFolder, pacName);
                }
            }
            File * volatile zipFile = NULL;
            File * volatile subFolder = NULL;
            File * * children = File_listFiles(projectFolder);
            if ((children != NULL)) {
                {
                for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(children); j2c_iNone++) {
                    File * child = children[j2c_iNone];
                    {
                    const char * name = Str_toLower(File_getName(child));
                    if ((File_isFile(child) && Str_eq(name, J2C_concat(Str_toLower(sub), ".zip")))) {
                        (zipFile = child);
                    } else if ((File_isDirectory(child) && Str_eq(name, Str_toLower(sub)))) {
                        (subFolder = child);
                    }
                    }
                }
                }
            }
            if ((zipFile != NULL)) {
                {
                int8_t * volatile zip;
                {
                    J2CExFrame j2c_tf3;
                    static const int32_t j2c_tc3[] = {  };
                    J2C_ex_push(&j2c_tf3, j2c_tc3, 0);
                    if (setjmp(j2c_tf3.jb) == 0) {
                        FileInputStream * in = FileInputStream_new(zipFile);
                        (zip = Utility_getBytes(in));
                        FileInputStream_close(in);
                        J2C_ex_pop(&j2c_tf3);
                    } else {
                        void *j2c_te3 = j2c_tf3.exc;
                    }
                }
                bool j2c_return_4 = GameData_InitFromZip__1(target, gw, zip, i, pacName, NULL);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
                }
            }
            if ((subFolder != NULL)) {
                {
                PacBuilder_build__0(File_getAbsolutePath(subFolder));
                bool okS = GameData_InitFromFolder(target, gw, subFolder, i);
                bool j2c_return_5 = okS;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_5;
                }
            }
            LogUtil_log(J2C_concat(J2C_concat(J2C_concat("startCompileSub: ", sub), " (.zip ou pasta) não encontrado em "), ((const char *)(projectFolder))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat("Compiler: ", J2C_ex_toString(e)));
                J2C_ex_printStackTrace(e);
            }
        }
    }
    return false;
}

/* completo: 0 TODO */
GameData * Compiler_loadSpecial(Compiler *self, GlobalWork * gw, const char * pacName, int32_t cnvType, int32_t loadFilter) {
    if ((Compiler_MainPath == NULL)) {
        (Compiler_MainPath = J2C_strkeep(File_getAbsolutePath(AndroidData_getFile(Utility_activ, ""))));
    }
    Utility_getFolder(Compiler_sufix);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * projectFolder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
            bool fresh = (!File_exists(projectFolder));
            DumpMigrator_migrateIfNeeded(projectFolder, pacName);
            if ((Compiler_hasDumpFiles(projectFolder) && (!Compiler_pacUsable(self, pacName)))) {
                {
                LogUtil_log(J2C_concat(J2C_concat("Compiler.loadSpecial: ", pacName), ".pac vazio ou ausente; usando o Dump existente sem extrair"));
                }
            } else if ((!DumpCompleteness_isComplete(projectFolder))) {
                {
                int8_t * pacBytes = GameData_readPacBytes(self, pacName);
                const char * tmpSufix = J2C_concat(Compiler_sufix, ".fill");
                DumpCompleteness_fillMissing(projectFolder, File_new2(J2C_concat(Compiler_MainPath, tmpSufix), pacName), Compiler_anon1_new(self, pacBytes, pacName, tmpSufix));
                Compiler_waitForExtraction(self, pacName);
                if (fresh) {
                    DumpMigrator_markCurrent(projectFolder);
                }
                }
            }
            Compiler_cleanProjectFolder(self, J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
            PacBuilder_build__0(File_getAbsolutePath(projectFolder));
            bool ok = GameData_InitFromFolder(self, gw, projectFolder, cnvType);
            if (((!ok) || (self->piGameData == NULL))) {
                {
                LogUtil_log(J2C_concat(J2C_concat("Compiler.loadSpecial: o Dump de ", pacName), " não carregou; usando o .pac original"));
                GameData * j2c_return_2 = Compiler_loadOriginalPac(self, gw, pacName, cnvType, loadFilter);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            GameData * j2c_return_3 = self;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat("Compiler.loadSpecial: ", J2C_ex_toString(e)));
                J2C_ex_printStackTrace(e);
                return Compiler_loadOriginalPac(self, gw, pacName, cnvType, loadFilter);
            }
        }
    }
}

/* parcial: 2 TODO */
GameData * Compiler_loadFromProjectFolder(Compiler *self, GlobalWork * gw, const char * name, int32_t cnvType, int32_t loadFilter) {
    (self->NAME = J2C_strkeep(name));
    GameData_Dispose(self, gw);
    File * folder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), name);
    File * pacFile = File_new2(Compiler_MainPath, J2C_concat(name, ".pac"));
    if (((!File_exists(folder)) || (!File_exists(pacFile)))) {
        return NULL;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * pacHeader = Compiler_readHeader(self, pacFile, ((int32_t)(File_length(pacFile))));
            int32_t dataCount = ((pacHeader[0] & 255) | ((pacHeader[1] & 255) << 8));
            Method * decodeMethod = 0;
            J2C_TODO("metodo de objeto externo", "Method.setAccessible");
            for (int32_t i = 0; (i < dataCount); (i++)) {
                {
                int32_t tablePos = ((i << 4) + 2);
                int32_t type = (((((pacHeader[(tablePos + 8)] & 255) << 24) | ((pacHeader[(tablePos + 9)] & 255) << 16)) | ((pacHeader[(tablePos + 10)] & 255) << 8)) | (pacHeader[(tablePos + 11)] & 255));
                const char * idx = Str_format("%03d", (int64_t)(i));
                if ((type == Compiler_TYPE_SPR)) {
                    {
                    if (((loadFilter & 32) == 0)) {
                        {
                        if ((self->sprite != NULL)) {
                            {
                            SpriteData_Dispose(self->sprite, gw);
                            }
                        }
                        const char * sprPath = File_getAbsolutePath(File_new2(folder, J2C_concat(idx, ".spr")));
                        (self->sprite = CompilerSpriteData_new(sprPath));
                        j2c_virt_Init_3_GlobalWork_int_byteArr((void *)(self->sprite), gw, 0, ((int8_t *)(NULL)));
                        }
                    }
                    }
                } else {
                    {
                    int8_t * fileData = Compiler_getFileBytesByType(self, folder, idx, type);
                    if ((fileData != NULL)) {
                        {
                        J2C_TODO("metodo de objeto externo", "Method.invoke");
                        }
                    }
                    }
                }
                }
            }
            GameData * j2c_return_2 = self;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
int8_t * Compiler_getFileBytesByType(Compiler *self, File * folder, const char * idx, int32_t type) {
    File * file = NULL;
    switch (type) {
    case 0x706E6700:
        (file = File_new2(folder, J2C_concat(idx, ".png")));
        break;
    case 0x77617600:
        (file = File_new2(folder, J2C_concat(idx, ".wav")));
        break;
    case 0x61637400:
        (file = File_new2(folder, J2C_concat(idx, ".act")));
        break;
    case 0x62696E00:
        (file = File_new2(folder, J2C_concat(idx, ".bin")));
        break;
    case 0x636E7600:
        (file = File_new2(folder, J2C_concat(idx, ".cnv")));
        break;
    case 0x64616300:
        (file = File_new2(folder, J2C_concat(idx, ".dac")));
        break;
    case 0x73707200:
        (file = File_new2(File_new2(folder, J2C_concat(idx, ".spr")), J2C_concat(idx, ".bin")));
        break;
    }
    return (((file != NULL) && File_exists(file)) ? Compiler_readFullFile(self, file) : NULL);
}

/* parcial: 3 TODO */
void * Compiler_getReflectedField(Compiler *self, void * obj, const char * fieldName) {
    int32_t f = J2C_TODO("metodo de objeto sem tipo", "getDeclaredField");
    J2C_TODO("metodo inexistente", "Field.setAccessible");
    return j2c_virt_get_1((void *)(f), obj);
}

/* completo: 0 TODO */
void Compiler_cleanProjectFolder(Compiler *self, const char * path, const char * pacName) {
    const char * folderName = (Str_endsWith(Str_toLower(pacName), ".pac") ? Str_sub2(pacName, 0, (Str_len(pacName) - 4)) : pacName);
    PacBuilder_cleanProjectFolder(File_new2(path, folderName));
}

/* completo: 0 TODO */
int8_t * Compiler_readFullFile(Compiler *self, File * f) {
    int8_t * b = J2C_NEWARR(int8_t, ((int32_t)(File_length(f))));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * in = FileInputStream_new(f);
            InputStream_readArray(((InputStream *)(in)), b);
            FileInputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    return b;
}

/* completo: 0 TODO */
int8_t * Compiler_readHeader(Compiler *self, File * f, int32_t size) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * in = FileInputStream_new(f);
            int8_t * b = J2C_NEWARR(int8_t, J2C_minI(size, ((int32_t)(File_length(f)))));
            InputStream_readArray(((InputStream *)(in)), b);
            int8_t * j2c_return_2 = b;
            FileInputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            FileInputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
}

void Compiler__clinit(void) {
    Compiler_sufix = "/Dump";
    Compiler_TYPE_PNG = 0x706E6700;
    Compiler_TYPE_ACT = 0x61637400;
    Compiler_TYPE_BIN = 0x62696E00;
    Compiler_TYPE_CNV = 0x636E7600;
    Compiler_TYPE_DAC = 0x64616300;
    Compiler_TYPE_SPR = 0x73707200;
    Compiler_TYPE_WAV = 0x77617600;
}

