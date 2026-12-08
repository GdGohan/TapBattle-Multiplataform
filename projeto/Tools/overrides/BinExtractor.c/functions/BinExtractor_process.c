/* parcial: 0 TODO */
void BinExtractor_process(const char * pacName, const char * fileName, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir) {
    int32_t pastaFixa = (-1);
    const char * name = Str_toLower(pacName);
    if (Str_eq(name, "gamedata.pac")) {
        (pastaFixa = 0);
    } else if (Str_eq(name, "text00.pac")) {
        (pastaFixa = 3);
    } else if (Str_matches(name, "char\\d{2}\\.pac")) {
        (pastaFixa = 4);
    } else if (Str_matches(name, "card\\d{3}\\.pac")) {
        (pastaFixa = 5);
    } else if (Str_matches(name, "back\\d{2}\\.pac")) {
        (pastaFixa = 6);
    }
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    if ((J2C_ALEN(data) < 2)) {
        return;
    }
    int32_t count = ((data[0] & 0xFF) | ((data[1] & 0xFF) << 8));
    if ((((count * 8) + 2) > J2C_ALEN(data))) {
        {
        (count = ((J2C_ALEN(data) - 2) / 8));
        }
    }
    int32_t * offsets = J2C_NEWARR(int32_t, (count + 1));
    int32_t * cols = J2C_NEWARR(int32_t, count);
    int32_t * rows = J2C_NEWARR(int32_t, count);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t p = (2 + (i * 8));
        (offsets[i] = ((((data[p] & 0xFF) | ((data[(p + 1)] & 0xFF) << 8)) | ((data[(p + 2)] & 0xFF) << 16)) | ((data[(p + 3)] & 0xFF) << 24)));
        (cols[i] = ((data[(p + 4)] & 0xFF) | ((data[(p + 5)] & 0xFF) << 8)));
        (rows[i] = ((data[(p + 6)] & 0xFF) | ((data[(p + 7)] & 0xFF) << 8)));
        }
    }
    (offsets[count] = J2C_ALEN(data));
    const char * ext = (((pastaFixa == 0) || (pastaFixa == 3)) ? ".dac.txt" : ".bin.txt");
    File * outFile = File_new2(outDir, J2C_concat(fileName, ext));
    /* Gera o texto detalhado e confere o ARQUIVO INTEIRO compilado de volta
     * (não só bloco a bloco): se a tabela de posições ou algum formato
     * detalhado não reproduzir os bytes exatos, refaz tudo em $RAW, que é
     * sempre identidade. É o que garante que o Dump do gamedata/text00
     * compile e o jogo leia exatamente o mesmo BIN.
     * (j2c ainda não gera BufferedWriter/OutputStreamWriter: escreve direto
     * no arquivo com BufferedWriter_newFile.) */
    const char * text = BinExtractor_buildText(data, count, offsets, cols, rows, pastaFixa, name, false);
    if ((!BinExtractor_roundTrips(text, data))) {
        const char * raw = BinExtractor_buildText(data, count, offsets, cols, rows, pastaFixa, name, true);
        if (BinExtractor_roundTrips(raw, data)) {
            (text = J2C_concat("// O formato detalhado deste BIN não volta byte a byte: gravado só em $RAW.\n", raw));
        } else {
            /* Ultimo recurso (ex.: offsets fora de ordem, ou folga na tabela
             * antes do primeiro bloco, que o formato do Dump nao guarda): ainda
             * e o dado cru. Avisa, porque o build deste Dump vai divergir. */
            fprintf(stderr, "BinExtractor: o BIN de %s (%s) nao volta byte a byte; gravado em $RAW\n", fileName, name);
            (text = raw);
        }
    }
    {
        BufferedWriter * w = BufferedWriter_newFile(outFile);
        BufferedWriter_write(w, text);
        BufferedWriter_flush(w);
        BufferedWriter_close(w);
    }
}
