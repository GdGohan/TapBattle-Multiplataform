/* j2c v4: hdatChar */
#include "j2c_all.h"

const char * * hdatChar_DOC_HDAT7;
const char * * hdatChar_DOC_HDAT42;
const char * * hdatChar_SITUACOES;
const char * * hdatChar_REGEN_LABELS;
int32_t hdatChar_DANO_STRIDE;
Pattern * hdatChar_DANO_TAG;
const char * * hdatChar_VOZ_CAMPOS;
const char * * hdatChar_CAMPANHA_NOMES;
const char * * hdatChar_DESBLOQUEIO_NOMES;
void hdatChar___init(hdatChar *self) {
    if (!self) return;
}

hdatChar *hdatChar_new(void) {
    hdatChar *self = (hdatChar *)J2C_OBJECT_CALLOC(1, sizeof(hdatChar));
    if (!self) return NULL;
    self->__cls = hdatChar_CLSID;
    hdatChar___init(self);
    return self;
}

/* completo: 0 TODO */
bool hdatChar_processExtraction(BufferedWriter * w, int8_t * data, int32_t hdat, int32_t xsize, int32_t ysize) {
    switch (hdat) {
    case 0:
        hdatChar_exHDAT0(w, data, xsize, ysize);
        return true;
    case 1:
        hdatChar_exHDAT1(w, data, xsize, ysize);
        return true;
    case 2:
        hdatChar_exHDAT2(w, data, xsize, ysize);
        return true;
    case 3:
        hdatChar_exHDAT3(w, data, xsize, ysize);
        return true;
    case 4:
        hdatChar_exHDAT4(w, data, xsize, ysize);
        return true;
    case 5:
        hdatChar_exHDAT5(w, data, xsize, ysize);
        return true;
    case 6:
        hdatChar_exHDAT6(w, data, xsize, ysize);
        return true;
    case 7:
        return HdatTabela_escrever(w, "$CRESCIMENTO_POR_NIVEL", hdatChar_DOC_HDAT7, data, xsize, ysize, false, NULL);
    case 13:
        hdatChar_exHDAT13(w, data, xsize, ysize);
        return true;
    case 34:
        hdatChar_exHDAT34(w, data, xsize, ysize);
        return true;
    case 35:
        hdatChar_exHDAT35(w, data, xsize, ysize);
        return true;
    case 36:
        hdatChar_exHDAT36(w, data, xsize, ysize);
        return true;
    case 37:
        hdatChar_exHDAT37(w, data, xsize, ysize);
        return true;
    case 38:
        hdatChar_exHDAT38(w, data, xsize, ysize);
        return true;
    case 39:
        hdatChar_exHDAT39(w, data, xsize, ysize);
        return true;
    case 40:
        hdatChar_exHDAT40(w, data, xsize, ysize);
        return true;
    case 41:
        hdatChar_exHDAT41(w, data, xsize, ysize);
        return true;
    case 42:
        return HdatTabela_escrever(w, "$COMANDOS_TOUCH", hdatChar_DOC_HDAT42, data, xsize, ysize, true, NULL);
    case 43:
    case 44:
    case 45:
        hdatChar_exHDAT2(w, data, xsize, ysize);
        return true;
    default:
        if (((hdat >= 14) && (hdat <= 33))) {
            {
            hdatChar_exHDATDano(w, data, xsize, ysize, (hdat - 14));
            return true;
            }
        }
        return false;
    }
}

/* completo: 0 TODO */
int8_t * hdatChar_processBuild(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    if (Str_contains(block, "$COMPORTAMENTO_IA")) {
        return hdatChar_bdHDAT0(block, reporter);
    }
    if (Str_contains(block, "$REGENERACAO_KI")) {
        return hdatChar_bdHDAT1(block, reporter);
    }
    if (Str_contains(block, "$TEXTOS_DO_PERSONAGEM")) {
        return hdatChar_bdHDAT2(block);
    }
    if (Str_contains(block, "$STATUS_BASE_E_FISICA")) {
        return hdatChar_bdHDAT3(block, reporter);
    }
    if (Str_contains(block, "$ATRIBUTOS_DE_GOLPE")) {
        return hdatChar_bdHDAT4(block, xsize, reporter);
    }
    if (Str_contains(block, "$PONTUACAO_POR_GOLPE")) {
        return hdatChar_bdHDAT5(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$SEQUENCIAS_IA")) {
        return hdatChar_bdHDAT6(block, xsize, reporter);
    }
    if (Str_contains(block, "$ROTEIRO_CUTSCENE")) {
        return hdatChar_bdHDAT13(block, xsize, ysize, reporter);
    }
    if (Matcher_find(Pattern_matcher(hdatChar_DANO_TAG, block))) {
        return hdatChar_bdHDATDano(block, reporter);
    }
    if (Str_contains(block, "$DISPUTA_DE_PODER")) {
        return hdatChar_bdHDAT34(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$DANO_DE_EVENTOS_CUTSCENE")) {
        return hdatChar_bdHDAT35(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$SISTEMA_DE_VOZES")) {
        return hdatChar_bdHDAT36(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$DANO_NO_ESTADO_DE_FURIA")) {
        return hdatChar_bdHDAT37(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$CARTA_RECOMPENSA_ARCADE")) {
        return hdatChar_bdHDAT38(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$CENARIO_PADRAO")) {
        return hdatChar_bdHDAT39(block, reporter);
    }
    if (Str_contains(block, "$PROGRESSAO_CAMPANHA")) {
        return hdatChar_bdHDAT40(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$PERSONAGENS_DESBLOQUEAVEIS")) {
        return hdatChar_bdHDAT41(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$CRESCIMENTO_POR_NIVEL")) {
        return HdatTabela_compilar(block, xsize, ysize, false, NULL, 7, reporter);
    }
    if (Str_contains(block, "$COMANDOS_TOUCH")) {
        return HdatTabela_compilar(block, xsize, ysize, true, NULL, 42, reporter);
    }
    return NULL;
}

/* completo: 0 TODO */
void hdatChar_exHDAT0(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $COMPORTAMENTO_IA:{\n");
    BufferedWriter_write(w, "      // ─────────────────────────────────────────────────────────────────────────\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      //  Tabela de decisão da CPU (HDAT_0). Lida em TCBManajer.Game7, modo 952.\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      //  A cada frame, a CPU avalia a situação (distância + posição vertical\n");
    BufferedWriter_write(w, "      //  do oponente) e escolhe um CPUSeqNo via:\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      //      row = situação × 4 + (CPURand % 4)   → variação sorteada\n");
    BufferedWriter_write(w, "      //      col = CPULevel  (0–7 se CPU no chão, 8–15 se CPU no ar)\n");
    BufferedWriter_write(w, "      //      valor lido = CPUSeqNo → índice em $SEQUENCIAS_IA (HDAT 6)\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      //  Cada $SITUACAO tem 4 variações ($VAR_0 a $VAR_3) sorteadas via CPURand.\n");
    BufferedWriter_write(w, "      //  Cada variação define um CPUSeqNo por nível de dificuldade:\n");
    BufferedWriter_write(w, "      //      N0 = mais fácil, N7 = mais difícil.\n");
    BufferedWriter_write(w, "      //  Separado em $CHAO (CPU no chão, colunas 0–7) e\n");
    BufferedWriter_write(w, "      //              $AR   (CPU no ar,   colunas 8–15).\n");
    BufferedWriter_write(w, "      //  Valor 0 = sem ação (CPU fica parada/anda — SeqNo 0).\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      //  $POOL_DE_SEQUENCIAS (linha 44, L23200 de TCBManajer):\n");
    BufferedWriter_write(w, "      //  Limita o sorteio aleatório de CPUSeqNo por nível. A CPU só usa\n");
    BufferedWriter_write(w, "      //  SeqNos menores que esse valor (via CPURand % POOL).\n");
    BufferedWriter_write(w, "      //  N0=30 → amplo repertório (nível mais fácil).\n");
    BufferedWriter_write(w, "      //  N7=3  → CPU usa sempre as mesmas 3 sequências (mais difícil,\n");
    BufferedWriter_write(w, "      //           pois só as 3 melhores ficam disponíveis).\n");
    BufferedWriter_write(w, "      //\n");
    BufferedWriter_write(w, "      // ─────────────────────────────────────────────────────────────────────────\n");
    BufferedWriter_write(w, "\n\n");
    for (int32_t sit = 0; (sit < 11); (sit++)) {
        {
        const char * nome = ((sit < J2C_ALEN(hdatChar_SITUACOES)) ? hdatChar_SITUACOES[sit] : J2C_concat("SITUACAO_", Str_valueOfI((int32_t)(sit))));
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", nome), ":{\n"));
        for (int32_t var = 0; (var < 4); (var++)) {
            {
            int32_t row = ((sit * 4) + var);
            BufferedWriter_write(w, J2C_concat(J2C_concat("            $VAR_", Str_valueOfI((int32_t)(var))), ":{ "));
            BufferedWriter_write(w, "$CHAO:[");
            for (int32_t col = 0; (col < 8); (col++)) {
                {
                int32_t idx = ((row * xsize) + col);
                int32_t val = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
                BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("N", Str_valueOfI((int32_t)(col))), ":"), Str_valueOfI((int32_t)(val))), ((col < 7) ? ", " : "")));
                }
            }
            BufferedWriter_write(w, "], $AR:[");
            for (int32_t col = 0; (col < 8); (col++)) {
                {
                int32_t idx = (((row * xsize) + 8) + col);
                int32_t val = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
                BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("N", Str_valueOfI((int32_t)(col))), ":"), Str_valueOfI((int32_t)(val))), ((col < 7) ? ", " : "")));
                }
            }
            BufferedWriter_write(w, "] },\n");
            }
        }
        BufferedWriter_write(w, "         },\n");
        }
    }
    if ((ysize > 44)) {
        {
        BufferedWriter_write(w, "\n         $POOL_DE_SEQUENCIAS:{\n");
        BufferedWriter_write(w, "            $CHAO:[ ");
        for (int32_t col = 0; (col < 8); (col++)) {
            {
            int32_t idx = ((44 * xsize) + col);
            int32_t val = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("N", Str_valueOfI((int32_t)(col))), ":"), Str_valueOfI((int32_t)(val))), ((col < 7) ? ", " : "")));
            }
        }
        BufferedWriter_write(w, " ],\n");
        BufferedWriter_write(w, "            $AR:[   ");
        for (int32_t col = 0; (col < 8); (col++)) {
            {
            int32_t idx = (((44 * xsize) + 8) + col);
            int32_t val = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("N", Str_valueOfI((int32_t)(col))), ":"), Str_valueOfI((int32_t)(val))), ((col < 7) ? ", " : "")));
            }
        }
        BufferedWriter_write(w, " ]\n");
        BufferedWriter_write(w, "         },\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT0(const char * block, ErrorReporter * reporter) {
    int32_t xsize = 16;
    int32_t ysize = 45;
    int8_t * data = J2C_NEWARR(int8_t, (xsize * ysize));
    for (int32_t sit = 0; (sit < 11); (sit++)) {
        {
        const char * nome = ((sit < J2C_ALEN(hdatChar_SITUACOES)) ? hdatChar_SITUACOES[sit] : J2C_concat("SITUACAO_", Str_valueOfI((int32_t)(sit))));
        const char * sitBlock = hdatChar_extractBlock(block, J2C_concat("\\$", nome));
        if ((sitBlock == NULL)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), J2C_concat("$", nome)), 0), J2C_concat(J2C_concat("$COMPORTAMENTO_IA está sem o bloco $", nome), " — situação ficará zerada")));
            continue;
            }
        }
        for (int32_t var = 0; (var < 4); (var++)) {
            {
            int32_t row = ((sit * 4) + var);
            const char * varBlock = hdatChar_extractBlock(sitBlock, J2C_concat("\\$VAR_", Str_valueOfI((int32_t)(var))));
            if ((varBlock == NULL)) {
                continue;
            }
            const char * chaoBlock = hdatChar_extractBracket(varBlock, "\\$CHAO");
            const char * arBlock = hdatChar_extractBracket(varBlock, "\\$AR");
            for (int32_t col = 0; (col < 8); (col++)) {
                {
                (data[((row * xsize) + col)] = ((int8_t)(hdatChar_extractNivelChecked(chaoBlock, col, J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "/$VAR_"), Str_valueOfI((int32_t)(var))), "/$CHAO"), 0, reporter))));
                (data[(((row * xsize) + 8) + col)] = ((int8_t)(hdatChar_extractNivelChecked(arBlock, col, J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "/$VAR_"), Str_valueOfI((int32_t)(var))), "/$AR"), 0, reporter))));
                }
            }
            }
        }
        }
    }
    const char * poolBlock = hdatChar_extractBlock(block, "\\$POOL_DE_SEQUENCIAS");
    if ((poolBlock != NULL)) {
        {
        const char * chaoBlock = hdatChar_extractBracket(poolBlock, "\\$CHAO");
        const char * arBlock = hdatChar_extractBracket(poolBlock, "\\$AR");
        for (int32_t col = 0; (col < 8); (col++)) {
            {
            (data[((44 * xsize) + col)] = ((int8_t)(hdatChar_extractNivelChecked(chaoBlock, col, "$POOL_DE_SEQUENCIAS/$CHAO", 0, reporter))));
            (data[(((44 * xsize) + 8) + col)] = ((int8_t)(hdatChar_extractNivelChecked(arBlock, col, "$POOL_DE_SEQUENCIAS/$AR", 0, reporter))));
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT1(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $REGENERACAO_KI:{\n");
    for (int32_t i = 0; (i < 4); (i++)) {
        {
        int32_t base = (i * 2);
        int32_t div = ((base < J2C_ALEN(data)) ? (data[base] & 0xFF) : 1);
        int32_t bon = (((base + 1) < J2C_ALEN(data)) ? (data[(base + 1)] & 0xFF) : 0);
        const char * value = ((div == 100) ? Str_valueOfI(bon) : J2C_concat(J2C_concat(Str_valueOfI((int32_t)(bon)), "/"), Str_valueOfI((int32_t)(div))));
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         ", hdatChar_REGEN_LABELS[i]), ": "), value), ",\n"));
        }
    }
    BufferedWriter_write(w, "         // Nota: Valores em % do dano convertido em Ki. 300 de dano, 30% do dano convertido em Ki = 100 de ki (uma barra)\n");
    BufferedWriter_write(w, "         // \"B/D\" = bônus/divisor exatos do binário (o jogo usa dano * B / D).\n");
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT1(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(hdatChar_REGEN_LABELS); j2c_iNone++) {
        const char * label = hdatChar_REGEN_LABELS[j2c_iNone];
        {
        Matcher * frac = Pattern_matcher(Pattern_compile(J2C_concat(label, ":\\s*(\\d+)\\s*/\\s*(\\d+)")), block);
        if (Matcher_find(frac)) {
            {
            void * bon = hdatChar_checkedRawGroup(Matcher_group(frac, 1), J2C_concat("$", label), 1, 0, 255, reporter, Matcher_group(frac, NULL));
            void * div = hdatChar_checkedRawGroup(Matcher_group(frac, 2), J2C_concat("$", label), 1, 0, 255, reporter, Matcher_group(frac, NULL));
            ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((div != NULL) ? div : 100)) & (intptr_t)(0xFF)));
            ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((bon != NULL) ? bon : 0)) & (intptr_t)(0xFF)));
            continue;
            }
        }
        void * percent = hdatChar_extractOptionalChecked(block, J2C_concat(label, ":\\s*(-?[\\d.]+)"), J2C_concat("$", label), 1, 0, 255, reporter);
        int32_t p = ((percent != NULL) ? percent : 0);
        ByteArrayOutputStream_writeArray(baos, (100 & 0xFF));
        ByteArrayOutputStream_writeArray(baos, (p & 0xFF));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatChar_exHDAT2(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $TEXTOS_DO_PERSONAGEM:{\n");
    int32_t ptr = 0;
    int32_t len = J2C_ALEN(data);
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int8_t * chunk = J2C_NEWARR(int8_t, 0);
        if (((ptr + 2) <= len)) {
            {
            int32_t strLen = (((data[ptr] & 0xFF) << 8) | (data[(ptr + 1)] & 0xFF));
            (ptr += 2);
            if ((strLen > 0)) {
                {
                int32_t available = J2C_minI(strLen, (len - ptr));
                (chunk = J2C_NEWARR(int8_t, available));
                J2C_arraycopy(data, ptr, chunk, 0, available, sizeof(*(chunk)));
                (ptr += available);
                }
            }
            }
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $LINHA_", Str_valueOfI((int32_t)(i))), ": "), BinExtractor_quoteText(chunk)), ",\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatChar_bdHDAT2(const char * block) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat("\\$LINHA_\\d+:\\s*(SJIS)?", BinBuilder_QUOTED_TEXT)), block);
    Charset * sjis = NULL;
    while (Matcher_find(m)) {
        {
        Charset * cs = J2C_TODO("campo de objeto sem tipo", "UTF_8");
        if ((Matcher_group(m, 1) != NULL)) {
            {
            if ((sjis == NULL)) {
                (sjis = BinExtractor_shiftJis());
            }
            if ((sjis == NULL)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("Shift_JIS não existe nesta plataforma ($LINHA_ com SJIS\"\")"))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
            }
            (cs = sjis);
            }
        }
        int8_t * b = BinBuilder_encodeText(Matcher_group(m, 2), cs);
        ByteArrayOutputStream_writeArray(baos, ((J2C_ALEN(b) >> 8) & 0xFF));
        ByteArrayOutputStream_writeArray(baos, (J2C_ALEN(b) & 0xFF));
        ByteArrayOutputStream_writeArray(baos, b);
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatChar_exHDAT3(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $STATUS_BASE_E_FISICA:{\n");
    BufferedWriter_write(w, "      // ─────────────────────────────────────────────────────────────────────────\n");
    BufferedWriter_write(w, "      //  CORPO:      $LARGURA, $ALTURA\n");
    BufferedWriter_write(w, "      //  MOVIMENTO:  $VELOCIDADE_MOVIMENTO  — em direção ao oponente e vertical aéreo\n");
    BufferedWriter_write(w, "      //              $VELOCIDADE_RECUO       — se afastando do oponente\n");
    BufferedWriter_write(w, "      //              $VELOCIDADE_DASH_VERTICAL — cima/baixo durante o dash\n");
    BufferedWriter_write(w, "      //              $DISTANCIA_AGARRE       — teleporte dos ATK_FLAGS 8 e 128\n");
    BufferedWriter_write(w, "      //              $PODE_VOAR              — 0=não, 1=sim (flutua livremente)\n");
    BufferedWriter_write(w, "      //  STATS:      $VIDA_INICIAL, $ATK_BASE\n");
    BufferedWriter_write(w, "      //              $KI_MAXIMO_BASE, $VELOCIDADE_CARGA_KI\n");
    BufferedWriter_write(w, "      //              $DEFESA_BASE\n");
    BufferedWriter_write(w, "      //              $TIPO_COUNTER — throw do counter (ATK_FLAGS bit 2):\n");
    BufferedWriter_write(w, "      //                              0–29=agarre chão, 30–59=agarre aéreo\n");
    BufferedWriter_write(w, "      //  IDENTIDADE: $ID_ATRIBUTO  — ícone na seleção e afinidade com cartas\n");
    BufferedWriter_write(w, "      //              $ANIM_ENTRADA, $PONTOS_EQUIPAR_CARTAS\n");
    BufferedWriter_write(w, "      // ─────────────────────────────────────────────────────────────────────────\n");
    BufferedWriter_write(w, "\n\n");
    int32_t * vals = J2C_NEWARR(int32_t, J2C_ALEN(data));
    for (int32_t i = 0; (i < J2C_ALEN(data)); (i++)) {
        (vals[i] = (data[i] & 0xFF));
    }
    BufferedWriter_write(w, "         // --- CORPO ---\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat("         $LARGURA: ", Str_valueOfI((int32_t)((vals[3] / 2)))), (((vals[3] % 2) != 0) ? ".5" : "")), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $ALTURA: ", Str_valueOfI((int32_t)(vals[4]))), ",\n"));
    BufferedWriter_write(w, "\n");
    BufferedWriter_write(w, "         // --- MOVIMENTO ---\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $VELOCIDADE_MOVIMENTO: ", Str_valueOfI((int32_t)(vals[0]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $VELOCIDADE_RECUO: ", Str_valueOfI((int32_t)(vals[1]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $VELOCIDADE_DASH_VERTICAL: ", Str_valueOfI((int32_t)(vals[7]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $DISTANCIA_AGARRE: ", Str_valueOfI((int32_t)(vals[5]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $PODE_VOAR: ", Str_valueOfI((int32_t)(vals[6]))), ",\n"));
    BufferedWriter_write(w, "\n");
    BufferedWriter_write(w, "         // --- STATS ---\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $VIDA_INICIAL: ", Str_valueOfI((int32_t)(vals[11]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $ATK_BASE: ", Str_valueOfI((int32_t)((vals[12] * 10)))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $KI_MAXIMO_BASE: ", Str_valueOfI((int32_t)((vals[8] * 100)))), ",\n"));
    BufferedWriter_write(w, "         //O jogo tem duas barras por padrão, então 1 + 2 = 3.\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $VELOCIDADE_CARGA_KI: ", Str_valueOfI((int32_t)(vals[10]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $DEFESA_BASE: ", Str_valueOfI((int32_t)((vals[14] * 10)))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $TIPO_COUNTER: ", Str_valueOfI((int32_t)(vals[13]))), ",\n"));
    BufferedWriter_write(w, "\n");
    BufferedWriter_write(w, "         // --- IDENTIDADE ---\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $ID_ATRIBUTO: ", Str_valueOfI((int32_t)(vals[9]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $ANIM_ENTRADA: ", Str_valueOfI((int32_t)(vals[16]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $PONTOS_EQUIPAR_CARTAS: ", Str_valueOfI((int32_t)(vals[17]))), ",\n"));
    BufferedWriter_write(w, "\n");
    BufferedWriter_write(w, "         // Campos sem função conhecida. Mantenha os valores originais\n");
    BufferedWriter_write(w, "         // ou experimente alterá-los para descobrir novos comportamentos.\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $DESCONHECIDO_2: ", Str_valueOfI((int32_t)(vals[2]))), ",\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $DESCONHECIDO_15: ", Str_valueOfI((int32_t)(vals[15]))), "\n"));
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT3(const char * block, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, 18);
    (data[0] = ((int8_t)(hdatChar_checked(block, "\\$VELOCIDADE_MOVIMENTO:\\s*(-?[\\d.]+)", "$VELOCIDADE_MOVIMENTO", 3, 0, 255, reporter))));
    (data[1] = ((int8_t)(hdatChar_checked(block, "\\$VELOCIDADE_RECUO:\\s*(-?[\\d.]+)", "$VELOCIDADE_RECUO", 3, 0, 255, reporter))));
    (data[2] = ((int8_t)(hdatChar_checked(block, "\\$DESCONHECIDO_2:\\s*(-?[\\d.]+)", "$DESCONHECIDO_2", 3, 0, 255, reporter))));
    (data[3] = ((int8_t)(hdatChar_larguraToByte(block, reporter))));
    (data[4] = ((int8_t)(hdatChar_checked(block, "\\$ALTURA:\\s*(-?[\\d.]+)", "$ALTURA", 3, 0, 255, reporter))));
    (data[5] = ((int8_t)(hdatChar_checked(block, "\\$DISTANCIA_AGARRE:\\s*(-?[\\d.]+)", "$DISTANCIA_AGARRE", 3, 0, 255, reporter))));
    (data[6] = ((int8_t)(hdatChar_checked(block, "\\$PODE_VOAR:\\s*(-?[\\d.]+)", "$PODE_VOAR", 3, 0, 1, reporter))));
    (data[7] = ((int8_t)(hdatChar_checked(block, "\\$VELOCIDADE_DASH_VERTICAL:\\s*(-?[\\d.]+)", "$VELOCIDADE_DASH_VERTICAL", 3, 0, 255, reporter))));
    (data[8] = ((int8_t)((hdatChar_checked(block, "\\$KI_MAXIMO_BASE:\\s*(-?[\\d.]+)", "$KI_MAXIMO_BASE", 3, 0, 25500, reporter) / 100))));
    (data[9] = ((int8_t)(hdatChar_checked(block, "\\$ID_ATRIBUTO:\\s*(-?[\\d.]+)", "$ID_ATRIBUTO", 3, 0, 255, reporter))));
    (data[10] = ((int8_t)(hdatChar_checked(block, "\\$VELOCIDADE_CARGA_KI:\\s*(-?[\\d.]+)", "$VELOCIDADE_CARGA_KI", 3, 0, 255, reporter))));
    (data[11] = ((int8_t)(hdatChar_checked(block, "\\$VIDA_INICIAL:\\s*(-?[\\d.]+)", "$VIDA_INICIAL", 3, 0, 255, reporter))));
    (data[12] = ((int8_t)((hdatChar_checked(block, "\\$ATK_BASE:\\s*(-?[\\d.]+)", "$ATK_BASE", 3, 0, 2550, reporter) / 10))));
    (data[13] = ((int8_t)(hdatChar_checked(block, "\\$TIPO_COUNTER:\\s*(-?[\\d.]+)", "$TIPO_COUNTER", 3, 0, 255, reporter))));
    (data[14] = ((int8_t)((hdatChar_checked(block, "\\$DEFESA_BASE:\\s*(-?[\\d.]+)", "$DEFESA_BASE", 3, 0, 2550, reporter) / 10))));
    (data[15] = ((int8_t)(hdatChar_checked(block, "\\$DESCONHECIDO_15:\\s*(-?[\\d.]+)", "$DESCONHECIDO_15", 3, 0, 255, reporter))));
    (data[16] = ((int8_t)(hdatChar_checked(block, "\\$ANIM_ENTRADA:\\s*(-?[\\d.]+)", "$ANIM_ENTRADA", 3, 0, 255, reporter))));
    (data[17] = ((int8_t)(hdatChar_checked(block, "\\$PONTOS_EQUIPAR_CARTAS:\\s*(-?[\\d.]+)", "$PONTOS_EQUIPAR_CARTAS", 3, 0, 255, reporter))));
    return data;
}

/* completo: 0 TODO */
int32_t hdatChar_larguraToByte(const char * block, ErrorReporter * reporter) {
    Matcher * m = Pattern_matcher(Pattern_compile("\\$LARGURA:\\s*(-?[\\d.]+)"), block);
    if ((!Matcher_find(m))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LARGURA"), 3), "$LARGURA não encontrado no bloco"));
        return 0;
        }
    }
    int32_t volatile v;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (v = ((int32_t)(lround((((double)(J2C_parseDouble((const char *)(Matcher_group(m, 1))))) * 2)))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LARGURA"), 3), Matcher_group(m, NULL)), J2C_concat(J2C_concat("$LARGURA espera um número, mas recebeu \"", Matcher_group(m, 1)), "\"")));
                return 0;
            }
        }
    }
    if (((v < 0) || (v > 255))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LARGURA"), 3), Matcher_group(m, NULL)), J2C_concat(J2C_concat("$LARGURA = ", Matcher_group(m, 1)), " está fora do range esperado [0..127.5]")));
        }
    }
    return v;
}

/* completo: 0 TODO */
void hdatChar_exHDAT4(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $ATRIBUTOS_DE_GOLPE:{\n");
    int32_t stride = hdatChar_hdat4Stride(xsize);
    int32_t count = (J2C_ALEN(data) / stride);
    BufferedWriter_write(w, "      // (documentação de campos disponível no histórico do projeto)\n\n");
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t base = (i * stride);
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $GOLPE_", Str_valueOfI((int32_t)(i))), ":{\n"));
        BufferedWriter_write(w, "            // --- GOLPE ---\n");
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ATK_FLAGS: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 0))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_INICIAL: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 2))))), ",\n"));
        BufferedWriter_write(w, "            // --- PROJÉTIL ---\n");
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_ANIM_NORMAL: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 4))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_ANIM_ABAIXO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 34))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_ANIM_ACIMA: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 36))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_ANIM_ACERTAR_GLOBAL: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 38))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_ANIM_AO_ACERTAR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 6))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $PROJETIL_COLISAO_CHAO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 40))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $HOMING: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 26))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $HOMING_VELOCIDADE: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 28))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $MAX_REPETICOES: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 30))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $SUBPROJETIL_ANIM_ID: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 18))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $SUBPROJETIL_ANIM_AO_ACERTAR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 20))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $SUBPROJETIL_COLISAO_CHAO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 42))))), ",\n"));
        BufferedWriter_write(w, "            // --- ATACANTE ---\n");
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_AO_ACERTAR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 32))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_SEQ_CHAO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 10))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_END_CHAO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 12))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_SEQ_AR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 14))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $ANIM_END_AR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 16))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $POUSO_AO_ERRAR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 8))))), ",\n"));
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $POUSO_AO_ACERTAR: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 22))))), ",\n"));
        BufferedWriter_write(w, "            // --- OPONENTE ---\n");
        BufferedWriter_write(w, J2C_concat(J2C_concat("            $OPONENTE_ANIM_SENDO_AGARRADO: ", Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + 24))))), ",\n"));
        if ((stride > 44)) {
            BufferedWriter_write(w, "            // Campos sem função conhecida.\n");
        }
        for (int32_t off = 44; ((off + 1) < stride); (off += 2)) {
            {
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("            $DESCONHECIDO_", Str_valueOfI((int32_t)(off))), ": "), Str_valueOfI((int32_t)(hdatChar_readS16(data, (base + off))))), (((off + 3) < stride) ? ",\n" : "\n")));
            }
        }
        BufferedWriter_write(w, "         },\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int32_t hdatChar_hdat4Stride(int32_t xsize) {
    return ((xsize > 0) ? (xsize * 2) : 48);
}

/* parcial: 2 TODO */
int8_t * hdatChar_bdHDAT4(const char * block, int32_t xsize, ErrorReporter * reporter) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    int32_t stride = hdatChar_hdat4Stride(xsize);
    J2CList * golpeIndices = J2CList_new();
    Matcher * mIdx = Pattern_matcher(Pattern_compile("\\$GOLPE_(\\d+)\\s*:\\s*\\{"), block);
    while (Matcher_find(mIdx)) {
        J2CList_add(golpeIndices, J2C_box(((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mIdx, 1)), (int32_t)(10))))));
    }
    int32_t found = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(golpeIndices); j2c_iNone++) {
        int32_t golpeNum = (int32_t)J2CList_get(golpeIndices, j2c_iNone);
        {
        const char * golpeLabel = J2C_concat("$GOLPE_", Str_valueOfI((int32_t)(golpeNum)));
        const char * c = hdatChar_extractBlock(block, J2C_concat("\\$GOLPE_", Str_valueOfI((int32_t)(golpeNum))));
        if ((c == NULL)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), golpeLabel), 4), J2C_concat(golpeLabel, " tem chaves desbalanceadas — bloco ignorado")));
            continue;
            }
        }
        (found++);
        ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ATK_FLAGS:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ATK_FLAGS"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_INICIAL:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_INICIAL"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_ANIM_NORMAL:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_ANIM_NORMAL"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_ANIM_AO_ACERTAR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_ANIM_AO_ACERTAR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$POUSO_AO_ERRAR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$POUSO_AO_ERRAR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_SEQ_CHAO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_SEQ_CHAO"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_END_CHAO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_END_CHAO"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_SEQ_AR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_SEQ_AR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_END_AR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_END_AR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$SUBPROJETIL_ANIM_ID:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$SUBPROJETIL_ANIM_ID"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$SUBPROJETIL_ANIM_AO_ACERTAR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$SUBPROJETIL_ANIM_AO_ACERTAR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$POUSO_AO_ACERTAR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$POUSO_AO_ACERTAR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$OPONENTE_ANIM_SENDO_AGARRADO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$OPONENTE_ANIM_SENDO_AGARRADO"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$HOMING:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$HOMING"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$HOMING_VELOCIDADE:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$HOMING_VELOCIDADE"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$MAX_REPETICOES:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$MAX_REPETICOES"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$ANIM_AO_ACERTAR:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$ANIM_AO_ACERTAR"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_ANIM_ABAIXO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_ANIM_ABAIXO"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_ANIM_ACIMA:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_ANIM_ACIMA"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_ANIM_ACERTAR_GLOBAL:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_ANIM_ACERTAR_GLOBAL"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$PROJETIL_COLISAO_CHAO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$PROJETIL_COLISAO_CHAO"), reporter));
        hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, "\\$SUBPROJETIL_COLISAO_CHAO:\\s*(-?[\\d.]+)", J2C_concat(golpeLabel, "/$SUBPROJETIL_COLISAO_CHAO"), reporter));
        for (int32_t off = 44; ((off + 1) < stride); (off += 2)) {
            {
            hdatChar_writeShortLE(baos, hdatChar_checkedS16(c, J2C_concat(J2C_concat("\\$DESCONHECIDO_", Str_valueOfI((int32_t)(off))), ":\\s*(-?[\\d.]+)"), J2C_concat(J2C_concat(golpeLabel, "/$DESCONHECIDO_"), Str_valueOfI((int32_t)(off))), reporter));
            }
        }
        ByteArrayOutputStream_writeArray(out, J2C_arrcopyOf(ByteArrayOutputStream_toByteArray(baos), stride, sizeof(*(ByteArrayOutputStream_toByteArray(baos)))));
        }
    }
    if ((found == 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), "$GOLPE_N"), 4), "$ATRIBUTOS_DE_GOLPE não contém nenhum $GOLPE_N reconhecível — verifique chaves balanceadas"));
        }
    }
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
void hdatChar_exHDAT5(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $PONTUACAO_POR_GOLPE:{\n");
    BufferedWriter_write(w, "      // Pontos adicionados ao placar ao acertar com cada animação especial.\n");
    BufferedWriter_write(w, "      // Indexado por animação: $ANO_27 = índice 0, ..., $ANO_66 = índice 39.\n");
    BufferedWriter_write(w, "      // 0 = sem pontuação para esse golpe.\n\n");
    for (int32_t i = 0; (i < 40); (i++)) {
        {
        int32_t ptr = (i * 2);
        int32_t value = (((ptr + 1) < J2C_ALEN(data)) ? ((data[ptr] & 0xFF) | ((data[(ptr + 1)] & 0xFF) << 8)) : 0);
        BufferedWriter_write(w, Str_format("         $ANO_%d: %d,\n", (int64_t)((i + 27)), (int64_t)(value)));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatChar_bdHDAT5(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, 80);
    Pattern * p = Pattern_compile("\\$ANO_(\\d+):\\s*(-?[\\d.]+)");
    Matcher * m = Pattern_matcher(p, block);
    while (Matcher_find(m)) {
        {
        int32_t ano = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        void * value = hdatChar_checkedRawGroup(Matcher_group(m, 2), J2C_concat("$ANO_", Str_valueOfI((int32_t)(ano))), 5, 0, 65535, reporter, Matcher_group(m, NULL));
        int32_t i = (ano - 27);
        if (((i < 0) || (i >= 40))) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$ANO_", Str_valueOfI((int32_t)(ano)))), 5), J2C_concat(J2C_concat("$ANO_", Str_valueOfI((int32_t)(ano))), " está fora do range válido (27-66) para $PONTUACAO_POR_GOLPE — ignorado")));
            continue;
            }
        }
        int32_t v = ((value != NULL) ? value : 0);
        int32_t ptr = (i * 2);
        (data[ptr] = ((int8_t)((v & 0xFF))));
        (data[(ptr + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT6(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SEQUENCIAS_IA:{\n");
    BufferedWriter_write(w, "      // Tabela de sequências de input da CPU (HDAT_6).\n\n");
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int32_t rowStart = (i * xsize);
        if ((rowStart >= J2C_ALEN(data))) {
            break;
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $SEQ_", Str_valueOfI((int32_t)(i))), ":{\n"));
        for (int32_t step = 0; (step < 4); (step++)) {
            {
            int32_t pAct = (rowStart + (step * 2));
            int32_t pTime = ((rowStart + (step * 2)) + 1);
            int32_t act = ((pAct < J2C_ALEN(data)) ? (data[pAct] & 0xFF) : 0);
            int32_t time = ((pTime < J2C_ALEN(data)) ? (data[pTime] & 0xFF) : 0);
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("            {$ACT:", Str_valueOfI((int32_t)(act))), ", $ACT_TIME:"), Str_valueOfI((int32_t)(time))), "}"));
            if ((step < 3)) {
                BufferedWriter_write(w, ",");
            }
            BufferedWriter_write(w, "\n");
            }
        }
        if ((xsize >= 10)) {
            {
            int32_t continua = (((rowStart + 8) < J2C_ALEN(data)) ? (data[(rowStart + 8)] & 0xFF) : 0);
            int32_t exigeCan = (((rowStart + 9) < J2C_ALEN(data)) ? (data[(rowStart + 9)] & 0xFF) : 0);
            BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("            $CONTINUA:", Str_valueOfI((int32_t)(continua))), ", $EXIGE_CANCEL:"), Str_valueOfI((int32_t)(exigeCan))), "\n"));
            }
        }
        BufferedWriter_write(w, "         },\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatChar_bdHDAT6(const char * block, int32_t xsize, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    int32_t maxSeq = 0;
    Matcher * mCount = Pattern_matcher(Pattern_compile("\\$SEQ_(\\d+)"), block);
    while (Matcher_find(mCount)) {
        {
        (maxSeq = J2C_maxI(maxSeq, ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))))));
        }
    }
    for (int32_t i = 0; (i <= maxSeq); (i++)) {
        {
        int8_t * row = J2C_NEWARR(int8_t, xsize);
        const char * content = hdatChar_extractBlock(block, J2C_concat("\\$SEQ_", Str_valueOfI((int32_t)(i))));
        if ((content != NULL)) {
            {
            Pattern * pStep = Pattern_compile("\\{\\s*\\$ACT\\s*:\\s*(-?[\\d.]+)\\s*,\\s*\\$ACT_TIME\\s*:\\s*(-?[\\d.]+)\\s*\\}");
            Matcher * mStep = Pattern_matcher(pStep, content);
            J2CList * steps = J2CList_new();
            while ((Matcher_find(mStep) && (J2CList_size(steps) < 4))) {
                {
                void * act = hdatChar_checkedRawGroup(Matcher_group(mStep, 1), J2C_concat(J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i))), "/$ACT"), 6, 0, 255, reporter, Matcher_group(mStep, NULL));
                void * time = hdatChar_checkedRawGroup(Matcher_group(mStep, 2), J2C_concat(J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i))), "/$ACT_TIME"), 6, 0, 255, reporter, Matcher_group(mStep, NULL));
                J2CList_add(steps, (void *)(J2C_ARRLIT(int32_t, 2, ((act != NULL) ? act : 0), ((time != NULL) ? time : 0))));
                }
            }
            for (int32_t step = 0; (step < J2CList_size(steps)); (step++)) {
                {
                (row[(step * 2)] = ((int8_t)((((int32_t *)(J2CList_get(steps, step)))[0] & 0xFF))));
                (row[((step * 2) + 1)] = ((int8_t)((((int32_t *)(J2CList_get(steps, step)))[1] & 0xFF))));
                }
            }
            if ((xsize >= 10)) {
                {
                void * cont = hdatChar_extractOptionalChecked(content, "\\$CONTINUA\\s*:\\s*(-?[\\d.]+)", J2C_concat(J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i))), "/$CONTINUA"), 6, 0, 255, reporter);
                (row[8] = ((int8_t)(((intptr_t)(((cont != NULL) ? cont : 0)) & (intptr_t)(0xFF)))));
                void * canc = hdatChar_extractOptionalChecked(content, "\\$EXIGE_CANCEL\\s*:\\s*(-?[\\d.]+)", J2C_concat(J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i))), "/$EXIGE_CANCEL"), 6, 0, 1, reporter);
                (row[9] = ((int8_t)(((intptr_t)(((canc != NULL) ? canc : 0)) & (intptr_t)(0xFF)))));
                }
            }
            }
        } else {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i)))), 6), J2C_concat(J2C_concat("$SEQ_", Str_valueOfI((int32_t)(i))), " foi referenciado, mas o bloco correspondente não foi encontrado (chaves desbalanceadas?)")));
            }
        }
        ByteArrayOutputStream_writeArray(baos, row);
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatChar_exHDAT13(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $ROTEIRO_CUTSCENE:{\n");
    BufferedWriter_write(w, "         // Ativado por hitbox flag=20. O 3º valor da hitbox (COORDS) é o índice do evento.\n");
    BufferedWriter_write(w, "         // $ALVO: 0=effect.pac | 1=char.pac do player | outro valor=ranura 2\n");
    BufferedWriter_write(w, "         // $DURACAO: 0 ou valor negativo = até mudar a animação; N positivo = limite de frames\n");
    BufferedWriter_write(w, "         // $Z_LAYER: 0=prioridade 200 (eventos 8/9: 10); 1=17 (evento 8: 19; evento 9: 21); outro=400\n");
    BufferedWriter_write(w, "         // $ANIM_ID: animação virado para a direita (0=sem animação); $ANIM_FLIP: virado para a esquerda\n");
    BufferedWriter_write(w, "         // $CAM_MODE: 0=câmera normal | diferente de 0=origem MID em 0,0; 1 também ativa tela cheia\n");
    BufferedWriter_write(w, "         //            Eventos 8 e 9 são posicionados em MID 0,0 independentemente de $CAM_MODE.\n");
    BufferedWriter_write(w, "         // $TRAVAR_VIT: diferente de 0 congela o oponente no estado 925\n");
    BufferedWriter_write(w, "         // $FLAG: 0=nada | 1=PlayerState do atacante | 2=PlayerState do oponente se Life<=0\n");
    BufferedWriter_write(w, "         //        3=scroll até o atacante | 4=desativa seguimento de câmera | 5=foca o oponente | 6=parede na borda\n");
    BufferedWriter_write(w, "         //        7=oponente atravessa bordas | 8=atacante atravessa bordas | 9=ambos atravessam bordas\n");
    BufferedWriter_write(w, "         //        10-12=teleporte do oponente | 13-15=teleporte do atacante\n\n");
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int32_t ptr = ((i * 2) * xsize);
        if (((ptr + 15) >= J2C_ALEN(data))) {
            break;
        }
        int32_t alvo = hdatChar_readS16(data, (ptr + 0));
        int32_t duracao = hdatChar_readS16(data, (ptr + 2));
        int32_t zLayer = hdatChar_readS16(data, (ptr + 4));
        int32_t animId = hdatChar_readS16(data, (ptr + 6));
        int32_t animFlip = hdatChar_readS16(data, (ptr + 8));
        int32_t camMode = hdatChar_readS16(data, (ptr + 10));
        int32_t travarVit = hdatChar_readS16(data, (ptr + 12));
        int32_t mapEvt = hdatChar_readS16(data, (ptr + 14));
        BufferedWriter_write(w, Str_format("         $EVT_%02d: { $ALVO:%d, $DURACAO:%d, $Z_LAYER:%d, $ANIM_ID:%d, $ANIM_FLIP:%d, $CAM_MODE:%d, $TRAVAR_VIT:%d, $FLAG:%d },\n", (int64_t)(i), (int64_t)(alvo), (int64_t)(duracao), (int64_t)(zLayer), (int64_t)(animId), (int64_t)(animFlip), (int64_t)(camMode), (int64_t)(travarVit), (int64_t)(mapEvt)));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatChar_bdHDAT13(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, ((ysize * 2) * xsize));
    Pattern * p = Pattern_compile(J2C_concat(J2C_concat("\\$EVT_(\\d+):\\s*\\{\\s*\\$ALVO:(-?[\\d.]+),\\s*\\$DURACAO:(-?[\\d.]+),\\s*\\$Z_LAYER:(-?[\\d.]+),", "\\s*\\$ANIM_ID:(-?[\\d.]+),\\s*\\$ANIM_FLIP:(-?[\\d.]+),\\s*\\$CAM_MODE:(-?[\\d.]+),"), "\\s*\\$TRAVAR_VIT:(-?[\\d.]+),\\s*\\$FLAG:(-?[\\d.]+)\\s*\\}"));
    Matcher * m = Pattern_matcher(p, block);
    int32_t matched = 0;
    while (Matcher_find(m)) {
        {
        (matched++);
        int32_t i = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        if ((i >= ysize)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$EVT_", Str_valueOfI((int32_t)(i)))), 13), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$EVT_", Str_valueOfI((int32_t)(i))), " está além do YSIZE ("), Str_valueOfI((int32_t)(ysize))), ") deste bloco — ignorado")));
            continue;
            }
        }
        int32_t ptr = ((i * 2) * xsize);
        if (((ptr + 15) >= J2C_ALEN(data))) {
            continue;
        }
        const char * label = J2C_concat("$EVT_", Str_valueOfI((int32_t)(i)));
        hdatChar_writeShortAt(data, (ptr + 0), hdatChar_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$ALVO"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 2), hdatChar_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$DURACAO"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 4), hdatChar_checkedRawGroup(Matcher_group(m, 4), J2C_concat(label, "/$Z_LAYER"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 6), hdatChar_checkedRawGroup(Matcher_group(m, 5), J2C_concat(label, "/$ANIM_ID"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 8), hdatChar_checkedRawGroup(Matcher_group(m, 6), J2C_concat(label, "/$ANIM_FLIP"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 10), hdatChar_checkedRawGroup(Matcher_group(m, 7), J2C_concat(label, "/$CAM_MODE"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 12), hdatChar_checkedRawGroup(Matcher_group(m, 8), J2C_concat(label, "/$TRAVAR_VIT"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        hdatChar_writeShortAt(data, (ptr + 14), hdatChar_checkedRawGroup(Matcher_group(m, 9), J2C_concat(label, "/$FLAG"), 13, (-32768), 65535, reporter, Matcher_group(m, NULL)));
        }
    }
    int32_t declaredCount = hdatChar_countOccurrences(block, "$EVT_");
    if ((declaredCount > matched)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$EVT_N"), 13), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$ROTEIRO_CUTSCENE declara ", Str_valueOfI((int32_t)(declaredCount))), " ocorrência(s) de $EVT_, mas apenas "), Str_valueOfI((int32_t)(matched))), " puderam ser interpretadas — verifique campos faltando ou sintaxe do bloco")));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDATDano(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize, int32_t damageType) {
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $REACAO_DANO_", Str_valueOfI((int32_t)(damageType))), ":{\n"));
    if ((((ysize == 0) || (data == NULL)) || (J2C_ALEN(data) == 0))) {
        {
        BufferedWriter_write(w, J2C_concat(J2C_concat("      // nula — este personagem não define a reação ", Str_valueOfI((int32_t)(damageType))), "\n"));
        BufferedWriter_write(w, "      },\n");
        return;
        }
    }
    if ((damageType == 0)) {
        {
        BufferedWriter_write(w, "      // $FR_N passo | $DUR_C/$DUR_A duração chão/ar (255=indefinido) | $ANO animação\n");
        BufferedWriter_write(w, "      // $XSPEED/$YSPEED/$XACCEL/$YACCEL física no chão\n");
        BufferedWriter_write(w, "      // $XSPEED_A/$YSPEED_A/$XACCEL_A/$YACCEL_A física no ar (ou posição relativa em agarre)\n");
        BufferedWriter_write(w, "      // $COMP próxima reação ao tocar chão/parede | $WALL borda | $VOZ som\n\n");
        }
    }
    int32_t count = ((ysize > 0) ? ysize : (J2C_ALEN(data) / hdatChar_DANO_STRIDE));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t b = (i * hdatChar_DANO_STRIDE);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $FR_", Str_valueOfI((int32_t)(i))), ": {"), "$DUR_C: "), Str_valueOfI((int32_t)(hdatChar_readUByte(data, (b + 0))))), ", $DUR_A: "), Str_valueOfI((int32_t)(hdatChar_readUByte(data, (b + 1))))), ", $ANO: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 2))))), ", $XSPEED: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 3))))), ", $YSPEED: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 4))))), ", $XACCEL: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 5))))), ", $YACCEL: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 6))))), ", $XSPEED_A: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 7))))), ", $YSPEED_A: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 8))))), ", $XACCEL_A: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 9))))), ", $YACCEL_A: "), Str_valueOfI((int32_t)(hdatChar_readSByte(data, (b + 10))))), ", $COMP: "), Str_valueOfI((int32_t)(hdatChar_readUByte(data, (b + 11))))), ", $WALL: "), Str_valueOfI((int32_t)(hdatChar_readUByte(data, (b + 12))))), ", $VOZ: "), Str_valueOfI((int32_t)(hdatChar_readUByte(data, (b + 13))))), "},\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDATDano(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Pattern * pFr = Pattern_compile("\\$FR_(\\d+):\\s*\\{([^}]+)\\}");
    Matcher * mFr = Pattern_matcher(pFr, block);
    while (Matcher_find(mFr)) {
        {
        const char * label = J2C_concat("$FR_", Matcher_group(mFr, 1));
        const char * f = Matcher_group(mFr, 2);
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedU(f, "\\$DUR_C:\\s*(-?[\\d.]+)", J2C_concat(label, "/$DUR_C"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedU(f, "\\$DUR_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$DUR_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$ANO:\\s*(-?[\\d.]+)", J2C_concat(label, "/$ANO"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$XSPEED:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XSPEED"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$YSPEED:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YSPEED"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$XACCEL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XACCEL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$YACCEL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YACCEL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$XSPEED_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XSPEED_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$YSPEED_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YSPEED_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$XACCEL_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$XACCEL_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedS(f, "\\$YACCEL_A:\\s*(-?[\\d.]+)", J2C_concat(label, "/$YACCEL_A"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedU(f, "\\$COMP:\\s*(-?[\\d.]+)", J2C_concat(label, "/$COMP"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedU(f, "\\$WALL:\\s*(-?[\\d.]+)", J2C_concat(label, "/$WALL"), reporter));
        ByteArrayOutputStream_writeArray(baos, hdatChar_checkedU(f, "\\$VOZ:\\s*(-?[\\d.]+)", J2C_concat(label, "/$VOZ"), reporter));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}

/* completo: 0 TODO */
void hdatChar_exHDAT34(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $DISPUTA_DE_PODER:{\n");
    BufferedWriter_write(w, "         // A disputa começa quando este personagem está na animação gatilho e o oponente está\n");
    BufferedWriter_write(w, "         // a 240 px ou mais, parado/andando (ANO 0-12 ou 81) e com ki >= 100. Ver #HELP/binChar.md.\n\n");
    int32_t anim = ((J2C_ALEN(data) > 0) ? (data[0] & 0xFF) : 0);
    int32_t cena = ((J2C_ALEN(data) > 1) ? (data[1] & 0xFF) : 0);
    BufferedWriter_write(w, Str_format("         $ANIM_GATILHO: %d,\n", (int64_t)(anim)));
    BufferedWriter_write(w, "         // Animação que ativa a disputa (ex: pose de carregamento do especial).\n\n");
    BufferedWriter_write(w, Str_format("         $TEM_CUTSCENE: %d,\n", (int64_t)(cena)));
    BufferedWriter_write(w, "         // 0 = mostra a imagem final (ANO 280 do vencedor) por 90 frames; diferente de 0 = pula a imagem.\n");
    BufferedWriter_write(w, "         // Vale também para o fim da cena do golpe Extreme.\n");
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT34(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (xsize * ysize));
    void * anim = hdatChar_extractOptionalChecked(block, "\\$ANIM_GATILHO:\\s*(-?[\\d.]+)", "$ANIM_GATILHO", 34, 0, 255, reporter);
    if (((anim != NULL) && (J2C_ALEN(data) > 0))) {
        (data[0] = ((int8_t)(((intptr_t)(anim) & (intptr_t)(0xFF)))));
    }
    void * cena = hdatChar_extractOptionalChecked(block, "\\$TEM_CUTSCENE:\\s*(-?[\\d.]+)", "$TEM_CUTSCENE", 34, 0, 255, reporter);
    if (((cena != NULL) && (J2C_ALEN(data) > 1))) {
        (data[1] = ((int8_t)(((intptr_t)(cena) & (intptr_t)(0xFF)))));
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT35(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $DANO_DE_EVENTOS_CUTSCENE:{\n");
    BufferedWriter_write(w, "         // $DANO: valor base antes dos multiplicadores de ATK/DEF. $ANIM: animação do evento (0=nenhuma).\n\n");
    int32_t stride = (xsize * 2);
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int32_t ptr = (i * stride);
        if (((ptr + 3) >= J2C_ALEN(data))) {
            break;
        }
        int32_t dano = hdatChar_readShortU(data, (ptr + 0));
        int32_t anim = hdatChar_readShortU(data, (ptr + 2));
        BufferedWriter_write(w, Str_format("         $LINHA_%d: { $DANO:%d, $ANIM:%d },\n", (int64_t)(i), (int64_t)(dano), (int64_t)(anim)));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT35(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int32_t stride = (xsize * 2);
    int8_t * data = J2C_NEWARR(int8_t, (stride * ysize));
    Pattern * p = Pattern_compile("\\$LINHA_(\\d+):\\s*\\{\\s*\\$DANO:(-?[\\d.]+),\\s*\\$ANIM:(-?[\\d.]+)\\s*\\}");
    Matcher * m = Pattern_matcher(p, block);
    int32_t matched = 0;
    while (Matcher_find(m)) {
        {
        (matched++);
        int32_t i = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        if ((i >= ysize)) {
            continue;
        }
        const char * label = J2C_concat("$LINHA_", Str_valueOfI((int32_t)(i)));
        void * dano = hdatChar_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$DANO"), 35, (-32768), 65535, reporter, Matcher_group(m, NULL));
        void * anim = hdatChar_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$ANIM"), 35, (-32768), 65535, reporter, Matcher_group(m, NULL));
        int32_t ptr = (i * stride);
        hdatChar_writeShortAt(data, (ptr + 0), dano);
        hdatChar_writeShortAt(data, (ptr + 2), anim);
        }
    }
    int32_t declared = hdatChar_countOccurrences(block, "$LINHA_");
    if ((declared > matched)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$LINHA_N"), 35), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$DANO_DE_EVENTOS_CUTSCENE declara ", Str_valueOfI((int32_t)(declared))), " linha(s), mas apenas "), Str_valueOfI((int32_t)(matched))), " foram interpretadas corretamente")));
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT36(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SISTEMA_DE_VOZES:{\n");
    BufferedWriter_write(w, "         // ID do som tocado em cada situação.\n");
    BufferedWriter_write(w, "         // 0 = sem voz. 1-79 = som global (o jogo subtrai 1 antes de tocar). 80+ = voz do personagem.\n\n");
    for (int32_t i = 0; ((i < ysize) && (i < J2C_ALEN(hdatChar_VOZ_CAMPOS))); (i++)) {
        {
        int32_t ptr = (i * xsize);
        int32_t val = ((ptr < J2C_ALEN(data)) ? (data[ptr] & 0xFF) : 0);
        BufferedWriter_write(w, Str_format("         %-26s %d,\n", J2C_concat(hdatChar_VOZ_CAMPOS[i], ":"), (int64_t)(val)));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 1 TODO */
int8_t * hdatChar_bdHDAT36(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (xsize * ysize));
    for (int32_t i = 0; ((i < J2C_ALEN(hdatChar_VOZ_CAMPOS)) && (i < ysize)); (i++)) {
        {
        const char * key = J2C_TODO("API externa sem stub", "Pattern.quote");
        void * v = hdatChar_extractOptionalChecked(block, J2C_concat(key, ":\\s*(-?[\\d.]+)"), hdatChar_VOZ_CAMPOS[i], 36, 0, 255, reporter);
        if ((v != NULL)) {
            {
            int32_t ptr = (i * xsize);
            if ((ptr < J2C_ALEN(data))) {
                (data[ptr] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
            }
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT37(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t value = (((data != NULL) && (J2C_ALEN(data) > 0)) ? (data[0] & 0xFF) : 0);
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $DANO_NO_ESTADO_DE_FURIA: ", Str_valueOfI((int32_t)(value))), ",\n"));
    BufferedWriter_write(w, "      // Multiplicador de dano durante a fúria. 100 = dano normal, 150 = +50%.\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT37(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (xsize * ysize));
    void * v = hdatChar_extractOptionalChecked(block, "\\$DANO_NO_ESTADO_DE_FURIA:\\s*(-?[\\d.]+)", "$DANO_NO_ESTADO_DE_FURIA", 37, 0, 255, reporter);
    if (((v != NULL) && (J2C_ALEN(data) > 0))) {
        (data[0] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT38(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t value = (((data != NULL) && (J2C_ALEN(data) >= 2)) ? ((data[0] & 0xFF) | ((data[1] & 0xFF) << 8)) : (((data != NULL) && (J2C_ALEN(data) > 0)) ? (data[0] & 0xFF) : 0));
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $CARTA_RECOMPENSA_ARCADE: ", Str_valueOfI((int32_t)(value))), ",\n"));
    BufferedWriter_write(w, "      // Índice da carta recebida ao vencer o modo arcade com este personagem.\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT38(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, J2C_maxI(2, (xsize * ysize)));
    void * v = hdatChar_extractOptionalChecked(block, "\\$CARTA_RECOMPENSA_ARCADE:\\s*(-?[\\d.]+)", "$CARTA_RECOMPENSA_ARCADE", 38, 0, 65535, reporter);
    if ((v != NULL)) {
        {
        if ((J2C_ALEN(data) >= 2)) {
            {
            (data[0] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
            (data[1] = ((int8_t)((((intptr_t)(v) >> (intptr_t)(8)) & 0xFF))));
            }
        } else if ((J2C_ALEN(data) == 1)) {
            {
            (data[0] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT39(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    int32_t value = (((data != NULL) && (J2C_ALEN(data) > 0)) ? (data[0] & 0xFF) : 0);
    BufferedWriter_write(w, J2C_concat(J2C_concat("      $CENARIO_PADRAO: ", Str_valueOfI((int32_t)(value))), ",\n"));
    BufferedWriter_write(w, "      // Arena carregada quando este personagem é o oponente.\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT39(const char * block, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, 1);
    void * v = hdatChar_extractOptionalChecked(block, "\\$CENARIO_PADRAO:\\s*(-?[\\d.]+)", "$CENARIO_PADRAO", 39, 0, 255, reporter);
    if ((v != NULL)) {
        (data[0] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
    }
    return data;
}

/* completo: 0 TODO */
void hdatChar_exHDAT40(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $PROGRESSAO_CAMPANHA:{\n");
    BufferedWriter_write(w, "      // Índices de personagem (valor - 1 = ID real). 0 = slot vazio.\n\n");
    for (int32_t row = 0; (row < ysize); (row++)) {
        {
        const char * label = ((row < J2C_ALEN(hdatChar_CAMPANHA_NOMES)) ? hdatChar_CAMPANHA_NOMES[row] : J2C_concat("LINHA_", Str_valueOfI((int32_t)(row))));
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", label), ": ["));
        for (int32_t col = 0; (col < xsize); (col++)) {
            {
            int32_t idx = ((row * xsize) + col);
            int32_t v = ((idx < J2C_ALEN(data)) ? (data[idx] & 0xFF) : 0);
            BufferedWriter_write(w, Str_valueOfI(v));
            if ((col < (xsize - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "],\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT40(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    return hdatChar_buildIndexedRows(block, xsize, ysize, hdatChar_CAMPANHA_NOMES, 40, reporter);
}

/* completo: 0 TODO */
void hdatChar_exHDAT41(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $PERSONAGENS_DESBLOQUEAVEIS:{\n");
    BufferedWriter_write(w, "      // Personagens desbloqueados ao vencer o arcade. Valor = ID + 1. 0 = fim.\n\n");
    for (int32_t diff = 0; (diff < ysize); (diff++)) {
        {
        const char * name = ((diff < J2C_ALEN(hdatChar_DESBLOQUEIO_NOMES)) ? hdatChar_DESBLOQUEIO_NOMES[diff] : J2C_concat("DIFICULDADE_", Str_valueOfI((int32_t)(diff))));
        int32_t ptr = (diff * xsize);
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", name), ": ["));
        for (int32_t col = 0; (col < xsize); (col++)) {
            {
            int32_t v = (((ptr + col) < J2C_ALEN(data)) ? (data[(ptr + col)] & 0xFF) : 0);
            BufferedWriter_write(w, Str_valueOfI(v));
            if ((col < (xsize - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "],\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* completo: 0 TODO */
int8_t * hdatChar_bdHDAT41(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    return hdatChar_buildIndexedRows(block, xsize, ysize, hdatChar_DESBLOQUEIO_NOMES, 41, reporter);
}

/* parcial: 2 TODO */
int8_t * hdatChar_buildIndexedRows(const char * block, int32_t xsize, int32_t ysize, const char * * nomes, int32_t hdatIndex, ErrorReporter * reporter) {
    int8_t * data = J2C_NEWARR(int8_t, (xsize * ysize));
    for (int32_t row = 0; (row < ysize); (row++)) {
        {
        const char * label = ((row < J2C_ALEN(nomes)) ? nomes[row] : J2C_concat("LINHA_", Str_valueOfI((int32_t)(row))));
        Pattern * p = Pattern_compile(J2C_concat(J2C_concat("\\$", label), ":\\s*\\[([^\\]]+)\\]"));
        Matcher * m = Pattern_matcher(p, block);
        if ((!Matcher_find(m))) {
            continue;
        }
        const char * * vals = Str_split(Matcher_group(m, 1), ",");
        if ((J2C_ALEN(vals) > xsize)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$", label)), hdatIndex), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", label), " tem "), Str_valueOfI((int32_t)(J2C_ALEN(vals)))), " valores, mas XSIZE é "), Str_valueOfI((int32_t)(xsize))), " — valores excedentes serão descartados")));
            }
        }
        for (int32_t col = 0; (col < J2C_minI(J2C_ALEN(vals), xsize)); (col++)) {
            {
            void * v = hdatChar_checkedRawGroup(Str_trim(vals[col]), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", label), "["), Str_valueOfI((int32_t)(col))), "]"), hdatIndex, 0, 255, reporter, Matcher_group(m, NULL));
            if ((v != NULL)) {
                (data[((row * xsize) + col)] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
            }
            }
        }
        }
    }
    return data;
}

/* completo: 0 TODO */
int16_t hdatChar_readS16(int8_t * data, int32_t ptr) {
    if (((ptr + 1) >= J2C_ALEN(data))) {
        return 0;
    }
    return ((int16_t)(((data[ptr] & 0xFF) | ((data[(ptr + 1)] & 0xFF) << 8))));
}

/* completo: 0 TODO */
int32_t hdatChar_readShortU(int8_t * data, int32_t ptr) {
    if (((ptr + 1) >= J2C_ALEN(data))) {
        return 0;
    }
    return ((data[ptr] & 0xFF) | ((data[(ptr + 1)] & 0xFF) << 8));
}

/* completo: 0 TODO */
void hdatChar_writeShortAt(int8_t * data, int32_t ptr, void * value) {
    if (((value == NULL) || ((ptr + 1) >= J2C_ALEN(data)))) {
        return;
    }
    (data[ptr] = ((int8_t)(((intptr_t)(value) & (intptr_t)(0xFF)))));
    (data[(ptr + 1)] = ((int8_t)((((intptr_t)(value) >> (intptr_t)(8)) & 0xFF))));
}

/* completo: 0 TODO */
int32_t hdatChar_readUByte(int8_t * data, int32_t ptr) {
    if ((ptr >= J2C_ALEN(data))) {
        return 0;
    }
    return (data[ptr] & 0xFF);
}

/* completo: 0 TODO */
int32_t hdatChar_readSByte(int8_t * data, int32_t ptr) {
    if ((ptr >= J2C_ALEN(data))) {
        return 0;
    }
    return ((int8_t)((data[ptr] & 0xFF)));
}

/* completo: 0 TODO */
void hdatChar_writeShortLE(OutputStream * os, void * v) {
    int32_t value = ((v != NULL) ? v : 0);
    OutputStream_writeArray(os, (value & 0xFF));
    OutputStream_writeArray(os, ((value >> 8) & 0xFF));
}

/* completo: 0 TODO */
const char * hdatChar_extractBlock(const char * src, const char * key) {
    Pattern * p = Pattern_compile(J2C_concat(key, "\\s*:\\s*\\{"));
    Matcher * m = Pattern_matcher(p, src);
    if ((!Matcher_find(m))) {
        return NULL;
    }
    int32_t start = Matcher_end(m);
    int32_t depth = 1;
    for (int32_t i = start; (i < Str_len(src)); (i++)) {
        {
        uint16_t c = Str_charAt(src, i);
        if ((c == '{')) {
            (depth++);
        } else if (((c == '}') && ((--depth) == 0))) {
            return Str_sub2(src, start, i);
        }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
const char * hdatChar_extractBracket(const char * src, const char * key) {
    Pattern * p = Pattern_compile(J2C_concat(key, "\\s*:\\s*\\[(.+?)\\]"));
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? Matcher_group(m, 1) : NULL);
}

/* completo: 0 TODO */
int32_t hdatChar_countOccurrences(const char * haystack, const char * needle) {
    int32_t count = 0;
    int32_t idx = 0;
    while (((idx = Str_indexOfFrom(haystack, needle, idx)) != (-1))) {
        {
        (count++);
        (idx += Str_len(needle));
        }
    }
    return count;
}

/* completo: 0 TODO */
int32_t hdatChar_extractNivelChecked(const char * src, int32_t n, const char * fieldPath, int32_t hdatIndex, ErrorReporter * reporter) {
    if ((src == NULL)) {
        return 0;
    }
    Pattern * p = Pattern_compile(J2C_concat(J2C_concat("N", Str_valueOfI((int32_t)(n))), "\\s*:\\s*(-?[\\d.]+)"));
    Matcher * m = Pattern_matcher(p, src);
    if ((!Matcher_find(m))) {
        return 0;
    }
    void * v = hdatChar_checkedRawGroup(Matcher_group(m, 1), J2C_concat(J2C_concat(fieldPath, "/N"), Str_valueOfI((int32_t)(n))), hdatIndex, 0, 255, reporter, Matcher_group(m, NULL));
    return ((v != NULL) ? v : 0);
}

/* completo: 0 TODO */
void * hdatChar_extractOptionalChecked(const char * src, const char * regex, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter) {
    Matcher * m = Pattern_matcher(Pattern_compile(regex), src);
    if ((!Matcher_find(m))) {
        return NULL;
    }
    return hdatChar_checkedRawGroup(Matcher_group(m, 1), fieldTag, hdatIndex, min, max, reporter, Matcher_group(m, NULL));
}

/* completo: 0 TODO */
int32_t hdatChar_checked(const char * src, const char * regex, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter) {
    Matcher * m = Pattern_matcher(Pattern_compile(regex), src);
    if ((!Matcher_find(m))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), J2C_concat(fieldTag, " não encontrado no bloco")));
        return 0;
        }
    }
    void * v = hdatChar_checkedRawGroup(Matcher_group(m, 1), fieldTag, hdatIndex, min, max, reporter, Matcher_group(m, NULL));
    return ((v != NULL) ? v : 0);
}

/* completo: 0 TODO */
void * hdatChar_checkedS16(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter) {
    return hdatChar_extractOptionalChecked(src, regex, fieldTag, 4, (-32768), 65535, reporter);
}

/* completo: 0 TODO */
int32_t hdatChar_checkedU(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter) {
    void * v = hdatChar_extractOptionalChecked(src, regex, fieldTag, (-1), 0, 255, reporter);
    return ((v != NULL) ? ((intptr_t)(v) & (intptr_t)(0xFF)) : 0);
}

/* completo: 0 TODO */
int32_t hdatChar_checkedS(const char * src, const char * regex, const char * fieldTag, ErrorReporter * reporter) {
    void * v = hdatChar_extractOptionalChecked(src, regex, fieldTag, (-1), (-128), 127, reporter);
    return ((v != NULL) ? ((intptr_t)(v) & (intptr_t)(0xFF)) : 0);
}

/* completo: 0 TODO */
void * hdatChar_checkedRawGroup(const char * raw, const char * fieldTag, int32_t hdatIndex, int32_t min, int32_t max, ErrorReporter * reporter, const char * rawLine) {
    const char * trimmed = Str_trim(raw);
    if (Str_contains(trimmed, ".")) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um inteiro, mas recebeu \""), trimmed), "\" (valor decimal)")));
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
                ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um valor numérico, mas recebeu \""), trimmed), "\"")));
                return NULL;
            }
        }
    }
    if (((value < min) || (value > max))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(fieldTag, " = "), Str_valueOfI((int32_t)(value))), " está fora do range esperado ["), Str_valueOfI((int32_t)(min))), ".."), Str_valueOfI((int32_t)(max))), "] — será truncado ao gravar no binário")));
        }
    }
    return value;
}

void hdatChar__clinit(void) {
    hdatChar_DOC_HDAT7 = J2C_ARRLIT(const char *, 3, "Crescimento por nível: linha = nível (0-98). Stat no nível N = base do HDAT 3 + soma das linhas 0..N.", "Col 0 = HP (GetHP, base [11])   col 1 = ATK (GetAttack, base [12])   col 2 = KI/Synchro (GetSynchro, base [8] x 100)", "Col 3 = DEF (GetDeffence, base [14])   col 21 = custo de cartas (GetCost, base [17]). Demais colunas não são lidas.");
    hdatChar_DOC_HDAT42 = J2C_ARRLIT(const char *, 3, "Comandos de toque (Game8, modo 38). Tabela de short; linha = situação (distância/estado)", "+ 20 quando Synchro >= 100. Col 0 = golpe disparado (0 = nenhum), col 1 = custo de Synchro (x 100).", "A linha seguinte (N + 1) é a do comando de continuação.");
    hdatChar_SITUACOES = J2C_ARRLIT(const char *, 11, "PROXIMO_CHAO", "MEDIO_CHAO", "LONGE_CHAO", "PROXIMO_AR_BAIXO", "MEDIO_AR_BAIXO", "LONGE_AR", "PROJETIL_VINDO", "ATAQUE_RECEBIDO", "PROXIMO_AR_ALTO", "MEDIO_AR_ALTO", "LONGE_AR_ALTO");
    hdatChar_REGEN_LABELS = J2C_ARRLIT(const char *, 4, "AO_ATACAR", "AO_RECEBER_DANO", "AO_DEFENDER", "AO_BATER_NA_GUARDA");
    hdatChar_DANO_STRIDE = 14;
    hdatChar_DANO_TAG = Pattern_compile("\\$REACAO_(?:DE_)?DANO_\\d");
    hdatChar_VOZ_CAMPOS = J2C_ARRLIT(const char *, 16, "$DESCONHECIDO_0", "$DESCONHECIDO_1", "$CUTSCENE_INICIO", "$CUTSCENE_HIT_1", "$CUTSCENE_HIT_2", "$CUTSCENE_HIT_3", "$CUTSCENE_HIT_4", "$CUTSCENE_POS_EVENTO", "$SELECAO_DE_CARTAS", "$DISPUTA_DE_KI", "$EVENTO_10", "$DESCONHECIDO_11", "$DESCONHECIDO_12", "$DESCONHECIDO_13", "$DESCONHECIDO_14", "$DESCONHECIDO_15");
    hdatChar_CAMPANHA_NOMES = J2C_ARRLIT(const char *, 4, "ARCADE", "BOSS_CANDIDATOS", "DESCONHECIDO", "HISTORIA");
    hdatChar_DESBLOQUEIO_NOMES = J2C_ARRLIT(const char *, 3, "EASY", "NORMAL", "HARD");
}

