void DbExtractor_extractDb(int8_t * data, File * baseOut) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayInputStream * bais = ByteArrayInputStream_new(data);
            POIFSFileSystem * fs = J2C_TODO("new de classe externa", "POIFSFileSystem");
            DirectoryNode * root = J2C_TODO("metodo de objeto externo", "POIFSFileSystem.getRoot");
            File * rootDir = File_new(J2C_concat(File_getAbsolutePath(baseOut), "_streams"));
            if ((!File_exists(rootDir))) {
                File_mkdirs(rootDir);
            }
            DbExtractor_dumpDirectory(root, rootDir);
            J2C_TODO("close de recurso sem stub", "POIFSFileSystem");
            ByteArrayInputStream_close(bais);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
}
