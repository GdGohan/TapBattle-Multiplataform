/* j2c v4: hdatGD */
#include "j2c_all.h"

const char * * hdatGD_DOC_GD0;
const char * * hdatGD_NOMES_GD2;
const char * * hdatGD_DOC_GD2;
const char * * hdatGD_NOMES_GD4;
const char * * hdatGD_DOC_GD4;
const char * * hdatGD_NOMES_GD5;
const char * * hdatGD_DOC_GD5;
const char * * hdatGD_DOC_GD8;
const char * * hdatGD_DOC_GD9;
const char * * hdatGD_DOC_GD41;
const char * * hdatGD_DOC_GD42;
const char * * hdatGD_DOC_GD53;
const char * * hdatGD_DOC_GD54;
int32_t hdatGD_HDAT3_COLS;
const char * * hdatGD_HDAT3_NOMES;
int32_t hdatGD_HDAT50_COLS;
int32_t hdatGD_HDAT146_SHORTS_POR_ENTRADA;
int32_t hdatGD_HDAT147_COLS;
int32_t hdatGD_HDAT147_ROWS;
const char * * hdatGD_HDAT147_NOMES;
int32_t hdatGD_HDAT148_COLS;
int32_t hdatGD_HDAT153_COLS;
int32_t hdatGD_HDAT153_ESFERAS_POR_ROUND;
int32_t hdatGD_HDAT156_COLS;
int32_t hdatGD_HDAT156_BOTOES;
int32_t hdatGD_HDAT157_CARTAS_POR_DECK;
int32_t hdatGD_HDAT163_STRIDE;
int32_t hdatGD_HDAT164_COLS;
const char * * hdatGD_NOMES_EFEITO;
int32_t hdatGD_HDATCARTAS_NIVEIS_PADRAO;
int32_t hdatGD_HDATCARTAS_LINHAS_PADRAO;
const char * * hdatGD_HDATCARTAS_NOMES;
int32_t hdatGD_DANO_STRIDE;
void hdatGD___init(hdatGD *self) {
    if (!self) return;
}

hdatGD *hdatGD_new(void) {
    hdatGD *self = (hdatGD *)J2C_OBJECT_CALLOC(1, sizeof(hdatGD));
    if (!self) return NULL;
    self->__cls = hdatGD_CLSID;
    hdatGD___init(self);
    return self;
}

/* completo: 0 TODO */
bool hdatGD_processExtraction(BufferedWriter * w, int8_t * data, int32_t hdat, int32_t xsize, int32_t ysize) {
    switch (hdat) {
    case 0:
        return HdatTabela_escrever(w, "$BONUS_EXP_DESEMPENHO", hdatGD_DOC_GD0, data, xsize, ysize, true, NULL);
    case 2:
        return HdatTabela_escrever(w, "$DISTANCIAS_IA", hdatGD_DOC_GD2, data, xsize, ysize, false, hdatGD_NOMES_GD2);
    case 4:
        return HdatTabela_escrever(w, "$PROGRESSAO_ARCADE", hdatGD_DOC_GD4, data, xsize, ysize, false, hdatGD_NOMES_GD4);
    case 5:
        return HdatTabela_escrever(w, "$MULTIPLICADOR_COMBO", hdatGD_DOC_GD5, data, xsize, ysize, true, hdatGD_NOMES_GD5);
    case 8:
        return HdatTabela_escrever(w, "$MAPA_FONTE", hdatGD_DOC_GD8, data, xsize, ysize, false, NULL);
    case 9:
        return HdatTabela_escrever(w, "$CONFIG_CENA", hdatGD_DOC_GD9, data, xsize, ysize, true, NULL);
    case 41:
        return HdatTabela_escrever(w, "$BP_POR_ESTAGIO", hdatGD_DOC_GD41, data, xsize, ysize, false, NULL);
    case 42:
        return HdatTabela_escrever(w, "$BP_CHEFE", hdatGD_DOC_GD42, data, xsize, ysize, false, NULL);
    case 53:
        if (((xsize == 1) && (ysize == 22))) {
            return hdatGD_exHDAT51_134(w, data, xsize, ysize, (hdat - 51));
        }
        return HdatTabela_escrever(w, "$PROB_RECOMPENSA", hdatGD_DOC_GD53, data, xsize, ysize, false, NULL);
    case 54:
        if (((xsize == 1) && (ysize == 22))) {
            return hdatGD_exHDAT51_134(w, data, xsize, ysize, (hdat - 51));
        }
        return HdatTabela_escrever(w, "$TRANSFORMACAO", hdatGD_DOC_GD54, data, xsize, ysize, false, NULL);
    case 3:
        hdatGD_exHDAT3(w, data, xsize, ysize);
        return true;
    case 43:
        hdatGD_exHDAT43(w, data, xsize, ysize);
        return true;
    case 50:
        hdatGD_exHDAT50(w, data, xsize, ysize);
        return true;
    case 136:
        hdatGD_exHDAT136(w, data, xsize, ysize);
        return true;
    case 145:
        hdatGD_exHDAT145(w, data, xsize, ysize);
        return true;
    case 146:
        hdatGD_exHDAT146(w, data, xsize, ysize);
        return true;
    case 147:
        hdatGD_exHDAT147(w, data, xsize, ysize);
        return true;
    case 148:
        hdatGD_exHDAT148(w, data, xsize, ysize);
        return true;
    case 149:
        hdatGD_exHDAT149(w, data, xsize, ysize);
        return true;
    case 150:
        hdatGD_exHDAT150(w, data, xsize, ysize);
        return true;
    case 153:
        hdatGD_exHDAT153(w, data, xsize, ysize);
        return true;
    case 155:
        hdatGD_exHDAT155(w, data, xsize, ysize);
        return true;
    case 156:
        hdatGD_exHDAT156(w, data, xsize, ysize);
        return true;
    case 157:
        hdatGD_exHDAT157(w, data, xsize, ysize);
        return true;
    case 158:
        hdatGD_exHDAT158(w, data, xsize, ysize);
        return true;
    case 160:
        hdatGD_exHDAT160(w, data, xsize, ysize);
        return true;
    case 161:
        hdatGD_exHDAT161(w, data, xsize, ysize);
        return true;
    case 162:
        hdatGD_exHDAT162(w, data, xsize, ysize);
        return true;
    case 163:
        hdatGD_exHDAT163(w, data, xsize, ysize);
        return true;
    case 164:
        hdatGD_exHDAT164(w, data, xsize, ysize);
        return true;
    case 165:
        hdatGD_exHDAT165(w, data, xsize, ysize);
        return true;
    case 166:
        hdatGD_exHDAT166(w, data, xsize, ysize);
        return true;
    case 167:
        hdatGD_exHDAT167(w, data, xsize, ysize);
        return true;
    default:
        if (((hdat >= 10) && (hdat <= 39))) {
            {
            hdatGD_exHDATDanoGD(w, data, xsize, ysize, (hdat - 10));
            return true;
            }
        }
        if (((hdat >= 51) && (hdat <= 135))) {
            return hdatGD_exHDAT51_134(w, data, xsize, ysize, (hdat - 51));
        }
        if (((hdat >= 170) && (hdat <= 250))) {
            return hdatGD_exHDATCartas(w, data, xsize, ysize, (hdat - 170));
        }
        return false;
    }
}

/* completo: 0 TODO */
int8_t * hdatGD_processBuild(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    if (Str_contains(block, "$BONUS_EXP_DESEMPENHO")) {
        return HdatTabela_compilar(block, xsize, ysize, true, NULL, 0, reporter);
    }
    if (Str_contains(block, "$DISTANCIAS_IA")) {
        return HdatTabela_compilar(block, xsize, ysize, false, hdatGD_NOMES_GD2, 2, reporter);
    }
    if (Str_contains(block, "$PROGRESSAO_ARCADE")) {
        return HdatTabela_compilar(block, xsize, ysize, false, hdatGD_NOMES_GD4, 4, reporter);
    }
    if (Str_contains(block, "$MULTIPLICADOR_COMBO")) {
        return HdatTabela_compilar(block, xsize, ysize, true, hdatGD_NOMES_GD5, 5, reporter);
    }
    if (Str_contains(block, "$MAPA_FONTE")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 8, reporter);
    }
    if (Str_contains(block, "$CONFIG_CENA")) {
        return HdatTabela_compilar(block, xsize, ysize, true, NULL, 9, reporter);
    }
    if (Str_contains(block, "$BP_POR_ESTAGIO")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 41, reporter);
    }
    if (Str_contains(block, "$BP_CHEFE")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 42, reporter);
    }
    if (Str_contains(block, "$PROB_RECOMPENSA")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 53, reporter);
    }
    if (Str_contains(block, "$TRANSFORMACAO")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 54, reporter);
    }
    if (Str_contains(block, "$IA_COMPORTAMENTO")) {
        return hdatGD_bdHDAT3(block, reporter);
    }
    if (Str_contains(block, "$EXP_NEXT_LEVEL")) {
        return hdatGD_bdHDAT43(block, reporter);
    }
    if (Str_contains(block, "$FORMACAO")) {
        return hdatGD_bdHDAT50(block, reporter);
    }
    if (Str_contains(block, "$LOJA_CARTAS")) {
        return hdatGD_bdHDAT136(block, xsize, reporter);
    }
    if (Str_contains(block, "$PERSONAGENS_EXCLUIDOS_CPU")) {
        return hdatGD_bdHDAT145(block, reporter);
    }
    if (Str_contains(block, "$RESULTADO_DISPUTA_KI")) {
        return hdatGD_bdHDAT146(block, reporter);
    }
    if (Str_contains(block, "$DIFICULDADE_DISPUTA")) {
        return hdatGD_bdHDAT147(block, reporter);
    }
    if (Str_contains(block, "$PADROES_BONUS_PUSH")) {
        return hdatGD_bdHDAT148(block, reporter);
    }
    if (Str_contains(block, "$TIERS_PODER_DECK")) {
        return hdatGD_bdHDAT149(block, reporter);
    }
    if (Str_contains(block, "$SCORE_EVENTOS_CUTSCENE")) {
        return hdatGD_bdHDAT150(block, reporter);
    }
    if (Str_contains(block, "$ESFERAS_DRAGAO")) {
        return hdatGD_bdHDAT153(block, reporter);
    }
    if (Str_contains(block, "$BONUS_AFINIDADE")) {
        return hdatGD_bdHDAT155(block, reporter);
    }
    if (Str_contains(block, "$SEQUENCIA_PUSH")) {
        return hdatGD_bdHDAT156(block, reporter);
    }
    if (Str_contains(block, "$DECKS_CPU")) {
        return hdatGD_bdHDAT157(block, reporter);
    }
    if (Str_contains(block, "$DEF_CHARS")) {
        return hdatGD_bdHDAT158(block, ysize, reporter);
    }
    if (Str_contains(block, "$CARTAS_INICIAIS")) {
        return hdatGD_bdHDAT160(block, reporter);
    }
    if (Str_contains(block, "$SOUND")) {
        return hdatGD_bdHDAT161(block, reporter);
    }
    if (Str_contains(block, "$TICKETS_INICIAIS")) {
        return hdatGD_bdHDAT162(block, reporter);
    }
    if (Str_contains(block, "$INIT_CHAR_VALUES")) {
        return hdatGD_bdHDAT163(block, reporter);
    }
    if (Str_contains(block, "$ESFERAS_INICIAIS")) {
        return hdatGD_bdHDAT164(block, reporter);
    }
    if (Str_contains(block, "$TICKETS_POR_PARTIDA")) {
        return hdatGD_bdHDAT165(block, reporter);
    }
    if (Str_contains(block, "$FLAGS_VIDA_ESPECIAL")) {
        return hdatGD_bdHDAT166(block, reporter);
    }
    if (Str_contains(block, "$MODO_DEBUG")) {
        return hdatGD_bdHDAT167(block, reporter);
    }
    if (Str_contains(block, "$REACAO_DANO_GD_")) {
        return hdatGD_bdHDATDanoGD(block, reporter);
    }
    if (Str_contains(block, "$EFEITO_FORMACAO_")) {
        return hdatGD_bdHDAT51_134(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$CARTA_")) {
        return hdatGD_bdHDATCartas(block, xsize, ysize, reporter);
    }
    return NULL;
}

/* completo: 0 TODO */
void hdatGD_exHDAT3(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $IA_COMPORTAMENTO:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        const char * nome = ((hdatGD_HDAT3_NOMES[linha] != NULL) ? hdatGD_HDAT3_NOMES[linha] : J2C_concat(J2C_concat("L", Str_format("%02d", (int64_t)(linha))), "_DESCONHECIDO"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", nome), ": ["));
        for (int32_t col = 0; (col < hdatGD_HDAT3_COLS); (col++)) {
            {
            int32_t idx = ((linha * hdatGD_HDAT3_COLS) + col);
            int32_t val = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
            BufferedWriter_write(w, J2C_concat(Str_valueOfI((int32_t)(val)), ((col < (hdatGD_HDAT3_COLS - 1)) ? ", " : "")));
            }
        }
        BufferedWriter_write(w, "], // por nível de CPU 0-7\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT3(const char * block, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (20 * hdatGD_HDAT3_COLS));
    for (int32_t linha = 0; (linha < 20); (linha++)) {
        {
        const char * nome = ((hdatGD_HDAT3_NOMES[linha] != NULL) ? hdatGD_HDAT3_NOMES[linha] : J2C_concat(J2C_concat("L", Str_format("%02d", (int64_t)(linha))), "_DESCONHECIDO"));
        hdatGD_fillByteRow(block, J2C_concat("$", nome), data, (linha * hdatGD_HDAT3_COLS), hdatGD_HDAT3_COLS, 3, reporter);
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT43(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $EXP_NEXT_LEVEL:{\n");
    for (int32_t i = 0; ((i < ysize) && (i < J2C_ALEN(data))); (i++)) {
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LVL_", Str_valueOfI((int32_t)((i * 5)))), ": "), Str_valueOfI((int32_t)((data[i] & 0xFF)))), ",\n"));
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT43(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Matcher * m = Pattern_matcher(Pattern_compile("\\$LVL_(\\d+):\\s*(-?[\\d.]+)"), block);
    while (Matcher_find(m)) {
        {
        void * v = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat("$LVL_", Matcher_group(m, 1)), 43, 0, 255, reporter, Matcher_group(m, NULL));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((v != NULL) ? v : 0)) & (intptr_t)(0xFF)));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatGD_exHDAT50(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $FORMACAO:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * hdatGD_HDAT50_COLS);
        if (((base + hdatGD_HDAT50_COLS) > J2C_ALEN(data))) {
            break;
        }
        int32_t cardId = (data[base] & 0xFF);
        int32_t tipoRequisito = (data[(base + 1)] & 0xFF);
        int32_t reqAfin0 = (data[(base + 2)] & 0xFF);
        int32_t reqAfin1 = (data[(base + 3)] & 0xFF);
        int32_t reqAfin2 = (data[(base + 4)] & 0xFF);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LINHA_", Str_valueOfI((int32_t)(linha))), ": {$TABELA_EFEITO: "), Str_valueOfI((int32_t)(cardId))), ", $TIPO_REQUISITO: "), Str_valueOfI((int32_t)(tipoRequisito))), ", $REQ_AFINIDADE: ["), Str_valueOfI((int32_t)(reqAfin0))), ", "), Str_valueOfI((int32_t)(reqAfin1))), ", "), Str_valueOfI((int32_t)(reqAfin2))), "]"), ", $CARTAS_EXIGIDAS: ["));
        for (int32_t i = 0; (i < 8); (i++)) {
            {
            BufferedWriter_write(w, Str_valueOfI((data[((base + 5) + i)] & 0xFF)));
            if ((i < 7)) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("], $DESCONHECIDO: [", Str_valueOfI((int32_t)((data[(base + 13)] & 0xFF)))), ", "), Str_valueOfI((int32_t)((data[(base + 14)] & 0xFF)))), "]},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT50(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compile(J2C_concat(J2C_concat(J2C_concat(J2C_concat("\\$LINHA_(\\d+):\\s*\\{\\$(?:TABELA_EFEITO|CARD_ID):\\s*(-?[\\d.]+)", ",\\s*\\$TIPO_REQUISITO:\\s*(-?[\\d.]+)"), ",\\s*\\$REQ_AFINIDADE:\\s*\\[(-?[\\d.]+),\\s*(-?[\\d.]+),\\s*(-?[\\d.]+)\\]"), ",\\s*\\$CARTAS_EXIGIDAS:\\s*\\[([^\\]]*)\\]"), ",\\s*\\$DESCONHECIDO:\\s*\\[(-?[\\d.]+),\\s*(-?[\\d.]+)\\]\\}"));
    int32_t maxLinha = (-1);
    Matcher * mCount = Pattern_matcher(pLinha, block);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LINHA_N"), 50), "$FORMACAO não contém nenhum $LINHA_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxLinha + 1) * hdatGD_HDAT50_COLS));
    Matcher * m = Pattern_matcher(pLinha, block);
    while (Matcher_find(m)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        int32_t base = (linha * hdatGD_HDAT50_COLS);
        const char * label = J2C_concat("$LINHA_", Str_valueOfI((int32_t)(linha)));
        (data[base] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$TABELA_EFEITO"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        (data[(base + 1)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$TIPO_REQUISITO"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        (data[(base + 2)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 4), J2C_concat(label, "/$REQ_AFINIDADE[0]"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        (data[(base + 3)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 5), J2C_concat(label, "/$REQ_AFINIDADE[1]"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        (data[(base + 4)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 6), J2C_concat(label, "/$REQ_AFINIDADE[2]"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        const char * * cartas = Str_split(Matcher_group(m, 7), ",");
        for (int32_t i = 0; (i < 8); (i++)) {
            {
            if ((i < J2C_ALEN(cartas))) {
                {
                void * v = hdatGD_checkedRawGroup(Str_trim(cartas[i]), J2C_concat(J2C_concat(J2C_concat(label, "/$CARTAS_EXIGIDAS["), Str_valueOfI((int32_t)(i))), "]"), 50, 0, 255, reporter, Matcher_group(m, NULL));
                (data[((base + 5) + i)] = hdatGD_byteOf(v));
                }
            }
            }
        }
        (data[(base + 13)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 8), J2C_concat(label, "/$DESCONHECIDO[0]"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        (data[(base + 14)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(m, 9), J2C_concat(label, "/$DESCONHECIDO[1]"), 50, 0, 255, reporter, Matcher_group(m, NULL))));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT136(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $LOJA_CARTAS:{\n");
    for (int32_t cardId = 0; (cardId < ysize); (cardId++)) {
        {
        int32_t base = (cardId * xsize);
        if (((base + 3) > J2C_ALEN(data))) {
            break;
        }
        bool visivelA = ((data[base] & 0xFF) != 0);
        bool visivelB = ((data[(base + 1)] & 0xFF) != 0);
        int32_t preco = (data[(base + 2)] & 0xFF);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $BUY_CARTA_", Str_valueOfI((int32_t)(cardId))), ": {$VISIVEL_MODO_A: "), (visivelA ? "YES" : "NO")), ", $VISIVEL_MODO_B: "), (visivelB ? "YES" : "NO")), ", $PRECO_TICKETS: "), Str_valueOfI((int32_t)(preco))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT136(const char * block, int32_t xsize, ErrorReporter * reporter) {
    Pattern * p = Pattern_compile("\\$BUY_CARTA_(\\d+):\\s*\\{\\$VISIVEL_MODO_A:\\s*(\\w+),\\s*\\$VISIVEL_MODO_B:\\s*(\\w+),\\s*\\$PRECO_TICKETS:\\s*(-?[\\d.]+)\\}");
    Matcher * mCount = Pattern_matcher(p, block);
    int32_t maxId = (-1);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxId)) {
            (maxId = idx);
        }
        }
    }
    if ((maxId < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$BUY_CARTA_N"), 136), "$LOJA_CARTAS não contém nenhum $BUY_CARTA_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxId + 1) * xsize));
    Matcher * m = Pattern_matcher(p, block);
    while (Matcher_find(m)) {
        {
        int32_t cardId = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        int32_t base = (cardId * xsize);
        if (((base + 3) > J2C_ALEN(data))) {
            continue;
        }
        const char * label = J2C_concat("$BUY_CARTA_", Str_valueOfI((int32_t)(cardId)));
        (data[base] = ((int8_t)((hdatGD_checkedYesNo(Matcher_group(m, 2), J2C_concat(label, "/$VISIVEL_MODO_A"), 136, reporter) ? 1 : 0))));
        (data[(base + 1)] = ((int8_t)((hdatGD_checkedYesNo(Matcher_group(m, 3), J2C_concat(label, "/$VISIVEL_MODO_B"), 136, reporter) ? 1 : 0))));
        void * preco = hdatGD_checkedRawGroup(Matcher_group(m, 4), J2C_concat(label, "/$PRECO_TICKETS"), 136, 0, 255, reporter, Matcher_group(m, NULL));
        (data[(base + 2)] = hdatGD_byteOf(preco));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT145(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t id1 = ((J2C_ALEN(data) > 0) ? (data[0] & 0xFF) : 0);
    int32_t id2 = ((J2C_ALEN(data) > 1) ? (data[1] & 0xFF) : 0);
    BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("      $PERSONAGENS_EXCLUIDOS_CPU: {$ID_1: ", Str_valueOfI((int32_t)(id1))), ", $ID_2: "), Str_valueOfI((int32_t)(id2))), "},\n"));
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT145(const char * block, ErrorReporter * reporter) {
    Matcher * m = Pattern_matcher(Pattern_compile("\\$PERSONAGENS_EXCLUIDOS_CPU:\\s*\\{\\$ID_1:\\s*(-?[\\d.]+),\\s*\\$ID_2:\\s*(-?[\\d.]+)\\}"), block);
    if (Matcher_find(m)) {
        {
        void * id1 = hdatGD_checkedRawGroup(Matcher_group(m, 1), "$ID_1", 145, 0, 255, reporter, Matcher_group(m, NULL));
        void * id2 = hdatGD_checkedRawGroup(Matcher_group(m, 2), "$ID_2", 145, 0, 255, reporter, Matcher_group(m, NULL));
        return J2C_ARRLIT(int8_t, 2, hdatGD_byteOf(id1), hdatGD_byteOf(id2));
        }
    }
    ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$PERSONAGENS_EXCLUIDOS_CPU"), 145), "$PERSONAGENS_EXCLUIDOS_CPU presente, mas não foi possível interpretar $ID_1/$ID_2"));
    return J2C_ARRLIT(int8_t, 2, 0, 0);
}

/* completo: 0 TODO */
void hdatGD_exHDAT146(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $RESULTADO_DISPUTA_KI:{\n");
    int32_t totalShorts = (J2C_ALEN(data) / 2);
    int32_t entradas = (totalShorts / hdatGD_HDAT146_SHORTS_POR_ENTRADA);
    for (int32_t entrada = 0; (entrada < entradas); (entrada++)) {
        {
        int32_t base = ((entrada * hdatGD_HDAT146_SHORTS_POR_ENTRADA) * 2);
        int32_t desconhecido = hdatGD_readShortAt(data, base, 0);
        int32_t numIcones = hdatGD_readShortAt(data, base, 1);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $ENTRADA_", Str_valueOfI((int32_t)(entrada))), ": {$DESCONHECIDO: "), Str_valueOfI((int32_t)(desconhecido))), ", $NUM_ICONES: "), Str_valueOfI((int32_t)(numIcones))), ", $POSICOES: ["));
        for (int32_t i = 0; (i < 4); (i++)) {
            {
            int32_t x = hdatGD_readShortAt(data, base, (2 + (i * 2)));
            int32_t y = hdatGD_readShortAt(data, base, (3 + (i * 2)));
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("{$X: ", Str_valueOfI((int32_t)(x))), ", $Y: "), Str_valueOfI((int32_t)(y))), "}"));
            if ((i < 3)) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "]},\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT146(const char * block, ErrorReporter * reporter) {
    Pattern * pEntrada = Pattern_compileFlags("\\$ENTRADA_(\\d+):\\s*\\{\\$DESCONHECIDO:\\s*(-?[\\d.]+),\\s*\\$NUM_ICONES:\\s*(-?[\\d.]+),\\s*\\$POSICOES:\\s*\\[(.*?)\\]\\}", Pattern_DOTALL);
    Pattern * pPos = Pattern_compile("\\{\\$X:\\s*(-?[\\d.]+),\\s*\\$Y:\\s*(-?[\\d.]+)\\}");
    int32_t maxEntrada = (-1);
    Matcher * mCount = Pattern_matcher(pEntrada, block);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxEntrada)) {
            (maxEntrada = idx);
        }
        }
    }
    if ((maxEntrada < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$ENTRADA_N"), 146), "$RESULTADO_DISPUTA_KI não contém nenhum $ENTRADA_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, (((maxEntrada + 1) * hdatGD_HDAT146_SHORTS_POR_ENTRADA) * 2));
    Matcher * m = Pattern_matcher(pEntrada, block);
    while (Matcher_find(m)) {
        {
        int32_t entrada = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        const char * label = J2C_concat("$ENTRADA_", Str_valueOfI((int32_t)(entrada)));
        void * desconhecido = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$DESCONHECIDO"), 146, 0, 65535, reporter, Matcher_group(m, NULL));
        void * numIcones = hdatGD_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$NUM_ICONES"), 146, 0, 65535, reporter, Matcher_group(m, NULL));
        const char * posBlock = Matcher_group(m, 4);
        int32_t base = ((entrada * hdatGD_HDAT146_SHORTS_POR_ENTRADA) * 2);
        hdatGD_writeShortAtIdx(data, base, 0, desconhecido);
        hdatGD_writeShortAtIdx(data, base, 1, numIcones);
        Matcher * mP = Pattern_matcher(pPos, posBlock);
        int32_t i = 0;
        while ((Matcher_find(mP) && (i < 4))) {
            {
            void * x = hdatGD_checkedRawGroup(Matcher_group(mP, 1), J2C_concat(J2C_concat(J2C_concat(label, "/$POSICOES["), Str_valueOfI((int32_t)(i))), "]/$X"), 146, 0, 65535, reporter, Matcher_group(mP, NULL));
            void * y = hdatGD_checkedRawGroup(Matcher_group(mP, 2), J2C_concat(J2C_concat(J2C_concat(label, "/$POSICOES["), Str_valueOfI((int32_t)(i))), "]/$Y"), 146, 0, 65535, reporter, Matcher_group(mP, NULL));
            hdatGD_writeShortAtIdx(data, base, (2 + (i * 2)), x);
            hdatGD_writeShortAtIdx(data, base, (3 + (i * 2)), y);
            (i++);
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT147(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $DIFICULDADE_DISPUTA:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        const char * nome = ((hdatGD_HDAT147_NOMES[linha] != NULL) ? hdatGD_HDAT147_NOMES[linha] : J2C_concat(J2C_concat("L", Str_valueOfI((int32_t)(linha))), "_DESCONHECIDO"));
        int32_t base = (linha * hdatGD_HDAT147_COLS);
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", nome), ": ["));
        for (int32_t col = 0; (col < hdatGD_HDAT147_COLS); (col++)) {
            {
            int32_t val = (((base + col) < J2C_ALEN(data)) ? (data[(base + col)] & 0xFF) : 0);
            BufferedWriter_write(w, Str_valueOfI(val));
            if ((col < (hdatGD_HDAT147_COLS - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "], // por nível de CPU 0-9\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT147(const char * block, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (hdatGD_HDAT147_ROWS * hdatGD_HDAT147_COLS));
    for (int32_t linha = 0; (linha < hdatGD_HDAT147_ROWS); (linha++)) {
        {
        const char * nome = ((hdatGD_HDAT147_NOMES[linha] != NULL) ? hdatGD_HDAT147_NOMES[linha] : J2C_concat(J2C_concat("L", Str_valueOfI((int32_t)(linha))), "_DESCONHECIDO"));
        hdatGD_fillByteRow(block, J2C_concat("$", nome), data, (linha * hdatGD_HDAT147_COLS), hdatGD_HDAT147_COLS, 147, reporter);
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT148(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $PADROES_BONUS_PUSH:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * hdatGD_HDAT148_COLS);
        if (((base + hdatGD_HDAT148_COLS) > J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $PADRAO_", Str_valueOfI((int32_t)(linha))), ": ["));
        for (int32_t col = 0; (col < hdatGD_HDAT148_COLS); (col++)) {
            {
            BufferedWriter_write(w, Str_valueOfI((data[(base + col)] & 0xFF)));
            if ((col < (hdatGD_HDAT148_COLS - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "], // bônus por nível de CPU 0-7\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT148(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compile("\\$PADRAO_(\\d+):\\s*\\[([^\\]]*)\\]");
    Matcher * mCount = Pattern_matcher(pLinha, block);
    int32_t maxLinha = (-1);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$PADRAO_N"), 148), "$PADROES_BONUS_PUSH não contém nenhum $PADRAO_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxLinha + 1) * hdatGD_HDAT148_COLS));
    Matcher * m = Pattern_matcher(pLinha, block);
    while (Matcher_find(m)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        hdatGD_fillByteRowFromCsv(Matcher_group(m, 2), J2C_concat("$PADRAO_", Str_valueOfI((int32_t)(linha))), data, (linha * hdatGD_HDAT148_COLS), hdatGD_HDAT148_COLS, 148, reporter);
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT149(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $TIERS_PODER_DECK:{\n");
    for (int32_t tier = 0; ((tier < ysize) && (tier < J2C_ALEN(data))); (tier++)) {
        {
        int32_t limiarBruto = (data[tier] & 0xFF);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $TIER_", Str_valueOfI((int32_t)(tier))), ": "), Str_valueOfI((int32_t)(limiarBruto))), ", // limiar real de poder de ataque: "), Str_valueOfI((int32_t)((limiarBruto * 1000)))), "\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT149(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Matcher * m = Pattern_matcher(Pattern_compile("\\$TIER_(\\d+):\\s*(-?[\\d.]+)"), block);
    while (Matcher_find(m)) {
        {
        void * v = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat("$TIER_", Matcher_group(m, 1)), 149, 0, 255, reporter, Matcher_group(m, NULL));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((v != NULL) ? v : 0)) & (intptr_t)(0xFF)));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatGD_exHDAT150(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SCORE_EVENTOS_CUTSCENE:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * 2);
        int32_t val = (((base + 1) < J2C_ALEN(data)) ? hdatGD_readShortAt(data, base, 0) : 0);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LINHA_", Str_valueOfI((int32_t)(linha))), ": "), Str_valueOfI((int32_t)(val))), ",\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT150(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compile("\\$LINHA_(\\d+):\\s*(-?[\\d.]+)");
    Matcher * mCount = Pattern_matcher(pLinha, block);
    int32_t maxLinha = (-1);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LINHA_N"), 150), "$SCORE_EVENTOS_CUTSCENE não contém nenhum $LINHA_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxLinha + 1) * 2));
    Matcher * m = Pattern_matcher(pLinha, block);
    while (Matcher_find(m)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        void * val = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat("$LINHA_", Str_valueOfI((int32_t)(linha))), 150, 0, 65535, reporter, Matcher_group(m, NULL));
        hdatGD_writeShortAtIdx(data, (linha * 2), 0, val);
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT153(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $ESFERAS_DRAGAO:{\n");
    int32_t rounds = (ysize / hdatGD_HDAT153_ESFERAS_POR_ROUND);
    for (int32_t round = 0; (round < rounds); (round++)) {
        {
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $ROUND_", Str_valueOfI((int32_t)(round))), ":{\n"));
        for (int32_t esfera = 0; (esfera < hdatGD_HDAT153_ESFERAS_POR_ROUND); (esfera++)) {
            {
            int32_t linha = ((round * hdatGD_HDAT153_ESFERAS_POR_ROUND) + esfera);
            int32_t base = ((linha * hdatGD_HDAT153_COLS) * 2);
            if (((base + (hdatGD_HDAT153_COLS * 2)) > J2C_ALEN(data))) {
                break;
            }
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("            $ESFERA_", Str_valueOfI((int32_t)(esfera))), ": {"), "$PLAYER_TYPE: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 0)))), ", $DIFICULDADE: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 1)))), ", $SCORE_MIN: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 2)))), ", $COMBO_MIN: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 3)))), ", $SEM_DERROTA: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 4)))), ", $TEMPO_LIMITE: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 5)))), ", $DESCONHECIDO_6: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 6)))), ", $DESCONHECIDO_7: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 7)))), ", $MODO_FLAG: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 8)))), ", $DESCONHECIDO_9: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 9)))), ", $NUM_ESFERA: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, 10)))), "},\n"));
            }
        }
        BufferedWriter_write(w, "         },\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT153(const char * block, ErrorReporter * reporter) {
    Pattern * pRound = Pattern_compileFlags("\\$ROUND_(\\d+):\\{(.*?)\\n\\s*\\},", Pattern_DOTALL);
    Pattern * pEsfera = Pattern_compile(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("\\$ESFERA_(\\d+):\\s*\\{", "\\$PLAYER_TYPE:\\s*(-?[\\d.]+)"), ",\\s*\\$DIFICULDADE:\\s*(-?[\\d.]+)"), ",\\s*\\$SCORE_MIN:\\s*(-?[\\d.]+)"), ",\\s*\\$COMBO_MIN:\\s*(-?[\\d.]+)"), ",\\s*\\$SEM_DERROTA:\\s*(-?[\\d.]+)"), ",\\s*\\$TEMPO_LIMITE:\\s*(-?[\\d.]+)"), ",\\s*\\$DESCONHECIDO_6:\\s*(-?[\\d.]+)"), ",\\s*\\$DESCONHECIDO_7:\\s*(-?[\\d.]+)"), ",\\s*\\$MODO_FLAG:\\s*(-?[\\d.]+)"), ",\\s*\\$DESCONHECIDO_9:\\s*(-?[\\d.]+)"), ",\\s*\\$NUM_ESFERA:\\s*(-?[\\d.]+)\\}"));
    int32_t maxRound = (-1);
    Matcher * mR = Pattern_matcher(pRound, block);
    while (Matcher_find(mR)) {
        {
        int32_t r = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mR, 1)), (int32_t)(10))));
        if ((r > maxRound)) {
            (maxRound = r);
        }
        }
    }
    if ((maxRound < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$ROUND_N"), 153), "$ESFERAS_DRAGAO não contém nenhum $ROUND_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int32_t totalLinhas = ((maxRound + 1) * hdatGD_HDAT153_ESFERAS_POR_ROUND);
    int8_t * data = J2C_NEWARR(int8_t, ((totalLinhas * hdatGD_HDAT153_COLS) * 2));
    (mR = Pattern_matcher(pRound, block));
    while (Matcher_find(mR)) {
        {
        int32_t round = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mR, 1)), (int32_t)(10))));
        const char * roundBlock = Matcher_group(mR, 2);
        Matcher * mE = Pattern_matcher(pEsfera, roundBlock);
        while (Matcher_find(mE)) {
            {
            int32_t esfera = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mE, 1)), (int32_t)(10))));
            int32_t linha = ((round * hdatGD_HDAT153_ESFERAS_POR_ROUND) + esfera);
            int32_t base = ((linha * hdatGD_HDAT153_COLS) * 2);
            const char * label = J2C_concat(J2C_concat(J2C_concat("$ROUND_", Str_valueOfI((int32_t)(round))), "/$ESFERA_"), Str_valueOfI((int32_t)(esfera)));
            const char * * names = J2C_ARRLIT(const char *, 11, "$PLAYER_TYPE", "$DIFICULDADE", "$SCORE_MIN", "$COMBO_MIN", "$SEM_DERROTA", "$TEMPO_LIMITE", "$DESCONHECIDO_6", "$DESCONHECIDO_7", "$MODO_FLAG", "$DESCONHECIDO_9", "$NUM_ESFERA");
            for (int32_t i = 0; (i < 11); (i++)) {
                {
                void * v = hdatGD_checkedRawGroup(Matcher_group(mE, (i + 2)), J2C_concat(J2C_concat(label, "/"), names[i]), 153, 0, 65535, reporter, Matcher_group(mE, NULL));
                hdatGD_writeShortAtIdx(data, base, i, v);
                }
            }
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT155(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t valor = hdatGD_readShortLoose(data);
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $BONUS_AFINIDADE: ", Str_valueOfI((int32_t)(valor))), ",\n"));
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT155(const char * block, ErrorReporter * reporter) {
    void * valor = hdatGD_extractOptionalChecked(block, "\\$BONUS_AFINIDADE:\\s*(-?[\\d.]+)", "$BONUS_AFINIDADE", 155, (-32768), 65535, reporter);
    int32_t v = ((valor != NULL) ? valor : 0);
    return J2C_ARRLIT(int8_t, 2, ((int8_t)((v & 0xFF))), ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
void hdatGD_exHDAT156(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SEQUENCIA_PUSH:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = ((linha * hdatGD_HDAT156_COLS) * 2);
        if (((base + (hdatGD_HDAT156_COLS * 2)) > J2C_ALEN(data))) {
            break;
        }
        int32_t numBotoes = hdatGD_readShortAt(data, base, 0);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LINHA_", Str_valueOfI((int32_t)(linha))), ": {$NUM_BOTOES: "), Str_valueOfI((int32_t)(numBotoes))), ", $BOTOES: [\n"));
        for (int32_t i = 0; (i < hdatGD_HDAT156_BOTOES); (i++)) {
            {
            int32_t idx = (1 + (i * 4));
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("            {$POS_X: ", Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, idx)))), ", $POS_Y: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, (idx + 1))))), ", $DELAY: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, (idx + 2))))), ", $JANELA: "), Str_valueOfI((int32_t)(hdatGD_readShortAt(data, base, (idx + 3))))), "},\n"));
            }
        }
        BufferedWriter_write(w, "         ]},\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT156(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compileFlags("\\$LINHA_(\\d+):\\s*\\{\\$NUM_BOTOES:\\s*(-?[\\d.]+),\\s*\\$BOTOES:\\s*\\[(.*?)\\]\\}", Pattern_DOTALL);
    Pattern * pBotao = Pattern_compile("\\{\\$POS_X:\\s*(-?[\\d.]+),\\s*\\$POS_Y:\\s*(-?[\\d.]+),\\s*\\$DELAY:\\s*(-?[\\d.]+),\\s*\\$JANELA:\\s*(-?[\\d.]+)\\}");
    int32_t maxLinha = (-1);
    Matcher * mCount = Pattern_matcher(pLinha, block);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LINHA_N"), 156), "$SEQUENCIA_PUSH não contém nenhum $LINHA_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, (((maxLinha + 1) * hdatGD_HDAT156_COLS) * 2));
    Matcher * mL = Pattern_matcher(pLinha, block);
    while (Matcher_find(mL)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mL, 1)), (int32_t)(10))));
        const char * label = J2C_concat("$LINHA_", Str_valueOfI((int32_t)(linha)));
        void * numBotoes = hdatGD_checkedRawGroup(Matcher_group(mL, 2), J2C_concat(label, "/$NUM_BOTOES"), 156, 0, 65535, reporter, Matcher_group(mL, NULL));
        const char * botoesBlock = Matcher_group(mL, 3);
        int32_t base = ((linha * hdatGD_HDAT156_COLS) * 2);
        hdatGD_writeShortAtIdx(data, base, 0, numBotoes);
        Matcher * mB = Pattern_matcher(pBotao, botoesBlock);
        int32_t i = 0;
        while ((Matcher_find(mB) && (i < hdatGD_HDAT156_BOTOES))) {
            {
            int32_t idx = (1 + (i * 4));
            const char * botaoLabel = J2C_concat(J2C_concat(J2C_concat(label, "/$BOTOES["), Str_valueOfI((int32_t)(i))), "]");
            hdatGD_writeShortAtIdx(data, base, idx, hdatGD_checkedRawGroup(Matcher_group(mB, 1), J2C_concat(botaoLabel, "/$POS_X"), 156, 0, 65535, reporter, Matcher_group(mB, NULL)));
            hdatGD_writeShortAtIdx(data, base, (idx + 1), hdatGD_checkedRawGroup(Matcher_group(mB, 2), J2C_concat(botaoLabel, "/$POS_Y"), 156, 0, 65535, reporter, Matcher_group(mB, NULL)));
            hdatGD_writeShortAtIdx(data, base, (idx + 2), hdatGD_checkedRawGroup(Matcher_group(mB, 3), J2C_concat(botaoLabel, "/$DELAY"), 156, 0, 65535, reporter, Matcher_group(mB, NULL)));
            hdatGD_writeShortAtIdx(data, base, (idx + 3), hdatGD_checkedRawGroup(Matcher_group(mB, 4), J2C_concat(botaoLabel, "/$JANELA"), 156, 0, 65535, reporter, Matcher_group(mB, NULL)));
            (i++);
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT157(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $DECKS_CPU:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = ((linha * (hdatGD_HDAT157_CARTAS_POR_DECK * 2)) * 2);
        if (((base + (hdatGD_HDAT157_CARTAS_POR_DECK * 4)) > J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $DECK_", Str_valueOfI((int32_t)(linha))), ": {$CARTAS: ["));
        for (int32_t i = 0; (i < hdatGD_HDAT157_CARTAS_POR_DECK); (i++)) {
            {
            BufferedWriter_write(w, Str_valueOfI(hdatGD_readShortAt(data, base, i)));
            if ((i < (hdatGD_HDAT157_CARTAS_POR_DECK - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "], $NIVEIS: [");
        for (int32_t i = 0; (i < hdatGD_HDAT157_CARTAS_POR_DECK); (i++)) {
            {
            BufferedWriter_write(w, Str_valueOfI(hdatGD_readShortAt(data, base, (hdatGD_HDAT157_CARTAS_POR_DECK + i))));
            if ((i < (hdatGD_HDAT157_CARTAS_POR_DECK - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "]},\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT157(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compile("\\$DECK_(\\d+):\\s*\\{\\$CARTAS:\\s*\\[([^\\]]*)\\],\\s*\\$NIVEIS:\\s*\\[([^\\]]*)\\]\\}");
    Matcher * mCount = Pattern_matcher(pLinha, block);
    int32_t maxLinha = (-1);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$DECK_N"), 157), "$DECKS_CPU não contém nenhum $DECK_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((((maxLinha + 1) * hdatGD_HDAT157_CARTAS_POR_DECK) * 2) * 2));
    Matcher * m = Pattern_matcher(pLinha, block);
    while (Matcher_find(m)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        const char * label = J2C_concat("$DECK_", Str_valueOfI((int32_t)(linha)));
        const char * * cartas = Str_split(Matcher_group(m, 2), ",");
        const char * * niveis = Str_split(Matcher_group(m, 3), ",");
        int32_t base = (((linha * hdatGD_HDAT157_CARTAS_POR_DECK) * 2) * 2);
        for (int32_t i = 0; ((i < hdatGD_HDAT157_CARTAS_POR_DECK) && (i < J2C_ALEN(cartas))); (i++)) {
            {
            void * v = hdatGD_checkedRawGroup(Str_trim(cartas[i]), J2C_concat(J2C_concat(J2C_concat(label, "/$CARTAS["), Str_valueOfI((int32_t)(i))), "]"), 157, 0, 65535, reporter, Matcher_group(m, NULL));
            hdatGD_writeShortAtIdx(data, base, i, v);
            }
        }
        for (int32_t i = 0; ((i < hdatGD_HDAT157_CARTAS_POR_DECK) && (i < J2C_ALEN(niveis))); (i++)) {
            {
            void * v = hdatGD_checkedRawGroup(Str_trim(niveis[i]), J2C_concat(J2C_concat(J2C_concat(label, "/$NIVEIS["), Str_valueOfI((int32_t)(i))), "]"), 157, 0, 65535, reporter, Matcher_group(m, NULL));
            hdatGD_writeShortAtIdx(data, base, (hdatGD_HDAT157_CARTAS_POR_DECK + i), v);
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT158(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $DEF_CHARS:{\n");
    int32_t count = (ysize - 1);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t base = (i * 2);
        if (((base + 1) >= J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $CHAR:{$index: ", Str_valueOfI((int32_t)((data[base] & 0xFF)))), ", $isDef: "), Str_valueOfI((int32_t)((data[(base + 1)] & 0xFF)))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatGD_bdHDAT158(const char * block, int32_t ysize, ErrorReporter * reporter) {
    Pattern * p = Pattern_compile("\\$CHAR:\\{\\$index:\\s*(-?[\\d.]+),\\s*\\$isDef:\\s*(-?[\\d.]+)\\}");
    Matcher * m = Pattern_matcher(p, block);
    int32_t count = 0;
    Matcher * mCount = Pattern_matcher(p, block);
    while (Matcher_find(mCount)) {
        (count++);
    }
    int8_t * data = J2C_NEWARR(int8_t, (count * 2));
    int32_t i = 0;
    while (Matcher_find(m)) {
        {
        void * idx = hdatGD_checkedRawGroup(Matcher_group(m, 1), "$CHAR/$index", 158, 0, 255, reporter, Matcher_group(m, NULL));
        void * isDef = hdatGD_checkedRawGroup(Matcher_group(m, 2), "$CHAR/$isDef", 158, 0, 255, reporter, Matcher_group(m, NULL));
        int32_t base = (i * 2);
        (data[base] = hdatGD_byteOf(idx));
        (data[(base + 1)] = hdatGD_byteOf(isDef));
        (i++);
        }
    }
    if (((ysize > 0) && (count != (ysize - 1)))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), "$CHAR"), 158), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$DEF_CHARS tem ", Str_valueOfI((int32_t)(count))), " entrada(s) $CHAR, mas $ROW do cabeçalho ("), Str_valueOfI((int32_t)(ysize))), ") sugere "), Str_valueOfI((int32_t)((ysize - 1)))), " — confira se o número de linhas está correto")));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT160(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $CARTAS_INICIAIS:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * 2);
        if (((base + 2) > J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $CARTA_", Str_valueOfI((int32_t)(linha))), ": {$ID: "), Str_valueOfI((int32_t)((data[base] & 0xFF)))), ", $NIVEL: "), Str_valueOfI((int32_t)((data[(base + 1)] & 0xFF)))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT160(const char * block, ErrorReporter * reporter) {
    Pattern * p = Pattern_compile("\\$CARTA_(\\d+):\\s*\\{\\$ID:\\s*(-?[\\d.]+),\\s*\\$NIVEL:\\s*(-?[\\d.]+)\\}");
    Matcher * m = Pattern_matcher(p, block);
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    while (Matcher_find(m)) {
        {
        const char * label = J2C_concat("$CARTA_", Matcher_group(m, 1));
        void * id = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$ID"), 160, 0, 255, reporter, Matcher_group(m, NULL));
        void * nivel = hdatGD_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$NIVEL"), 160, 0, 255, reporter, Matcher_group(m, NULL));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((id != NULL) ? id : 0)) & (intptr_t)(0xFF)));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((nivel != NULL) ? nivel : 0)) & (intptr_t)(0xFF)));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatGD_exHDAT161(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SOUND:{\n");
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int32_t base = (i * 2);
        if (((base + 1) >= J2C_ALEN(data))) {
            break;
        }
        int32_t id = ((data[base] & 0xFF) - 1);
        int32_t loop = ((data[(base + 1)] != 0) ? 1 : 0);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $SND_", Str_valueOfI((int32_t)(i))), ": {$id: "), Str_valueOfI((int32_t)(id))), ", $loop: "), Str_valueOfI((int32_t)(loop))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT161(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Pattern * p = Pattern_compile("\\$SND_(\\d+):\\s*\\{\\$id:\\s*(-?[\\d.]+),\\s*\\$loop:\\s*(-?[\\d.]+)\\}");
    Matcher * m = Pattern_matcher(p, block);
    while (Matcher_find(m)) {
        {
        const char * label = J2C_concat("$SND_", Matcher_group(m, 1));
        void * id = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$id"), 161, (-1), 254, reporter, Matcher_group(m, NULL));
        void * loop = hdatGD_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$loop"), 161, 0, 1, reporter, Matcher_group(m, NULL));
        /* Integer cru: 0 e NULL sao o mesmo ponteiro; "$id: 0" (valido) nao pode virar "ausente" (-1). Ausente de verdade = texto nao numerico (ja reportado). */
        const char * idTxt = Str_trim(Matcher_group(m, 2));
        int32_t idVal = ((id != NULL) ? (J2C_unboxi(id) + 1) : ((Str_eq(idTxt, "0") || Str_eq(idTxt, "-0")) ? 1 : 0));
        ByteArrayOutputStream_writeArray(baos, (idVal & 0xFF));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((loop != NULL) ? loop : 0)) & (intptr_t)(0xFF)));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatGD_exHDAT162(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $TICKETS_INICIAIS: ", Str_valueOfI((int32_t)(hdatGD_readShortLoose(data)))), ",\n"));
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT162(const char * block, ErrorReporter * reporter) {
    void * v = hdatGD_extractOptionalChecked(block, "\\$TICKETS_INICIAIS:\\s*(-?[\\d.]+)", "$TICKETS_INICIAIS", 162, (-32768), 65535, reporter);
    int32_t valor = ((v != NULL) ? v : 0);
    return J2C_ARRLIT(int8_t, 2, ((int8_t)((valor & 0xFF))), ((int8_t)(((valor >> 8) & 0xFF))));
}

/* completo: 0 TODO */
void hdatGD_exHDAT163(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $INIT_CHAR_VALUES:{\n");
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int32_t base = (i * hdatGD_HDAT163_STRIDE);
        if (((base + hdatGD_HDAT163_STRIDE) > J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $CHAR:{", "$level: "), Str_valueOfI((int32_t)((data[(base + 0)] & 0xFF)))), ", $exp: "), Str_valueOfI((int32_t)((data[(base + 1)] & 0xFF)))), ", $card1: "), Str_valueOfI((int32_t)((data[(base + 2)] & 0xFF)))), ", $card2: "), Str_valueOfI((int32_t)((data[(base + 3)] & 0xFF)))), ", $card3: "), Str_valueOfI((int32_t)((data[(base + 4)] & 0xFF)))), ", $card4: "), Str_valueOfI((int32_t)((data[(base + 5)] & 0xFF)))), ", $card5: "), Str_valueOfI((int32_t)((data[(base + 6)] & 0xFF)))), ", $card6: "), Str_valueOfI((int32_t)((data[(base + 7)] & 0xFF)))), ", $card7: "), Str_valueOfI((int32_t)((data[(base + 8)] & 0xFF)))), ", $card8: "), Str_valueOfI((int32_t)((data[(base + 9)] & 0xFF)))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT163(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Pattern * p = Pattern_compile(J2C_concat(J2C_concat(J2C_concat(J2C_concat("\\$CHAR:\\{\\$level:\\s*(-?[\\d.]+),\\s*\\$exp:\\s*(-?[\\d.]+)", ",\\s*\\$card1:\\s*(-?[\\d.]+),\\s*\\$card2:\\s*(-?[\\d.]+)"), ",\\s*\\$card3:\\s*(-?[\\d.]+),\\s*\\$card4:\\s*(-?[\\d.]+)"), ",\\s*\\$card5:\\s*(-?[\\d.]+),\\s*\\$card6:\\s*(-?[\\d.]+)"), ",\\s*\\$card7:\\s*(-?[\\d.]+),\\s*\\$card8:\\s*(-?[\\d.]+)"));
    Matcher * m = Pattern_matcher(p, block);
    const char * * names = J2C_ARRLIT(const char *, 10, "$level", "$exp", "$card1", "$card2", "$card3", "$card4", "$card5", "$card6", "$card7", "$card8");
    while (Matcher_find(m)) {
        {
        for (int32_t g = 1; (g <= 10); (g++)) {
            {
            void * v = hdatGD_checkedRawGroup(Matcher_group(m, g), J2C_concat("$CHAR/", names[(g - 1)]), 163, 0, 255, reporter, Matcher_group(m, NULL));
            ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((v != NULL) ? v : 0)) & (intptr_t)(0xFF)));
            }
        }
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatGD_exHDAT164(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $ESFERAS_INICIAIS:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * hdatGD_HDAT164_COLS);
        if (((base + hdatGD_HDAT164_COLS) > J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $ROUND_", Str_valueOfI((int32_t)(linha))), ": ["));
        for (int32_t col = 0; (col < hdatGD_HDAT164_COLS); (col++)) {
            {
            BufferedWriter_write(w, Str_valueOfI((data[(base + col)] & 0xFF)));
            if ((col < (hdatGD_HDAT164_COLS - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "], // esferas 0-6 concedidas de fábrica neste round\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT164(const char * block, ErrorReporter * reporter) {
    Pattern * pLinha = Pattern_compile("\\$ROUND_(\\d+):\\s*\\[([^\\]]*)\\]");
    Matcher * mCount = Pattern_matcher(pLinha, block);
    int32_t maxLinha = (-1);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxLinha)) {
            (maxLinha = idx);
        }
        }
    }
    if ((maxLinha < 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$ROUND_N"), 164), "$ESFERAS_INICIAIS não contém nenhum $ROUND_N reconhecível"));
        return J2C_NEWARR(int8_t, 0);
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxLinha + 1) * hdatGD_HDAT164_COLS));
    Matcher * m = Pattern_matcher(pLinha, block);
    while (Matcher_find(m)) {
        {
        int32_t linha = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        hdatGD_fillByteRowFromCsv(Matcher_group(m, 2), J2C_concat("$ROUND_", Str_valueOfI((int32_t)(linha))), data, (linha * hdatGD_HDAT164_COLS), hdatGD_HDAT164_COLS, 164, reporter);
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT165(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $TICKETS_POR_PARTIDA:{\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t base = (linha * 2);
        if (((base + 2) > J2C_ALEN(data))) {
            break;
        }
        int32_t derrota = (data[base] & 0xFF);
        int32_t vitoria = (data[(base + 1)] & 0xFF);
        const char * nome = ((linha == 0) ? "LIVRE" : J2C_concat("MISSAO_", Str_valueOfI((int32_t)((linha - 1)))));
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $", nome), ": {$DERROTA: "), Str_valueOfI((int32_t)(derrota))), ", $VITORIA: "), Str_valueOfI((int32_t)(vitoria))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatGD_bdHDAT165(const char * block, ErrorReporter * reporter) {
    Pattern * pLivre = Pattern_compile("\\$LIVRE:\\s*\\{\\$DERROTA:\\s*(-?[\\d.]+),\\s*\\$VITORIA:\\s*(-?[\\d.]+)\\}");
    Pattern * pMissao = Pattern_compile("\\$MISSAO_(\\d+):\\s*\\{\\$DERROTA:\\s*(-?[\\d.]+),\\s*\\$VITORIA:\\s*(-?[\\d.]+)\\}");
    int32_t maxMissao = (-1);
    Matcher * mCount = Pattern_matcher(pMissao, block);
    while (Matcher_find(mCount)) {
        {
        int32_t idx = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
        if ((idx > maxMissao)) {
            (maxMissao = idx);
        }
        }
    }
    int8_t * data = J2C_NEWARR(int8_t, ((maxMissao + 2) * 2));
    Matcher * mL = Pattern_matcher(pLivre, block);
    if (Matcher_find(mL)) {
        {
        void * derrota = hdatGD_checkedRawGroup(Matcher_group(mL, 1), "$LIVRE/$DERROTA", 165, 0, 255, reporter, Matcher_group(mL, NULL));
        void * vitoria = hdatGD_checkedRawGroup(Matcher_group(mL, 2), "$LIVRE/$VITORIA", 165, 0, 255, reporter, Matcher_group(mL, NULL));
        (data[0] = hdatGD_byteOf(derrota));
        (data[1] = hdatGD_byteOf(vitoria));
        }
    } else {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), "$LIVRE"), 165), "$TICKETS_POR_PARTIDA está sem o bloco $LIVRE — linha 0 ficará zerada"));
        }
    }
    Matcher * mM = Pattern_matcher(pMissao, block);
    while (Matcher_find(mM)) {
        {
        int32_t missao = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mM, 1)), (int32_t)(10))));
        int32_t base = ((missao + 1) * 2);
        const char * label = J2C_concat("$MISSAO_", Str_valueOfI((int32_t)(missao)));
        (data[base] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(mM, 2), J2C_concat(label, "/$DERROTA"), 165, 0, 255, reporter, Matcher_group(mM, NULL))));
        (data[(base + 1)] = hdatGD_byteOf(hdatGD_checkedRawGroup(Matcher_group(mM, 3), J2C_concat(label, "/$VITORIA"), 165, 0, 255, reporter, Matcher_group(mM, NULL))));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatGD_exHDAT166(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t imunidadeJogador = ((J2C_ALEN(data) > 0) ? (data[0] & 0xFF) : 0);
    int32_t oponente1HP = ((J2C_ALEN(data) > 1) ? (data[1] & 0xFF) : 0);
    BufferedWriter_write(w, "      $FLAGS_VIDA_ESPECIAL:{\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $IMUNIDADE_JOGADOR: ", Str_valueOfI((int32_t)(imunidadeJogador))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $OPONENTE_1HP: ", Str_valueOfI((int32_t)(oponente1HP))), ",\n"));
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT166(const char * block, ErrorReporter * reporter) {
    void * imunidade = hdatGD_extractOptionalChecked(block, "\\$IMUNIDADE_JOGADOR:\\s*(-?[\\d.]+)", "$IMUNIDADE_JOGADOR", 166, 0, 255, reporter);
    void * oponente1hp = hdatGD_extractOptionalChecked(block, "\\$OPONENTE_1HP:\\s*(-?[\\d.]+)", "$OPONENTE_1HP", 166, 0, 255, reporter);
    return J2C_ARRLIT(int8_t, 2, hdatGD_byteOf(imunidade), hdatGD_byteOf(oponente1hp));
}

/* completo: 0 TODO */
void hdatGD_exHDAT167(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t valor = ((J2C_ALEN(data) > 0) ? (data[0] & 0xFF) : 0);
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $MODO_DEBUG: ", Str_valueOfI((int32_t)(valor))), ",\n"));
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT167(const char * block, ErrorReporter * reporter) {
    void * valor = hdatGD_extractOptionalChecked(block, "\\$MODO_DEBUG:\\s*(-?[\\d.]+)", "$MODO_DEBUG", 167, 0, 255, reporter);
    return J2C_ARRLIT(int8_t, 1, hdatGD_byteOf(valor));
}

/* completo: 0 TODO */
void hdatGD_exHDATDanoGD(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize, int32_t damageType) {
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $REACAO_DANO_GD_", Str_valueOfI((int32_t)(damageType))), ":{\n"));
    if ((damageType == 0)) {
        {
        BufferedWriter_write(w, "      // $FR_N passo | $DUR_C/$DUR_A duração chão/ar | $ANO animação\n");
        BufferedWriter_write(w, "      // $XSPEED/$YSPEED/$XACCEL/$YACCEL física no chão\n");
        BufferedWriter_write(w, "      // $XSPEED_A/$YSPEED_A/$XACCEL_A/$YACCEL_A física no ar (ou posição relativa em agarre)\n");
        BufferedWriter_write(w, "      // $COMP próxima reação ao tocar chão/parede (modo 876) | $WALL borda | $VOZ som\n\n");
        }
    }
    int32_t count = ((ysize > 0) ? ysize : (J2C_ALEN(data) / hdatGD_DANO_STRIDE));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t b = (i * hdatGD_DANO_STRIDE);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $FR_", Str_valueOfI((int32_t)(i))), ": {"), "$DUR_C: "), Str_valueOfI((int32_t)(hdatGD_readUByte(data, (b + 0))))), ", $DUR_A: "), Str_valueOfI((int32_t)(hdatGD_readUByte(data, (b + 1))))), ", $ANO: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 2))))), ", $XSPEED: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 3))))), ", $YSPEED: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 4))))), ", $XACCEL: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 5))))), ", $YACCEL: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 6))))), ", $XSPEED_A: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 7))))), ", $YSPEED_A: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 8))))), ", $XACCEL_A: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 9))))), ", $YACCEL_A: "), Str_valueOfI((int32_t)(hdatGD_readSByte(data, (b + 10))))), ", $COMP: "), Str_valueOfI((int32_t)(hdatGD_readUByte(data, (b + 11))))), ", $WALL: "), Str_valueOfI((int32_t)(hdatGD_readUByte(data, (b + 12))))), ", $VOZ: "), Str_valueOfI((int32_t)(hdatGD_readUByte(data, (b + 13))))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDATDanoGD(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Pattern * pFr = Pattern_compile("\\$FR_(\\d+):\\s*\\{([^}]+)\\}");
    Matcher * mFr = Pattern_matcher(pFr, block);
    while (Matcher_find(mFr)) {
        {
        const char * label = J2C_concat("$FR_", Matcher_group(mFr, 1));
        const char * f = Matcher_group(mFr, 2);
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedU(f, "\\$DUR_C:\\s*(-?[\\d.]+)", J2C_concat(label, "/$DUR_C"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedU(f, "\\$DUR_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$DUR_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$ANO:\\s*(-?[\\d.]+)", J2C_concat(label, "/$ANO"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$XSPEED:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XSPEED"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$YSPEED:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YSPEED"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$XACCEL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XACCEL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$YACCEL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YACCEL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$XSPEED_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XSPEED_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$YSPEED_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YSPEED_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$XACCEL_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XACCEL_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedS(f, "\\$YACCEL_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YACCEL_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedU(f, "\\$COMP:\\s*(-?[\\d.]+)", J2C_concat(label, "/$COMP"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedU(f, "\\$WALL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$WALL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatGD_checkedU(f, "\\$VOZ:\\s*(-?[\\d.]+)", J2C_concat(label, "/$VOZ"), reporter));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
bool hdatGD_exHDAT51_134(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize, int32_t formacaoId) {
    if ((((xsize != 1) || (ysize <= 0)) || (J2C_ALEN(data) != ysize))) {
        return false;
    }
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $EFEITO_FORMACAO_", Str_valueOfI((int32_t)(formacaoId))), ": {\n"));
    BufferedWriter_write(w, "         // Uma linha por campo (só a coluna 0 existe). BONUS_KI é mostrado × 10.\n");
    for (int32_t linha = 0; (linha < ysize); (linha++)) {
        {
        int32_t v = (data[linha] & 0xFF);
        const char * nome = ((linha < J2C_ALEN(hdatGD_NOMES_EFEITO)) ? hdatGD_NOMES_EFEITO[linha] : NULL);
        if ((nome == NULL)) {
            {
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LINHA_", Str_valueOfI((int32_t)(linha))), ": "), Str_valueOfI((int32_t)(v))), ",\n"));
            }
        } else {
            {
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $", nome), ": "), Str_valueOfI((int32_t)(((linha == 7) ? (v * 10) : v)))), ",\n"));
            }
        }
        }
    }
    BufferedWriter_write(w, "      },\n");
    return true;
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT51_134(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int32_t linhas = (((xsize == 1) && (ysize > 0)) ? ysize : 22);
    int8_t * data = J2C_NEWARR(int8_t, linhas);
    for (int32_t linha = 0; (linha < linhas); (linha++)) {
        {
        const char * nome = ((linha < J2C_ALEN(hdatGD_NOMES_EFEITO)) ? hdatGD_NOMES_EFEITO[linha] : NULL);
        void * v = ((nome != NULL) ? hdatGD_extractOptionalChecked(block, J2C_concat(J2C_concat("\\$", nome), ":\\s*(-?[\\d.]+)"), J2C_concat("$", nome), (-1), 0, ((linha == 7) ? 2550 : 255), reporter) : hdatGD_extractOptionalChecked(block, J2C_concat(J2C_concat("\\$LINHA_", Str_valueOfI((int32_t)(linha))), ":\\s*(-?[\\d.]+)"), J2C_concat("$LINHA_", Str_valueOfI((int32_t)(linha))), (-1), 0, 255, reporter));
        if ((v == NULL)) {
            continue;
        }
        (data[linha] = ((int8_t)((((linha == 7) ? (J2C_unboxi(v) / 10) : (intptr_t)v) & 0xFF))));
        }
    }
    if (((!Str_contains(block, "$FURIA:")) && Str_contains(block, "$FURIA_PERMANENTE"))) {
        {
        (data[16] = ((int8_t)((hdatGD_extractYesNo(block, "\\$FURIA_PERMANENTE:\\s*(\\w+)") ? 1 : 0))));
        }
    }
    Matcher * m = Pattern_matcher(Pattern_compile("\\$CAMPO_(\\d+):\\s*(-?[\\d.]+)"), block);
    while (Matcher_find(m)) {
        {
        int32_t pos = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        if (((pos >= 0) && (pos < J2C_ALEN(data)))) {
            {
            void * v = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat("$CAMPO_", Str_valueOfI((int32_t)(pos))), (-1), 0, 255, reporter, Matcher_group(m, NULL));
            (data[pos] = hdatGD_byteOf(v));
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
const char * hdatGD_nomeAtributo(int32_t k) {
    return (((k < J2C_ALEN(hdatGD_HDATCARTAS_NOMES)) && (hdatGD_HDATCARTAS_NOMES[k] != NULL)) ? hdatGD_HDATCARTAS_NOMES[k] : J2C_concat("ATR_", Str_format("%02d", (int64_t)(k))));
}

/* completo: 0 TODO */
bool hdatGD_exHDATCartas(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize, int32_t cardId) {
    if (((xsize <= 0) || (ysize <= 0))) {
        return false;
    }
    int32_t linhasK;
    bool tabelaShort = (J2C_ALEN(data) == ((2 * xsize) * ysize));
    if (tabelaShort) {
        (linhasK = (2 * ysize));
    } else if ((((ysize & 1) == 0) && (J2C_ALEN(data) == (xsize * ysize)))) {
        (linhasK = ysize);
    } else {
        return false;
    }
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $CARTA_", Str_valueOfI((int32_t)(cardId))), ":{\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         // Um atributo por linha, um valor por nível (0-", Str_valueOfI((int32_t)((xsize - 1)))), "). ATQ/DEF_EXIBICAO em milésimos.\n"));
    if (tabelaShort) {
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $ATRIBUTOS: ", Str_valueOfI((int32_t)(ysize))), ",\n"));
    }
    for (int32_t k = 0; (k < linhasK); (k += 2)) {
        {
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", hdatGD_nomeAtributo(k)), ": ["));
        for (int32_t nivel = 0; (nivel < xsize); (nivel++)) {
            {
            BufferedWriter_write(w, Str_valueOfI(hdatGD_readShortAtByteOffset(data, ((xsize * k) + (nivel * 2)))));
            if ((nivel < (xsize - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "],\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
    return true;
}

/* completo: 0 TODO */
int8_t * hdatGD_bdHDATCartas(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int32_t niveis = ((xsize > 0) ? xsize : hdatGD_HDATCARTAS_NIVEIS_PADRAO);
    int32_t linhas;
    Matcher * mAtr = Pattern_matcher(Pattern_compile("\\$ATRIBUTOS:\\s*(\\d+)"), block);
    if (Matcher_find(mAtr)) {
        (linhas = (2 * ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mAtr, 1)), (int32_t)(10))))));
    } else {
        (linhas = (((ysize > 0) && ((ysize & 1) == 0)) ? ysize : hdatGD_HDATCARTAS_LINHAS_PADRAO));
    }
    int8_t * data = J2C_NEWARR(int8_t, (niveis * linhas));
    for (int32_t k = 0; (k < linhas); (k += 2)) {
        {
        const char * nome = hdatGD_nomeAtributo(k);
        Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat(J2C_concat("\\$", nome), ":\\s*\\[([^\\]]*)\\]")), block);
        bool achou = Matcher_find(m);
        if (((!achou) && (!Str_startsWith(nome, "ATR_")))) {
            {
            (m = Pattern_matcher(Pattern_compile(J2C_concat(J2C_concat("\\$ATR_", Str_format("%02d", (int64_t)(k))), ":\\s*\\[([^\\]]*)\\]")), block));
            (achou = Matcher_find(m));
            }
        }
        if ((!achou)) {
            continue;
        }
        const char * * partes = Str_split(Matcher_group(m, 1), ",");
        for (int32_t nivel = 0; ((nivel < niveis) && (nivel < J2C_ALEN(partes))); (nivel++)) {
            {
            void * v = hdatGD_checkedRawGroup(Str_trim(partes[nivel]), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "["), Str_valueOfI((int32_t)(nivel))), "]"), (-1), (-32768), 65535, reporter, Matcher_group(m, NULL));
            hdatGD_writeShortAtByteOffset(data, ((niveis * k) + (nivel * 2)), v);
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
int32_t hdatGD_extractCardId(const char * block) {
    Matcher * m = Pattern_matcher(Pattern_compile("\\$CARTA_(\\d+):"), block);
    return (Matcher_find(m) ? ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) : (-1));
}

/* completo: 0 TODO */
int32_t hdatGD_readUByte(int8_t * data, int32_t ptr) {
    if (((ptr < 0) || (ptr >= J2C_ALEN(data)))) {
        return 0;
    }
    return (data[ptr] & 0xFF);
}

/* completo: 0 TODO */
int32_t hdatGD_readSByte(int8_t * data, int32_t ptr) {
    if (((ptr < 0) || (ptr >= J2C_ALEN(data)))) {
        return 0;
    }
    return ((int8_t)((data[ptr] & 0xFF)));
}

/* completo: 0 TODO */
int32_t hdatGD_readShortAt(int8_t * data, int32_t base, int32_t idx) {
    int32_t off = (base + (idx * 2));
    if (((off < 0) || ((off + 1) >= J2C_ALEN(data)))) {
        return 0;
    }
    int32_t lo = (data[off] & 0xFF);
    int32_t hi = (data[(off + 1)] & 0xFF);
    return ((hi << 8) | lo);
}

/* completo: 0 TODO */
void hdatGD_writeShortAtIdx(int8_t * data, int32_t base, int32_t idx, void * val) {
    int32_t off = (base + (idx * 2));
    if (((off < 0) || ((off + 1) >= J2C_ALEN(data)))) {
        return;
    }
    int32_t v = ((val != NULL) ? val : 0);
    (data[off] = ((int8_t)((v & 0xFF))));
    (data[(off + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
int32_t hdatGD_readShortLoose(int8_t * data) {
    if ((J2C_ALEN(data) >= 2)) {
        {
        int32_t lo = (data[0] & 0xFF);
        int32_t hi = (data[1] & 0xFF);
        return ((hi << 8) | lo);
        }
    } else if ((J2C_ALEN(data) == 1)) {
        {
        return (data[0] & 0xFF);
        }
    }
    return 0;
}

/* completo: 0 TODO */
int32_t hdatGD_readShortAtByteOffset(int8_t * data, int32_t byteOffset) {
    if (((byteOffset < 0) || ((byteOffset + 1) >= J2C_ALEN(data)))) {
        return 0;
    }
    int32_t lo = (data[byteOffset] & 0xFF);
    int32_t hi = (data[(byteOffset + 1)] & 0xFF);
    return ((hi << 8) | lo);
}

/* completo: 0 TODO */
void hdatGD_writeShortAtByteOffset(int8_t * data, int32_t byteOffset, void * val) {
    if (((byteOffset < 0) || ((byteOffset + 1) >= J2C_ALEN(data)))) {
        return;
    }
    int32_t v = ((val != NULL) ? val : 0);
    (data[byteOffset] = ((int8_t)((v & 0xFF))));
    (data[(byteOffset + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
int8_t hdatGD_byteOf(void * v) {
    return ((int8_t)(((intptr_t)(((v != NULL) ? v : 0)) & (intptr_t)(0xFF))));
}

/* parcial: 2 TODO */
void hdatGD_fillByteRow(const char * block, const char * tag, int8_t * data, int32_t offset, int32_t count, int32_t hdatIndex, ErrorReporter * reporter) {
    Pattern * p = Pattern_compile(J2C_concat(Pattern_quote(tag), ":\\s*\\[([^\\]]*)\\]"));
    Matcher * m = Pattern_matcher(p, block);
    if ((!Matcher_find(m))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), tag), hdatIndex), J2C_concat(tag, " não encontrado — linha ficará zerada")));
        return;
        }
    }
    hdatGD_fillByteRowFromCsv(Matcher_group(m, 1), tag, data, offset, count, hdatIndex, reporter);
}

/* parcial: 2 TODO */
void hdatGD_fillByteRowFromCsv(const char * csv, const char * tag, int8_t * data, int32_t offset, int32_t count, int32_t hdatIndex, ErrorReporter * reporter) {
    const char * * partes = Str_split(csv, ",");
    if ((J2C_ALEN(partes) > count)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), tag), hdatIndex), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(tag, " tem "), Str_valueOfI((int32_t)(J2C_ALEN(partes)))), " valores, mas eram esperados "), Str_valueOfI((int32_t)(count))), " — valores excedentes descartados")));
        }
    }
    for (int32_t col = 0; ((col < count) && (col < J2C_ALEN(partes))); (col++)) {
        {
        const char * raw = Str_trim(partes[col]);
        if (Str_isEmpty(raw)) {
            continue;
        }
        void * v = hdatGD_checkedRawGroup(raw, J2C_concat(J2C_concat(J2C_concat(tag, "["), Str_valueOfI((int32_t)(col))), "]"), hdatIndex, 0, 255, reporter, csv);
        if ((v != NULL)) {
            (data[(offset + col)] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
        }
        }
    }
}

/* completo: 0 TODO */
bool hdatGD_checkedYesNo(const char * raw, const char * fieldTag, int32_t hdatIndex, ErrorReporter * reporter) {
    const char * v = Str_trim(raw);
    if ((Str_eqIC(v, "YES") || Str_eqIC(v, "NO"))) {
        {
        return Str_eqIC(v, "YES");
        }
    }
    ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera YES ou NO, mas recebeu \""), v), "\" — tratado como NO")));
    return false;
}

/* completo: 0 TODO */
bool hdatGD_extractYesNo(const char * src, const char * regex) {
    Matcher * m = Pattern_matcher(Pattern_compile(regex), src);
    return (Matcher_find(m) && Str_eqIC(Matcher_group(m, 1), "YES"));
}

/* completo: 0 TODO */
void * hdatGD_extractOptionalChecked(const char * src, const char * regex, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter) {
    Matcher * m = Pattern_matcher(Pattern_compile(regex), src);
    if ((!Matcher_find(m))) {
        return NULL;
    }
    return hdatGD_checkedRawGroup(Matcher_group(m, 1), fieldTag, hdatIndex, min, max, reporter, Matcher_group(m, NULL));
}

/* completo: 0 TODO */
int32_t hdatGD_checkedU(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter) {
    void * v = hdatGD_extractOptionalChecked(src, regex, fieldTag, (-1), 0, 255, reporter);
    return ((v != NULL) ? ((intptr_t)(v) & (intptr_t)(0xFF)) : 0);
}

/* completo: 0 TODO */
int32_t hdatGD_checkedS(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter) {
    void * v = hdatGD_extractOptionalChecked(src, regex, fieldTag, (-1), (-128), 127, reporter);
    return ((v != NULL) ? ((intptr_t)(v) & (intptr_t)(0xFF)) : 0);
}

/* completo: 0 TODO */
void * hdatGD_checkedRawGroup(const char * raw, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter, const char * rawLine) {
    const char * trimmed = Str_trim(raw);
    if (Str_contains(trimmed, ".")) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), ((hdatIndex >= 0) ? hdatIndex : NULL)), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um inteiro, mas recebeu \""), trimmed), "\" (valor decimal)")));
        }
    }
    int32_t volatile value;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (value = ((int32_t)(((double)(J2C_parseDouble((const char *)(trimmed)))))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), ((hdatIndex >= 0) ? hdatIndex : NULL)), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um valor numérico, mas recebeu \""), trimmed), "\"")));
                return NULL;
            }
        }
    }
    if (((value < min) || (value > max))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), ((hdatIndex >= 0) ? hdatIndex : NULL)), rawLine), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(fieldTag, " = "), Str_valueOfI((int32_t)(value))), " está fora do range esperado ["), Str_valueOfI((int32_t)(min))), ".."), Str_valueOfI((int32_t)(max))), "] — será truncado ao gravar no binário")));
        }
    }
    return value;
}

/* static {} do Java: o j2c perdia as atribuicoes de NOMES_* */
void hdatGD__clinit(void) {
    hdatGD_DOC_GD0 = J2C_ARRLIT(const char *, 3, "Bônus de EXP por desempenho (modo 745, fim de estágio, depois da missão inicial).", "Tabela de short. Varre da última linha para a primeira: na primeira cuja col 0 o", "desempenho do round alcança, o EXP ganho = col (dificuldade + 1). Col 0 = mínimo.");
    hdatGD_NOMES_GD2 = J2C_ARRLIT(const char *, 3, "GUARDA_PROJETIL", "PERTO", "MEDIO");
    hdatGD_DOC_GD2 = J2C_ARRLIT(const char *, 2, "Distâncias da IA (modo 685). GUARDA_PROJETIL col 0 = iRangeBulletGuard;", "PERTO/MEDIO: col 0 = no chão (iDistNear/iDistMiddle), col 1 = no ar (iDistNearAir/iDistMiddleAir).");
    hdatGD_NOMES_GD4 = J2C_ARRLIT(const char *, 12, "NIVEL_IA_FACIL", "NIVEL_IA_NORMAL", "NIVEL_IA_DIFICIL", "NIVEL_EXTRA_FACIL", "NIVEL_EXTRA_NORMAL", "NIVEL_EXTRA_DIFICIL", "EXP_EXTRA_FACIL", "EXP_EXTRA_NORMAL", "EXP_EXTRA_DIFICIL", "NIVEL_FIXO_INICIAL", "NIVEL_IA_FIXO_INICIAL", "EXP_ESTAGIO_INICIAL");
    hdatGD_DOC_GD4 = J2C_ARRLIT(const char *, 3, "Progressão do arcade: coluna = estágio (0-7).", "NIVEL_IA_*: CPULevel do oponente. NIVEL_EXTRA_*: somado ao nível do jogador. EXP_EXTRA_*: EXP extra do estágio.", "*_INICIAL: usados enquanto a missão inicial não foi concluída (iMissionClear == 0).");
    hdatGD_NOMES_GD5 = J2C_ARRLIT(const char *, 2, "PONTOS_POR_COMBO", "VALOR_POR_COMBO");
    hdatGD_DOC_GD5 = J2C_ARRLIT(const char *, 3, "Tabela de short por combo: coluna = ComboCount - 2 (combo 2..15 → 0..13). Usada em DamageChange.", "PONTOS_POR_COMBO: % aplicado aos pontos do golpe especial (char HDAT 5).", "VALOR_POR_COMBO: % do dano do hit conforme o combo (escala de dano; resultado 0 vira 1).");
    hdatGD_DOC_GD8 = J2C_ARRLIT(const char *, 1, "Mapa de fonte do CREATE_STRING: coluna = código do caractere (texto do HDAT 7) → padrão do sprite da fonte.");
    hdatGD_DOC_GD9 = J2C_ARRLIT(const char *, 3, "Configuração de cena (modo 808, linha = cena). Tabela de short.", "Col 0 → LoadData[5] (pack carregado no slot 5). Col 1 → cenário (-1 = mantém; 0 = cenário atual + 1).", "Demais colunas também são lidas pelos modos 808/809/816 (função não confirmada).");
    hdatGD_DOC_GD41 = J2C_ARRLIT(const char *, 1, "BP do estágio: linha = estágio (0-7), coluna = dificuldade. BP ganho = valor × 10 (modo 745).");
    hdatGD_DOC_GD42 = J2C_ARRLIT(const char *, 1, "BP do chefe (modo 1, estágio múltiplo de 5): linha = estágio / 5, col 0 × 10 = BP.");
    hdatGD_DOC_GD53 = J2C_ARRLIT(const char *, 3, "Prêmio sorteado no fim da luta (modo 0). Linha = prêmio; coluna = dificuldade × 3 + categoria", "(0: combo máximo >= 13, 1: combo >= 8, 2: perfect). Cada coluna deve somar 100 (%).", "Linhas 1-4 → item 256 + linha; 5-7 → item linha + 12 (ver TCBManajer modo 745).");
    hdatGD_DOC_GD54 = J2C_ARRLIT(const char *, 1, "Transformação (modo 990): linha = PlayerType atual, col 0 = PlayerType depois de transformar.");
    hdatGD_HDAT3_COLS = 8;
    hdatGD_HDAT3_NOMES = J2C_NEWARR(const char *, 20);
    hdatGD_HDAT3_NOMES[1] = "L01_CANCEL_GUARD_CONTRA_ATAQUE";
    hdatGD_HDAT3_NOMES[2] = "L02_CANCEL_COMBO";
    hdatGD_HDAT3_NOMES[3] = "L03_GUARD";
    hdatGD_HDAT3_NOMES[4] = "L04_BONUS_TEMPO_VITORIA";
    hdatGD_HDAT3_NOMES[18] = "L18_INICIAR_PUSH";
    hdatGD_HDAT3_NOMES[19] = "L19_CHANCE_RUSH";
    hdatGD_HDAT50_COLS = 15;
    hdatGD_HDAT146_SHORTS_POR_ENTRADA = 10;
    hdatGD_HDAT147_COLS = 10;
    hdatGD_HDAT147_ROWS = 7;
    hdatGD_HDAT147_NOMES = J2C_NEWARR(const char *, hdatGD_HDAT147_ROWS);
    hdatGD_HDAT147_NOMES[0] = "L0_ESPERA_PROXIMO_BOTAO";
    hdatGD_HDAT147_NOMES[3] = "L3_INTERVALO_INPUT_CPU";
    hdatGD_HDAT147_NOMES[4] = "L4_FORCA_MIN_CPU";
    hdatGD_HDAT147_NOMES[5] = "L5_FORCA_MAX_CPU";
    hdatGD_HDAT148_COLS = 8;
    hdatGD_HDAT153_COLS = 11;
    hdatGD_HDAT153_ESFERAS_POR_ROUND = 7;
    hdatGD_HDAT156_COLS = 29;
    hdatGD_HDAT156_BOTOES = 7;
    hdatGD_HDAT157_CARTAS_POR_DECK = 8;
    hdatGD_HDAT163_STRIDE = 10;
    hdatGD_HDAT164_COLS = 7;
    hdatGD_NOMES_EFEITO = J2C_NEWARR(const char *, 32);
    hdatGD_NOMES_EFEITO[3] = "ATAQUE";
    hdatGD_NOMES_EFEITO[6] = "DEFESA";
    hdatGD_NOMES_EFEITO[7] = "BONUS_KI";
    hdatGD_NOMES_EFEITO[8] = "BONUS_BARRA_KI";
    hdatGD_NOMES_EFEITO[16] = "FURIA";
    hdatGD_NOMES_EFEITO[20] = "RUSH_RED";
    hdatGD_HDATCARTAS_NIVEIS_PADRAO = 11;
    hdatGD_HDATCARTAS_LINHAS_PADRAO = 56;
    hdatGD_HDATCARTAS_NOMES = J2C_NEWARR(const char *, 64);
    hdatGD_HDATCARTAS_NOMES[6] = "ATK";
    hdatGD_HDATCARTAS_NOMES[12] = "DEF";
    hdatGD_HDATCARTAS_NOMES[14] = "SYNCHRO";
    hdatGD_HDATCARTAS_NOMES[16] = "SYNCHRO_ESTOQUE";
    hdatGD_HDATCARTAS_NOMES[32] = "ANGRY";
    hdatGD_HDATCARTAS_NOMES[40] = "RUSH_RED";
    hdatGD_HDATCARTAS_NOMES[44] = "AFINIDADE";
    hdatGD_HDATCARTAS_NOMES[48] = "CUSTO";
    hdatGD_HDATCARTAS_NOMES[50] = "ATQ";
    hdatGD_HDATCARTAS_NOMES[52] = "DEF_EXIBICAO";
    hdatGD_DANO_STRIDE = 14;
}

