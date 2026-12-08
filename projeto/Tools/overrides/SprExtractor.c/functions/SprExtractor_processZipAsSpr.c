void SprExtractor_processZipAsSpr(const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    File * sprDir = File_new2(outDir, J2C_concat(index, ".spr"));
    if ((!File_exists(sprDir))) {
        File_mkdirs(sprDir);
    }
    int8_t * seg = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, seg, 0, dataSize, sizeof(*(seg)));
    J2CList * pendingBin = J2CList_new();
    J2CList * pendingNames = J2CList_new();
    ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(seg));
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile entry;
            while (((entry = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(entry)) {
                    continue;
                }
                ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
                int8_t * buffer = J2C_NEWARR(int8_t, 4096);
                int32_t volatile len;
                while (((len = InputStream_readArray(((InputStream *)(zis)), buffer)) > 0)) {
                    ByteArrayOutputStream_write(baos, buffer, 0, len);
                }
                int8_t * fileBytes = ByteArrayOutputStream_toByteArray(baos);
                const char * name = File_getName(File_new(ZipEntry_getName(entry)));
                const char * ext = PacExtractor_getFileExtension(name);
                const char * fileIdx = Str_replaceFirst(name, J2C_concat(J2C_concat("\\.", ext), "$"), "");
                if (Str_eq(ext, "bin")) {
                    {
                    J2CList_add(pendingBin, (void *)(fileBytes));
                    J2CList_add(pendingNames, (void *)(J2C_strkeep(fileIdx)));
                    }
                } else {
                    {
                    PacExtractor_save(sprDir, J2C_concat(J2C_concat(fileIdx, "."), ext), fileBytes, 0, J2C_ALEN(fileBytes));
                    }
                }
                ZipInputStream_closeEntry(zis);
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
    for (int32_t i = 0; (i < J2CList_size(pendingBin)); (i++)) {
        {
        int8_t * textBytes = SprExtractor_sprBinExtractor(((int8_t *)(J2CList_get(pendingBin, i))), sprDir);
        SprExtractor_saveBytes(textBytes, 0, J2C_ALEN(textBytes), File_new2(sprDir, J2C_concat(((const char *)(J2CList_get(pendingNames, i))), ".bin.txt")));
        }
    }
}
