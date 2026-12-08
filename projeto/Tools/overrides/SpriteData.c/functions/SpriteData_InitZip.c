bool SpriteData_InitZip(SpriteData *self, GlobalWork * globalWork, ByteArrayInputStream * sprZip) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            SpriteData_Clear(self, globalWork);
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = {  };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 0);
                if (setjmp(j2c_tf2.jb) == 0) {
                    ZipInputStream * zis = ZipInputStream_new(sprZip);
                    J2CList * entries = J2CList_new();
                    J2CMap * entryData = J2CMap_new();
                    ZipEntry * volatile e;
                    while (((e = ZipInputStream_getNextEntry(zis)) != NULL)) {
                        {
                        if (ZipEntry_isDirectory(e)) {
                            continue;
                        }
                        int8_t * data = BuildBinary_readAllBytes(zis);
                        J2CList_add(entries, (void *)(e));
                        J2CMap_putK(entryData, ((const void *)((void *)(J2C_strkeep(ZipEntry_getName(e))))), (void *)((void *)(data)), J2C_K_STR);
                        }
                    }
                    J2CList_sortCmp(entries, (J2CCmpFn)SpriteData_anon2_compare, (void *)SpriteData_anon2_new(self), J2C_K_PTR);
                    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
                        ZipEntry * entry = (ZipEntry *)J2CList_get(entries, j2c_iNone);
                        {
                        if (ZipEntry_isDirectory(entry)) {
                            continue;
                        }
                        const char * name = Str_toLower(ZipEntry_getName(entry));
                        int8_t * fileBytes = BuildBinary_readAllBytes(zis);
                        if (FormatDetector_isTexture__1(fileBytes)) {
                            {
                            AndroidGLTexture * texture = AndroidGLTexture_new__1();
                            if ((!AndroidGLTexture_loadTexture__3(texture, globalWork->gl, fileBytes, 0, J2C_ALEN(fileBytes), true, self->id))) {
                                {
                                bool j2c_return_3 = false;
                                ZipInputStream_close(zis);
                                J2C_ex_pop(&j2c_tf2);
                                J2C_ex_pop(&j2c_tf1);
                                return j2c_return_3;
                                }
                            }
                            J2CList_add(self->_imageList, (void *)(texture));
                            }
                        } else if (Str_endsWith(name, ".bin.txt")) {
                            {
                            ByteArrayInputStream * ba = ByteArrayInputStream_new(fileBytes);
                            int8_t * data = SprBuilder_buildBinFromText__0(ba);
                            (self->pData[0] = J2C_arrcopyOf(data, J2C_ALEN(data), sizeof(*(data))));
                            }
                        } else if (Str_endsWith(name, ".bin")) {
                            {
                            (self->pData[0] = J2C_arrcopyOf(fileBytes, J2C_ALEN(fileBytes), sizeof(*(fileBytes))));
                            }
                        }
                        }
                    }
                    ZipInputStream_close(zis);
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                }
            }
            bool j2c_return_4 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                Utility_showToast__1(Str_valueOfObj((const void *)(J2C_ex_getMessage(e))));
                return false;
            }
        }
    }
}
