void PacSpriteReader_parseZip(int8_t * zip, PacData * d) {
    J2CList * names = J2CList_new();
    J2CMap * data = J2CMap_new();
    ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(zip));
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile en;
            while (((en = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(en)) {
                    continue;
                }
                ByteArrayOutputStream * bo = ByteArrayOutputStream_new();
                int8_t * buf = J2C_NEWARR(int8_t, 8192);
                int32_t volatile n;
                while (((n = InputStream_readArray(((InputStream *)(zis)), buf)) > 0)) {
                    ByteArrayOutputStream_write(bo, buf, 0, n);
                }
                J2CList_add(names, (void *)(J2C_strkeep(ZipEntry_getName(en))));
                J2CMap_putK(data, ((const void *)((void *)(J2C_strkeep(ZipEntry_getName(en))))), (void *)((void *)(ByteArrayOutputStream_toByteArray(bo))), J2C_K_STR);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                ZipInputStream_close(zis);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            ZipInputStream_close(zis);
        }
    }
    J2CList_sortCmp(names, (J2CCmpFn)PacSpriteReader_anon1_compare, (void *)PacSpriteReader_anon1_new(), J2C_K_STR);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(names); j2c_iNone++) {
        const char * en = (const char *)J2CList_get(names, j2c_iNone);
        {
        const char * name = Str_toLower(Str_replace(en, '\\', '/'));
        int32_t slash = Str_indexOfC(name, '/');
        const char * first = ((slash > 0) ? Str_sub2(name, 0, slash) : NULL);
        if (((first != NULL) && CharT_isSubFolder(first))) {
            continue;
        }
        if ((((first == NULL) && Str_endsWith(name, ".zip")) && CharT_isSubFolder(Str_sub2(name, 0, (Str_len(name) - 4))))) {
            continue;
        }
        int8_t * b = ((int8_t *)(J2CMap_get(data, ((const void *)(en)))));
        if (Str_endsWith(name, ".dac.txt")) {
            {
            (d->dac = PacBuilder_buildDacBinary__0(b));
            }
        } else if ((((Str_endsWith(name, ".cnv.txt") || Str_endsWith(name, ".bin.txt")) || Str_endsWith(name, ".act")) || Str_endsWith(name, ".bin"))) {
            {
            continue;
            }
        } else if (Str_endsWith(name, ".cnv")) {
            {
            (d->cnv = b);
            }
        } else if (Str_endsWith(name, ".dac")) {
            {
            (d->dac = b);
            }
        } else if (FormatDetector_isTexture__1(b)) {
            {
            J2CList_add(d->images, (void *)(PacSpriteReader_decode(b, 0, J2C_ALEN(b))));
            }
        }
        }
    }
}
