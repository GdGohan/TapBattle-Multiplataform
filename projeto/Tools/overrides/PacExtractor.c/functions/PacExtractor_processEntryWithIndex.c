/* completo: preserve GDT e o DAC especial de gamedata como binario exato no port C. */
void PacExtractor_processEntryWithIndex(const char * packName, const char * idx, int8_t * src, int32_t dataPos, int32_t size, int32_t type, int32_t cnvType, File * outDir) {
    switch (type) {
    case 0x706E6700:
        PacExtractor_save(outDir, J2C_concat(idx, ".png"), src, dataPos, size);
        break;
    case 0x77617600:
        PacExtractor_save(outDir, J2C_concat(idx, ".wav"), src, dataPos, size);
        break;
    case 0x76696400:
        PacExtractor_save(outDir, J2C_concat(idx, ".mp4"), src, dataPos, size);
        break;
    case 0x77656200:
        PacExtractor_save(outDir, J2C_concat(idx, ".webp"), src, dataPos, size);
        break;
    case 0x61637400:
        ActExtractor_process(packName, idx, src, dataPos, size, outDir);
        PacExtractor_save(outDir, J2C_concat(idx, ".act"), src, dataPos, size);
        break;
    case 0x67647400:
        /* GDT e carregado como binario; evitar o OutputStreamWriter TODO do C. */
        PacExtractor_save(outDir, J2C_concat(idx, ".gdt"), src, dataPos, size);
        break;
    case 0x64620000:
        DbExtractor_process(packName, idx, src, dataPos, size, outDir);
        PacExtractor_save(outDir, J2C_concat(idx, ".db"), src, dataPos, size);
        break;
    case 0x64617400:
        PacExtractor_save(outDir, J2C_concat(idx, ".dat"), src, dataPos, size);
        break;
    case 0x62696E00:
        BinExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        break;
    case 0x636E7600:
        CnvExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        break;
    case 0x64616300:
        if (((cnvType == 3) && Str_eqIC(packName, "gamedata.pac"))) {
            /* Neste PAC o segmento DAC e a tabela BIN global lida por binCnv; copiar sem parse/rebuild. */
            PacExtractor_save(outDir, J2C_concat(idx, ".dac"), src, dataPos, size);
        } else if (((cnvType == 3) && Str_eqIC(packName, "text00.pac"))) {
            Text00Extractor_process(packName, idx, src, dataPos, size, outDir);
        } else {
            DacExtractor_process(packName, idx, src, dataPos, size, cnvType, outDir);
        }
        break;
    case 0x73707200:
        SprExtractor_process(packName, idx, src, dataPos, size, outDir);
        break;
    }
}
