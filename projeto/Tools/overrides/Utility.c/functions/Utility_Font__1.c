const char * Utility_Font__1(int32_t i) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        return "";
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
        const char * line = NULL;
        int32_t i2 = 0;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "FILE:")) {
                {
                if ((i2 == i)) {
                    const char * j2c_return_1 = Str_trim(Str_sub(line, "FILE:"));
                    BufferedReader_close(reader);
                    return j2c_return_1;
                } else {
                    (i2++);
                }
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
