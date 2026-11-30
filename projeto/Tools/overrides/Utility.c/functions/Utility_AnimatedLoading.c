const char * Utility_AnimatedLoading(void) {
    File * saveFile = Utility_getFile("Config/Loading.sav");
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "AnimatedLoading=true|")) {
                {
                const char * j2c_return_1 = Str_trim(Str_sub(line, "AnimatedLoading=true|"));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            }
            }
        }
        const char * j2c_return_2 = "";
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
