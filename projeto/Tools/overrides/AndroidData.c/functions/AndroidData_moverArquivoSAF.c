void AndroidData_moverArquivoSAF(AndroidData *self, Uri * origemUri, File * destino) {
    /* J2C_REVIEW: try/catch aproximado */
    {
        InputStream * is = J2C_TODO("metodo de objeto sem tipo", "openInputStream");
        FileOutputStream * os = FileOutputStream_new(destino);
        if (((is != NULL) && (os != NULL))) {
            {
            int8_t * buffer = J2C_NEWARR(int8_t, 1024);
            int32_t len;
            while (((len = InputStream_readArray(is, buffer)) > 0)) {
                {
                OutputStream_write(&os->out, (const uint8_t *)buffer, 0, len);
                }
            }
            }
        }
        FileOutputStream_close(os);
        InputStream_close(is);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
