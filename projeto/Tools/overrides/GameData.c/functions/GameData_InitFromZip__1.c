bool GameData_InitFromZip__1(GameData *self, GlobalWork * globalWork, int8_t * zip, int32_t i, const char * str, const char * sub) {
    GameData_Dispose(self, globalWork);
    /* J2C_REVIEW: try/catch aproximado */
    {
        ZipInputStream * zis = J2C_TODO("new de classe externa", "ZipInputStream");
        J2CList * entries = J2CList_new();
        J2CMap * entryData = J2CMap_new();
        ZipEntry * entry;
        while (((entry = J2C_TODO("metodo de objeto externo", "ZipInputStream.getNextEntry")) != NULL)) {
            {
            if (J2C_TODO("metodo de objeto externo", "ZipEntry.isDirectory")) {
                continue;
            }
            int8_t * data = BuildBinary_readAllBytes(zis);
            J2CList_add(entries, (void *)(entry));
            J2CMap_put(entryData, ((const void *)(J2C_TODO("metodo de objeto externo", "ZipEntry.getName"))), (void *)(data));
            }
        }
        J2C_TODO("metodo de objeto sem tipo", "sort");
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
            ZipEntry * e = (ZipEntry *)J2CList_get(entries, j2c_iNone);
            {
            const char * name = J2C_TODO("metodo de objeto sem tipo", "toLowerCase");
            int32_t slash = Str_indexOfC(name, '/');
            const char * first = ((slash > 0) ? Str_sub2(name, 0, slash) : NULL);
            if ((sub == NULL)) {
                {
                if (((first != NULL) && CharT_isSubFolder(first))) {
                    continue;
                }
                if ((((first == NULL) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
                    continue;
                }
                }
            } else {
                {
                if (((first == NULL) || (!Str_eq(first, sub)))) {
                    continue;
                }
                (name = Str_sub(name, (slash + 1)));
                }
            }
            int8_t * data = ((int8_t *)(J2CMap_get(entryData, ((const void *)(J2C_TODO("metodo de objeto externo", "ZipEntry.getName"))))));
            ByteArrayInputStream * ba = J2C_TODO("new de classe externa", "ByteArrayInputStream");
            if (Str_endsWith(name, ".dac.txt")) {
                {
                int8_t * data2 = (Str_eq(Str_toLower(str), "gamedata") ? BinBuilder_build__2(PacBuilder_readFastText(ba)) : (Str_eq(Str_toLower(str), "text00") ? Text00Builder_build__1(PacBuilder_readFastText(ba)) : PacBuilder_buildDacBinary__0(data)));
                if ((i != GameData_TYPE_DAC)) {
                    (self->data[GameData_TYPE_DAC] = data2);
                } else {
                    {
                    GameData_binCnv__0(self, data2, 0, J2C_ALEN(data2));
                    }
                }
                }
            } else if (Str_endsWith(name, ".cnv.txt")) {
                {
                int8_t * data2 = CnvBuilder_build__2(str, PacBuilder_readFastText(ba));
                if ((i != GameData_TYPE_CNV)) {
                    (self->data[GameData_TYPE_CNV] = data);
                } else {
                    {
                    GameData_binCnv__0(self, data2, 0, J2C_ALEN(data2));
                    }
                }
                }
            } else if (Str_endsWith(name, ".bin.txt")) {
                {
                int8_t * data2 = BinBuilder_build__2(PacBuilder_readFastText(ba));
                if ((i != GameData_TYPE_CNV)) {
                    (self->data[GameData_TYPE_CNV] = data);
                } else {
                    {
                    GameData_binCnv__0(self, data2, 0, J2C_ALEN(data2));
                    }
                }
                }
            } else if (Str_endsWith(name, ".cnv")) {
                {
                if ((i != GameData_TYPE_CNV)) {
                    (self->data[GameData_TYPE_CNV] = data);
                } else {
                    GameData_binCnv__0(self, data, 0, J2C_ALEN(data));
                }
                }
            } else if (Str_endsWith(name, ".act")) {
                {
                if ((i != GameData_TYPE_ACT)) {
                    (self->data[GameData_TYPE_ACT] = data);
                } else {
                    GameData_binCnv__0(self, data, 0, J2C_ALEN(data));
                }
                }
            } else if (Str_endsWith(name, ".bin")) {
                {
                if ((i != GameData_TYPE_BIN)) {
                    (self->data[GameData_TYPE_BIN] = data);
                } else {
                    GameData_binCnv__0(self, data, 0, J2C_ALEN(data));
                }
                }
            } else if (Str_endsWith(name, ".dac")) {
                {
                if ((i != GameData_TYPE_DAC)) {
                    (self->data[GameData_TYPE_DAC] = data);
                } else {
                    GameData_binCnv__0(self, data, 0, J2C_ALEN(data));
                }
                }
            } else if (FormatDetector_isTexture__1(data)) {
                {
                AndroidGLTexture * tex = AndroidGLTexture_new__1();
                AndroidGLTexture_loadTexture__3(tex, globalWork->gl, data, 0, J2C_ALEN(data), true, self->id);
                J2CList_add(self->imageList, (void *)(tex));
                }
            } else if (Str_endsWith(name, ".spr")) {
                {
                (self->sprite = SpriteData_new());
                (self->sprite->id = self->id);
                SpriteData_InitZip(self->sprite, globalWork, J2C_TODO("new de classe externa", "ByteArrayInputStream"));
                }
            } else if (Str_endsWith(name, ".wav")) {
                {
                (self->sound[(self->iSoundCount++)] = data);
                }
            } else {
                {
                const char * type = GameData_detectOBJorMTL(data);
                if ((Str_eq(GameData_detectOBJorMTL(data), "OBJ") && (GameData_obj != NULL))) {
                    {
                    if ((!GameData_contains(self, GameData_obj, data))) {
                        J2CList_add(GameData_obj, (void *)(data));
                    }
                    }
                } else if ((Str_eq(GameData_detectOBJorMTL(data), "MTL") && (GameData_mtl != NULL))) {
                    {
                    if ((!GameData_contains(self, GameData_mtl, data))) {
                        {
                        J2CList_add(GameData_mtl, (void *)(data));
                        if ((J2CList_size(GameData_obj) != J2CList_size(GameData_mtl))) {
                            continue;
                        }
                        for (int32_t v = 0; (v < J2CList_size(GameData_obj)); (v++)) {
                            {
                            if (((((int8_t *)(J2CList_get(GameData_obj, v))) != NULL) && (((int8_t *)(J2CList_get(GameData_mtl, v))) != NULL))) {
                                {
                                AndroidGLModelWithTransform * model = Utility_createModel__1(((int8_t *)(J2CList_get(GameData_obj, v))), ((int8_t *)(J2CList_get(GameData_mtl, v))), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                                J2CList_add(self->models, (void *)(model));
                                }
                            }
                            }
                        }
                        (GameData_temp = self);
                        }
                    }
                    }
                }
                }
            }
            }
        }
        J2C_TODO("close de recurso sem stub", "ZipInputStream");
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return true;
}
