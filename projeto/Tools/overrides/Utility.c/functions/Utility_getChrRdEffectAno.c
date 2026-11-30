int32_t Utility_getChrRdEffectAno(int32_t i, int32_t i2) {
    if ((i < 0)) {
        return (-2);
    } else if ((i >= J2C_ALEN(Utility_checkInt3))) {
        (Utility_checkInt3 = (int32_t *)J2C_arrcopyOf(Utility_checkInt3, (i + 1), sizeof(int32_t)));
    }
    if ((Utility_checkInt3[i] != (-1))) {
        return Utility_checkInt3[i];
    }
    (Utility_checkInt3[i] = (-2));
    File * saveFile = Utility_getFile("Config/ChrBgEffectAno.dac");
    if ((!File_exists(saveFile))) {
        {
        return (-2);
        }
    }
    const char * str = ((i2 == 178) ? "Render:" : NULL);
    if ((str == NULL)) {
        return (-2);
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (((Str_startsWith(line, J2C_concat(str, Str_valueOfI((int32_t)(i)))) || Str_startsWith(line, J2C_concat(J2C_concat(str, " "), Str_valueOfI((int32_t)(i))))) && Str_contains(line, "="))) {
                {
                (Utility_checkInt3[i] = ((int32_t)(strtol((const char *)(Str_split(line, "=")[1]), NULL, (int)(10)))));
                int32_t j2c_return_1 = Utility_checkInt3[i];
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                continue;
            }
            }
        }
        int32_t j2c_return_2 = (-2);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
