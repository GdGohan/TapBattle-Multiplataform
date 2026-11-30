int32_t Utility_Font__0(void) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        return 0;
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "FONT:")) {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(line, "FONT:"))), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
            }
            }
        }
        int32_t j2c_return_2 = 0;
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
