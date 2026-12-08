void PacExtractor_extractZipPack(const char * pacFileName, int8_t * src, int32_t cnvType, File * outDir) {
    ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(src));
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile entry;
            while (((entry = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                File * outFile = File_new2(outDir, ZipEntry_getName(entry));
                if (ZipEntry_isDirectory(entry)) {
                    {
                    if (((!File_exists(outFile)) && (!File_mkdirs(outFile)))) {
                        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Could not create folder: ", File_getAbsolutePath(outFile))))))) { J2C_ex_pop(&j2c_tf1); ZipInputStream_close(zis); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                    }
                    continue;
                    }
                }
                File * parent = File_getParentFile(outFile);
                if (((!File_exists(parent)) && (!File_mkdirs(parent)))) {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)(J2C_concat("Could not create folder: ", File_getAbsolutePath(parent))))))) { J2C_ex_pop(&j2c_tf1); ZipInputStream_close(zis); return; }   /* ninguem captura: sai como o Java (sem o crash) */
                }
                ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
                int8_t * buffer = J2C_NEWARR(int8_t, 4096);
                int32_t volatile len;
                while (((len = InputStream_readArray(((InputStream *)(zis)), buffer)) > 0)) {
                    ByteArrayOutputStream_write(baos, buffer, 0, len);
                }
                int8_t * fileBytes = ByteArrayOutputStream_toByteArray(baos);
                int32_t dataPos = 0;
                int32_t size = J2C_ALEN(fileBytes);
                const char * ext = PacExtractor_getFileExtension(ZipEntry_getName(entry));
                int32_t volatile type;
                if (Str_eq(ext, "act")) {
                    (type = PacExtractor_TYPE_ACT);
                } else if (Str_eq(ext, "bin")) {
                    (type = PacExtractor_TYPE_BIN);
                } else if (Str_eq(ext, "cnv")) {
                    (type = PacExtractor_TYPE_CNV);
                } else if (Str_eq(ext, "dac")) {
                    (type = PacExtractor_TYPE_DAC);
                } else if (Str_eq(ext, "spr")) {
                    (type = PacExtractor_TYPE_SPR);
                } else if (Str_eq(ext, "gdt")) {
                    (type = PacExtractor_TYPE_GDT);
                } else if (Str_eq(ext, "db")) {
                    (type = PacExtractor_TYPE_DB);
                } else if (Str_eq(ext, "dat")) {
                    (type = PacExtractor_TYPE_DAT);
                } else {
                    (type = (-1));
                }
                const char * idx = Str_replaceFirst(ZipEntry_getName(entry), J2C_concat(J2C_concat("\\.", ext), "$"), "");
                if ((type == PacExtractor_TYPE_SPR)) {
                    {
                    SprExtractor_processZipAsSpr(idx, fileBytes, dataPos, size, outDir);
                    }
                } else if (((((((type == PacExtractor_TYPE_BIN) || (type == PacExtractor_TYPE_CNV)) || (type == PacExtractor_TYPE_DAC)) || (type == PacExtractor_TYPE_ACT)) || (type == PacExtractor_TYPE_GDT)) || (type == PacExtractor_TYPE_DB))) {
                    {
                    PacExtractor_processEntryWithIndex(pacFileName, idx, fileBytes, dataPos, size, type, cnvType, outDir);
                    }
                } else {
                    {
                    PacExtractor_save(outDir, J2C_concat(J2C_concat(idx, "."), ext), fileBytes, dataPos, size);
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
}
