int32_t * * PacSpriteReader_parseCnvTxt(File * file) {
    J2CList * list = J2CList_new();
    BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
    const char * line = NULL;
    while (((line = BufferedReader_readLine(reader)) != NULL)) {
        {
        (line = Str_trim(line));
        if ((!Str_startsWith(line, "$SPR_"))) {
            continue;
        }
        J2CList_add(list, (void *)(J2C_ARRLIT(int32_t, 5, PacSpriteReader_extractValue(line, "$src:"), PacSpriteReader_extractValue(line, "$x:"), PacSpriteReader_extractValue(line, "$y:"), PacSpriteReader_extractValue(line, "$w:"), PacSpriteReader_extractValue(line, "$h:"))));
        }
    }
    BufferedReader_close(reader);
    return list;
}
