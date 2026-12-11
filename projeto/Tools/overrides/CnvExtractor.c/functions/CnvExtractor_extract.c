/* corrigido: grava o .cnv.txt direto no arquivo (BufferedWriter_newFile), como o Java */
void CnvExtractor_extract(int8_t * segment, File * outFile, bool isChar) {
    int32_t total = (J2C_ALEN(segment) / 9);
    BufferedWriter * writer = BufferedWriter_newFile(outFile);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    BufferedWriter_write(writer, "CNV_TXT_ {\n");
    for (int32_t idx = 0; (idx < total); (idx++)) {
        {
        int32_t base = (idx * 9);
        int32_t src = (segment[base] & 0xFF);
        int32_t x = CnvExtractor_readShortBE(segment, (base + 1));
        int32_t y = CnvExtractor_readShortBE(segment, (base + 3));
        int32_t w = CnvExtractor_readShortBE(segment, (base + 5));
        int32_t h = CnvExtractor_readShortBE(segment, (base + 7));
        if (isChar) {
            {
            (x <<= 1);
            (y <<= 1);
            (w <<= 1);
            (h <<= 1);
            }
        }
        BufferedWriter_write(writer, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("   $SPR_", Str_valueOfI((int32_t)(idx))), ":{"), "$src:"), Str_valueOfI((int32_t)(src))), ", $x:"), Str_valueOfI((int32_t)(x))), ", $y:"), Str_valueOfI((int32_t)(y))), ", $w:"), Str_valueOfI((int32_t)(w))), ", $h:"), Str_valueOfI((int32_t)(h))), "},\n"));
        }
    }
    BufferedWriter_write(writer, "}\n");
    BufferedWriter_close(writer);
}
