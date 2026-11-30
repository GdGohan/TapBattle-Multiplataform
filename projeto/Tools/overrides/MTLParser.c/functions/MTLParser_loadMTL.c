J2CMap * MTLParser_loadMTL(Context * context, InputStream * mtlStream) {
    J2CMap * materials = J2CMap_new();
    BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
    const char * line = NULL;
    const char * currentMaterial = NULL;
    while (((line = BufferedReader_readLine(reader)) != NULL)) {
        {
        (line = Str_trim(line));
        if ((Str_isEmpty(line) || Str_startsWith(line, "#"))) {
            continue;
        }
        const char * * parts = Str_split(line, "\\s+");
        if ((J2C_ALEN(parts) == 0)) {
            continue;
        }
        if ((Str_eq(parts[0], "newmtl") && (J2C_ALEN(parts) >= 2))) {
            {
            (currentMaterial = parts[1]);
            }
        } else if (((Str_eq(parts[0], "map_Kd") && (currentMaterial != NULL)) && (J2C_ALEN(parts) >= 2))) {
            {
            const char * textureFile = parts[1];
            (textureFile = File_new(textureFile));
            /* J2C_REVIEW: try/catch aproximado */
            AndroidGLTexture * texture = AndroidGLTexture_new__0(Utility_GetGlobalWork()->gl, textureFile);
            J2CMap_put(materials, ((const void *)(currentMaterial)), (void *)(texture));
            J2C_TODO("try/catch não traduzido", "Throwable");
            }
        }
        }
    }
    BufferedReader_close(reader);
    return materials;
}
