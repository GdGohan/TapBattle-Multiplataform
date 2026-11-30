bool GameData_Init2(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2) {
    if ((self->SUB != NULL)) {
        return GameData_InitSub(self, globalWork, str, self->SUB, i, i2);
    }
    (self->NAME = str);
    GameData_Dispose(self, globalWork);
    if (((str == NULL) || (Str_len(str) <= 0))) {
        {
        return false;
        }
    }
    File * file = AndroidData_getFile(Utility_activ, "");
    if ((!File_exists(file))) {
        {
        File_mkdirs(file);
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    int8_t * bytes = GameData_readPacBytes(self, str);
    if ((Utility_Dump() && (!AndroidData_privatem))) {
        {
        Compiler * compilerInstance = Compiler_new();
        return Compiler_startCompile__1(compilerInstance, globalWork, GlobalWork_getTCBM(globalWork), self->id, i, bytes);
        }
    }
    if (GameData_isZip(bytes)) {
        return GameData_InitFromZip__0(self, globalWork, bytes, i, str);
    } else {
        /* Java deixava o byte[] do .pac para o GC (~7 MB no boot); aqui libera apos decodificar. */
        bool ok = GameData_Init__0(self, globalWork, bytes, i, i2);
        J2C_arrfree(bytes);
        return ok;
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
