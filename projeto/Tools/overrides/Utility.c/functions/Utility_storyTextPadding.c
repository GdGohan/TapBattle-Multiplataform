int32_t Utility_storyTextPadding(int32_t i) {
    int32_t * defaultPadding = J2C_ARRLIT(int32_t, 4, 40, 60, 40, 60);
    File * saveFile = Utility_getFile("Config/StoryMode.ini");
    if ((!File_exists(saveFile))) {
        {
        return defaultPadding[i];
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if ((!Str_startsWith(line, "textpadding="))) {
                continue;
            }
            const char * * values = Str_split(Str_sub(line, "textpadding="), ",");
            if ((((i >= 0) && (i < J2C_ALEN(values))) && Utility_isNumber(J2C_TODO("String.replaceAll")))) {
                {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(J2C_TODO("String.replaceAll")), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                {
                int32_t j2c_return_2 = defaultPadding[i];
                BufferedReader_close(reader);
                return j2c_return_2;
                }
            }
            }
        }
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return defaultPadding[i];
}
