/* corrigido: o texto vai para um arquivo temporario (o Java usa ByteArrayOutputStream);
 * NaN de Double.NaN trocado por 0.0/0.0. */
int8_t * SprExtractor_sprBinExtractor(int8_t * seg, File * sprDir) {
    int32_t movieCount = SprExtractor_readShortLE(seg, 0);
    File * tmpBin = File_new2(sprDir, "_spr_bin_tmp.txt");
    BufferedWriter * out = BufferedWriter_newFile(tmpBin);
    SprWriter * w = SprWriter_new(out);
    int32_t p = 2;
    int32_t * offs = J2C_NEWARR(int32_t, movieCount);
    for (int32_t i = 0; (i < movieCount); (i++)) {
        {
        (offs[i] = ((SprExtractor_readIntLE(seg, p) + (movieCount * 8)) + 2));
        (p += 8);
        }
    }
    J2CMap * imageDimsCache = J2CMap_new();
    for (int32_t m = 0; (m < movieCount); (m++)) {
        {
        int32_t cur = offs[m];
        int32_t psz = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t pco = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t ssz = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t sco = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t fco = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t lp = SprExtractor_readShortLE(seg, cur);
        (cur += 2);
        int32_t tp = SprExtractor_readIntLE(seg, cur);
        (cur += 4);
        SprWriter_writeLine(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$MOVIE_", Str_valueOfI((int32_t)(m))), ": {$INFO:{"), "$PSZ: "), Str_valueOfI((int32_t)(psz))), ", $PCO: "), Str_valueOfI((int32_t)(pco))), ", $SSZ: "), Str_valueOfI((int32_t)(ssz))), ", $SCO: "), Str_valueOfI((int32_t)(sco))), ", $FCO: "), Str_valueOfI((int32_t)(fco))), ", $LP: "), Str_valueOfI((int32_t)(lp))), ", $TP: "), Str_valueOfI((int32_t)(tp))), "},"));
        TickState * * * ticks = J2C_NEWARR2(TickState * *, pco, fco);
        double * prevRotByLayer = J2C_NEWARR(double, pco);
        ({ __typeof__(prevRotByLayer) j2c_fa = (prevRotByLayer); __typeof__(*j2c_fa) j2c_fv = (0.0 / 0.0); if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (0), (J2C_ALEN(j2c_fa)), &j2c_fv); });
        for (int32_t tick = 0; (tick < fco); (tick++)) {
            {
            for (int32_t layer = 0; (layer < pco); (layer++)) {
                {
                int32_t objBase = cur;
                TickState * ts = TickState_new();
                int16_t imgId = SprExtractor_readShortLE(seg, cur);
                (ts->img = imgId);
                if ((imgId != (-1))) {
                    {
                    int16_t * vt = J2C_NEWARR(int16_t, 8);
                    for (int32_t k = 0; (k < 8); (k++)) {
                        (vt[k] = SprExtractor_readShortLE(seg, ((cur + 2) + (k * 2))));
                    }
                    int16_t * uv = J2C_NEWARR(int16_t, 8);
                    for (int32_t k = 0; (k < 8); (k++)) {
                        (uv[k] = SprExtractor_readShortLE(seg, ((cur + 18) + (k * 2))));
                    }
                    double * midGeom = SprExtractor_extractQuadGeometry(vt, prevRotByLayer[layer]);
                    (ts->midX = midGeom[0]);
                    (ts->midY = midGeom[1]);
                    (ts->midW = midGeom[2]);
                    (ts->midH = midGeom[3]);
                    double normalizedRot = midGeom[4];
                    (ts->flipX = (midGeom[5] != 0));
                    (ts->flipY = (midGeom[6] != 0));
                    double rotDelta = (normalizedRot - fmod((fmod(prevRotByLayer[layer], 360) + 360), 360));
                    while ((rotDelta > 180)) {
                        (rotDelta -= 360);
                    }
                    while ((rotDelta < (-180))) {
                        (rotDelta += 360);
                    }
                    double unwrappedRot = (J2C_isNaN(prevRotByLayer[layer]) ? normalizedRot : (prevRotByLayer[layer] + rotDelta));
                    (ts->rot = unwrappedRot);
                    (prevRotByLayer[layer] = unwrappedRot);
                    (ts->cropX = uv[0]);
                    (ts->cropY = uv[1]);
                    (ts->cropW = (uv[4] - uv[0]));
                    (ts->cropH = (uv[3] - uv[1]));
                    (ts->alpha = (seg[(cur + 34)] & 0xFF));
                    (ts->mode = (seg[(cur + 35)] & 0xFF));
                    }
                }
                (ticks[layer][tick] = ts);
                (cur = (objBase + psz));
                }
            }
            }
        }
        for (int32_t layer = 0; (layer < pco); (layer++)) {
            {
            SprWriter_writeLine(w, J2C_concat(J2C_concat("   $LAYER_", Str_valueOfI((int32_t)(layer))), ": {"));
            SprExtractor_writeCompressedLayer(w, ticks[layer], fco, sprDir, imageDimsCache);
            SprWriter_writeLine(w, "   },");
            }
        }
        SprWriter_writeLine(w, "},");
        }
    }
    SprWriter_close(w);
    FILE * fin = fopen(tmpBin->path, "rb");
    int32_t n = 0;
    if (fin) { fseek(fin, 0, SEEK_END); n = (int32_t)ftell(fin); rewind(fin); }
    int8_t * result = J2C_NEWARR(int8_t, n);
    if (fin) { fread(result, 1, (size_t)n, fin); fclose(fin); }
    File_delete(tmpBin);
    return result;
}
