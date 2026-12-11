/* corrigido: grava o manifesto direto no arquivo (BufferedWriter_newFile), como o Java */
void DumpCompleteness_writeManifest(File * manifest, J2CList * names) {
    BufferedWriter * w = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (w = BufferedWriter_newFile(manifest));
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(names); j2c_iNone++) {
        const char * n = (const char *)J2CList_get(names, j2c_iNone);
        {
        BufferedWriter_write(w, n);
        BufferedWriter_writeChar(w, '\n');
        }
    }
    if ((w != NULL)) {
        BufferedWriter_close(w);
    }
}
