void SoundEffect_refreshAudioDac(SoundEffect *self) {
    File * file = AndroidData_getFile(Utility_activ, "Config/Audio.dac");
    int64_t m = (File_isFile(file) ? File_lastModified(file) : (-1LL));
    if ((m == self->audioDacStamp)) {
        return;
    }
    J2CList_clear(self->seMpSet);
    J2CList_clear(self->stopBgmRules);
    if ((m == (-1LL))) {
        {
        (self->audioDacStamp = m);
        return;
        }
    }
    BufferedReader * br = NULL;
    /* J2C_REVIEW: try/catch aproximado */
    (br = BufferedReader_newFileReader(FileReader_new(file)));
    const char * first = BufferedReader_readLine(br);
    bool rewrite = ((first == NULL) || (!Str_eq(first, "Extra audio function made by GdGohan")));
    J2CList * lines = J2CList_new();
    const char * line = NULL;
    while (((line = BufferedReader_readLine(br)) != NULL)) {
        J2CList_add(lines, (void *)(line));
    }
    BufferedReader_close(br);
    (br = NULL);
    if (rewrite) {
        {
        FileWriter * fw = FileWriter_newAppend(file, false);
        FileWriter_write(fw, "Extra audio function made by GdGohan\n");
        FileWriter_close(fw);
        J2CList_clear(lines);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(lines, j2c_iNone);
        {
        /* J2C_REVIEW: try/catch aproximado */
        if (Str_startsWith(l, "$SE_MP:")) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(Str_split(Str_trim(Str_sub(l, "$SE_MP:")), "\\s+")); j2c_iNone++) {
                const char * v = Str_split(Str_trim(Str_sub(l, "$SE_MP:")), "\\s+")[j2c_iNone];
                {
                /* J2C_REVIEW: try/catch aproximado */
                J2CList_add(self->seMpSet, J2C_box(J2C_TODO("Java boxed static API", "Integer.valueOf")));
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            }
        } else if (Str_startsWith(l, "$SE_STOPBGM:")) {
            {
            const char * * split = Str_split(l, "\\s+");
            int32_t se = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[0], "$SE_STOPBGM:"))), NULL, (int)(10))));
            int32_t time;
            if (Str_startsWith(split[1], "$TIME:")) {
                {
                (time = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[1], "$TIME:"))), NULL, (int)(10)))));
                }
            } else {
                {
                (time = (Str_startsWith(split[2], "$TIME:") ? ((int32_t)(strtol((const char *)(Str_trim(Str_sub(split[2], "$TIME:"))), NULL, (int)(10)))) : 0));
                }
            }
            J2CList_add(self->stopBgmRules, (void *)(J2C_ARRLIT(int32_t, 2, se, time)));
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    J2C_TODO("finally só no fluxo normal");
    if ((br != NULL)) {
        /* J2C_REVIEW: try/catch aproximado */
        BufferedReader_close(br);
        J2C_TODO("try/catch não traduzido", "Throwable");
    }
    (self->audioDacStamp = (File_isFile(file) ? File_lastModified(file) : (-1LL)));
}
