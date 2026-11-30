int32_t * Utility_getFinalGdtBGM(void) {
    File * saveFile = Utility_getFile("Config/BattleBgm.dac");
    if ((!File_exists(saveFile))) {
        {
        return J2C_ARRLIT(int32_t, 2, 3, 1);
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "Final:")) {
                {
                const char * * stringArray = Str_split(Str_sub(line, "Final:"), "=");
                int32_t * intArray = J2C_NEWARR(int32_t, J2C_ALEN(stringArray));
                for (int32_t i = 0; (i < J2C_ALEN(stringArray)); (i++)) {
                    {
                    (intArray[i] = ((int32_t)(strtol((const char *)(J2C_TODO("String.replaceAll")), NULL, (int)(10)))));
                    }
                }
                int32_t * j2c_return_1 = intArray;
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            }
            }
        }
        int32_t * j2c_return_2 = J2C_ARRLIT(int32_t, 2, 3, 1);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
