void DumpCompleteness_closeQuietly(Closeable * c) {
    if ((c == NULL)) {
        return;
    }
    /* j2c_virt_close_0 despacha por ID de classe e ignora os streams do shim: o close virava no-op e o ultimo buffer
       do copy() so ia para o disco na saida do processo (o build lia o .dac.txt cortado). fp e o 1o membro de
       InputStream/OutputStream/BufferedWriter. */
    FILE * * fp = (FILE * *)c;
    if (*fp != NULL) {
        fclose(*fp);
        *fp = NULL;
    }
}
