bool GameData_InitFromFolder(GameData *self, GlobalWork * globalWork, File * folder, int32_t i) {
    GameData_Dispose(self, globalWork);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * * files = File_listFiles(folder);
            if ((files == NULL)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)GameData_anon1_compare, (void *)GameData_anon1_new(self), J2C_K_STR);
            const char * folderName = File_getName(folder);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * f = files[j2c_iNone];
                {
                int8_t * volatile data = NULL;
                const char * name = Str_toLower(File_getName(f));
                if (((File_isFile(f) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
                    continue;
                }
                if (File_isFile(f)) {
                    {
                    {
                        J2CExFrame j2c_tf3;
                        static const int32_t j2c_tc3[] = { J2C_EX_Exception };
                        J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                        if (setjmp(j2c_tf3.jb) == 0) {
                            (data = Utility_getBytes(FileInputStream_new(f)));
                            J2C_ex_pop(&j2c_tf3);
                        } else {
                            void *j2c_te3 = j2c_tf3.exc;
                            if (J2C_ex_is(j2c_te3, J2C_EX_Exception)) {
                                void * e = j2c_te3;
                                (void)e;
                                continue;
                            }
                        }
                    }
                    if (Str_endsWith(name, ".cnv")) {
                        {
                        if ((Str_contains(folderName, "gamedata") || Str_contains(folderName, "text00"))) {
                            {
                            if ((i != GameData_TYPE_CNV)) {
                                (self->data[GameData_TYPE_CNV] = data);
                            }
                            continue;
                            }
                        }
                        if ((i != GameData_TYPE_CNV)) {
                            (self->data[GameData_TYPE_CNV] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".act")) {
                        {
                        if ((i != GameData_TYPE_ACT)) {
                            (self->data[GameData_TYPE_ACT] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".bin")) {
                        {
                        if ((i != GameData_TYPE_BIN)) {
                            (self->data[GameData_TYPE_BIN] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
                        }
                        }
                    } else if (Str_endsWith(name, ".dac")) {
                        {
                        if ((i != GameData_TYPE_DAC)) {
                            (self->data[GameData_TYPE_DAC] = data);
                        } else {
                            j2c_virt_binCnv_3((void *)(self), data, 0, J2C_ALEN(data));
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
                        SpriteData_Init__1(self->sprite, globalWork, data);
                        }
                    } else if (Str_endsWith(name, ".wav")) {
                        {
                        (self->sound[(self->iSoundCount++)] = data);
                        }
                    } else if (GameData_isDumpTextFile(name)) {
                        {
                        }
                    } else if ((Str_eq(GameData_detectOBJorMTL(data), "OBJ") && (GameData_obj != NULL))) {
                        {
                        bool volatile exists = false;
                        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(GameData_obj); j2c_iNone++) {
                            int8_t * item = (int8_t *)J2CList_get(GameData_obj, j2c_iNone);
                            {
                            if (J2C_arrEquals(item, data, sizeof(*(item)))) {
                                {
                                (exists = true);
                                break;
                                }
                            }
                            }
                        }
                        if ((!exists)) {
                            {
                            J2CList_add(GameData_obj, (void *)(data));
                            }
                        }
                        }
                    } else if ((Str_eq(GameData_detectOBJorMTL(data), "MTL") && (GameData_mtl != NULL))) {
                        {
                        bool volatile exists = false;
                        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(GameData_mtl); j2c_iNone++) {
                            int8_t * item = (int8_t *)J2CList_get(GameData_mtl, j2c_iNone);
                            {
                            if (J2C_arrEquals(item, data, sizeof(*(item)))) {
                                {
                                (exists = true);
                                break;
                                }
                            }
                            }
                        }
                        if ((!exists)) {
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
                } else if (Str_endsWith(name, ".spr")) {
                    {
                    {
                        J2CExFrame j2c_tf4;
                        static const int32_t j2c_tc4[] = { J2C_EX_Exception };
                        J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
                        if (setjmp(j2c_tf4.jb) == 0) {
                            (self->sprite = SpriteData_new());
                            (self->sprite->id = self->id);
                            SpriteData_Init__3(self->sprite, globalWork, f);
                            J2C_ex_pop(&j2c_tf4);
                        } else {
                            void *j2c_te4 = j2c_tf4.exc;
                            if (J2C_ex_is(j2c_te4, J2C_EX_Exception)) {
                                void * e = j2c_te4;
                                (void)e;
                                Utility_showToast__1(Str_valueOfObj((const void *)(J2C_ex_getMessage(e))));
                            }
                        }
                    }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat("InitFromFolder ", ((const char *)(folder))), ": "), J2C_ex_toString(e)));
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
    return true;
}
