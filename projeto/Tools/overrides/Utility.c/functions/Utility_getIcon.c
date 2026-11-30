int32_t Utility_getIcon(void) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if ((Str_startsWith(line, "ICON:") && (!Str_contains(line, "ANOSEL")))) {
                {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(Str_trim(Str_split(Str_sub(line, "ICON:"), "ANO")[0])), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else if ((Str_startsWith(line, "ICON:") && Str_contains(line, "ANOSEL"))) {
                {
                int32_t j2c_return_2 = ((int32_t)(strtol((const char *)(Str_trim(Str_split(Str_sub(line, "ICON:"), "ANOSEL")[0])), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_2;
                }
            }
            }
        }
        int32_t j2c_return_3 = 6;
        BufferedReader_close(reader);
        return j2c_return_3;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
