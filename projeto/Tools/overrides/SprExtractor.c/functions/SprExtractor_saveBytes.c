/* corrigido: antes usava BufferedOutputStream (J2C_TODO) e nao gravava nada. Agora grava
 * como o Java: FileOutputStream + write(src, pos, size). */
void SprExtractor_saveBytes(int8_t * src, int32_t pos, int32_t size, File * out) {
    FileOutputStream * fos = FileOutputStream_new(out);
    if (fos != NULL) {
        OutputStream_write(&fos->out, (const uint8_t *)src, pos, size);
        OutputStream_flush(&fos->out);
        FileOutputStream_close(fos);
    }
}
