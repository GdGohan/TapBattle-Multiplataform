/* j2c v4: SprExtractor */
#include "j2c_all.h"

double SprExtractor_TOLERANCE_PX;
double SprExtractor_TOLERANCE_ALPHA;
double SprExtractor_TOLERANCE_ROT_DEGREES;
void SprExtractor___init(SprExtractor *self) {
    if (!self) return;
}

SprExtractor *SprExtractor_new(void) {
    SprExtractor *self = (SprExtractor *)J2C_OBJECT_CALLOC(1, sizeof(SprExtractor));
    if (!self) return NULL;
    self->__cls = SprExtractor_CLSID;
    SprExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void SprExtractor_setTolerancePx(double v) {
    (SprExtractor_TOLERANCE_PX = v);
}

/* completo: 0 TODO */
void SprExtractor_setToleranceAlpha(double v) {
    (SprExtractor_TOLERANCE_ALPHA = v);
}

/* completo: 0 TODO */
void SprExtractor_setToleranceRotDegrees(double v) {
    (SprExtractor_TOLERANCE_ROT_DEGREES = v);
}

/* completo: 0 TODO */
void SprExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    File * sprDir = File_new2(outDir, J2C_concat(index, ".spr"));
    if ((!File_exists(sprDir))) {
        File_mkdirs(sprDir);
    }
    int8_t * seg = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, seg, 0, dataSize, sizeof(*(seg)));
    SprExtractor_extractMiniPac(seg, sprDir);
}

/* completo: 0 TODO */
void SprExtractor_extractMiniPac(int8_t * seg, File * sprDir) {
    if (((seg == NULL) || (J2C_ALEN(seg) < 2))) {
        return;
    }
    int32_t count = SprExtractor_readShortLE(seg, 0);
    int32_t headerSize = (2 + (count * 16));
    int32_t internalPngCount = 0;
    int32_t pos = 2;
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t type = SprExtractor_readIntBE(seg, (pos + 8));
        if ((type == 0x706E6700)) {
            (internalPngCount++);
        }
        (pos += 16);
        }
    }
    int32_t pngPtr = 0;
    int32_t wavPtr = internalPngCount;
    int32_t webpPtr = 0;
    (pos = 2);
    J2CList * pendingBinSegments = J2CList_new();
    J2CList * pendingBinNames = J2CList_new();
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t off = SprExtractor_readIntLE(seg, pos);
        int32_t size = SprExtractor_readIntLE(seg, (pos + 4));
        int32_t type = SprExtractor_readIntBE(seg, (pos + 8));
        (pos += 16);
        int32_t dataOff = (headerSize + off);
        const char * name = NULL;
        if ((type == 0x706E6700)) {
            (name = SprExtractor_idx3((pngPtr++)));
        } else if ((type == 0x77617600)) {
            (name = SprExtractor_idx3((wavPtr++)));
        } else if ((type == 0x77656200)) {
            (name = SprExtractor_idx3((webpPtr++)));
        } else {
            (name = "000");
        }
        if ((type == 0x706E6700)) {
            {
            SprExtractor_saveBytes(seg, dataOff, size, File_new2(sprDir, J2C_concat(name, ".png")));
            }
        } else if ((type == 0x62696E00)) {
            {
            J2CList_add(pendingBinSegments, (void *)(SprExtractor_slice(seg, dataOff, size)));
            J2CList_add(pendingBinNames, (void *)(J2C_strkeep(name)));
            }
        } else if ((type == 0x77656200)) {
            {
            SprExtractor_saveBytes(seg, dataOff, size, File_new2(sprDir, J2C_concat(name, ".webp")));
            }
        }
        }
    }
    for (int32_t i = 0; (i < J2CList_size(pendingBinSegments)); (i++)) {
        {
        int8_t * textBytes = SprExtractor_sprBinExtractor(((int8_t *)(J2CList_get(pendingBinSegments, i))), sprDir);
        File * outFile = File_new2(sprDir, J2C_concat(((const char *)(J2CList_get(pendingBinNames, i))), ".bin.txt"));
        SprExtractor_saveBytes(textBytes, 0, J2C_ALEN(textBytes), outFile);
        }
    }
}

/* parcial: 1 TODO */
void SprExtractor_processZipAsSpr(const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    File * sprDir = File_new2(outDir, J2C_concat(index, ".spr"));
    if ((!File_exists(sprDir))) {
        File_mkdirs(sprDir);
    }
    int8_t * seg = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, seg, 0, dataSize, sizeof(*(seg)));
    J2CList * pendingBin = J2CList_new();
    J2CList * pendingNames = J2CList_new();
    ZipInputStream * zis = ZipInputStream_new(ByteArrayInputStream_new(seg));
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ZipEntry * volatile entry;
            while (((entry = ZipInputStream_getNextEntry(zis)) != NULL)) {
                {
                if (ZipEntry_isDirectory(entry)) {
                    continue;
                }
                ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
                int8_t * buffer = J2C_NEWARR(int8_t, 4096);
                int32_t volatile len;
                while (((len = InputStream_readArray(((InputStream *)(zis)), buffer)) > 0)) {
                    ByteArrayOutputStream_write(baos, buffer, 0, len);
                }
                int8_t * fileBytes = ByteArrayOutputStream_toByteArray(baos);
                const char * name = File_getName(File_new(ZipEntry_getName(entry)));
                const char * ext = PacExtractor_getFileExtension(name);
                const char * fileIdx = Str_replaceFirst(name, J2C_concat(J2C_concat("\\.", ext), "$"), "");
                if (Str_eq(ext, "bin")) {
                    {
                    J2CList_add(pendingBin, (void *)(fileBytes));
                    J2CList_add(pendingNames, (void *)(J2C_strkeep(fileIdx)));
                    }
                } else {
                    {
                    PacExtractor_save(sprDir, J2C_concat(J2C_concat(fileIdx, "."), ext), fileBytes, 0, J2C_ALEN(fileBytes));
                    }
                }
                ZipInputStream_closeEntry(zis);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                ZipInputStream_close(zis);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            ZipInputStream_close(zis);
        }
    }
    for (int32_t i = 0; (i < J2CList_size(pendingBin)); (i++)) {
        {
        int8_t * textBytes = SprExtractor_sprBinExtractor(((int8_t *)(J2CList_get(pendingBin, i))), sprDir);
        SprExtractor_saveBytes(textBytes, 0, J2C_ALEN(textBytes), File_new2(sprDir, J2C_concat(((const char *)(J2CList_get(pendingNames, i))), ".bin.txt")));
        }
    }
}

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

/* corrigido: Math.hypot/Math.toDegrees trocados por hypot/atan2 da libc (como o Java). */
double * SprExtractor_extractQuadGeometry(int16_t * vt, double prevRot) {
    double p0x = vt[0];
    double p0y = vt[1];
    double p1x = vt[2];
    double p1y = vt[3];
    double p2x = vt[4];
    double p2y = vt[5];
    double p3x = vt[6];
    double p3y = vt[7];
    double * bestResult = NULL;
    double bestScore = Double_MAX_VALUE;
    for (int32_t flipX = 0; (flipX <= 1); (flipX++)) {
        {
        for (int32_t flipY = 0; (flipY <= 1); (flipY++)) {
            {
            double * q = J2C_ARRLIT(double, 8, p0x, p0y, p1x, p1y, p2x, p2y, p3x, p3y);
            if ((flipX == 1)) {
                {
                (q = J2C_ARRLIT(double, 8, q[6], q[7], q[4], q[5], q[2], q[3], q[0], q[1]));
                }
            }
            if ((flipY == 1)) {
                {
                (q = J2C_ARRLIT(double, 8, q[2], q[3], q[0], q[1], q[6], q[7], q[4], q[5]));
                }
            }
            double cx = ((((q[0] + q[2]) + q[4]) + q[6]) / 4.0);
            double cy = ((((q[1] + q[3]) + q[5]) + q[7]) / 4.0);
            double h = hypot(q[2] - q[0], q[3] - q[1]);
            double w = hypot(q[4] - q[2], q[5] - q[3]);
            double baseAngle = atan2(-h / 2.0, -w / 2.0) * (180.0 / M_PI);
            double measuredAngle = atan2(q[1] - cy, q[0] - cx) * (180.0 / M_PI);
            double rot = (measuredAngle - baseAngle);
            (rot = fmod((fmod(rot, 360) + 360), 360));
            double score;
            if (J2C_isNaN(prevRot)) {
                {
                (score = SprExtractor_angleDiff(rot, 0));
                }
            } else {
                {
                (score = SprExtractor_angleDiff(rot, prevRot));
                }
            }
            if ((score < bestScore)) {
                {
                (bestScore = score);
                double x = (cx - (w / 2.0));
                double y = (cy - (h / 2.0));
                (bestResult = J2C_ARRLIT(double, 7, x, y, w, h, rot, flipX, flipY));
                }
            }
            }
        }
        }
    }
    return bestResult;
}

/* completo: 0 TODO */
void SprExtractor_writeCompressedLayer(SprWriter * w, TickState * * track, int32_t fco, File * sprDir, J2CMap * imageDimsCache) {
    int32_t animIndex = 0;
    int32_t tick = 0;
    while ((tick < fco)) {
        {
        if ((track[tick]->img == (-1))) {
            {
            (tick++);
            continue;
            }
        }
        int32_t animStart = tick;
        int32_t animEnd = tick;
        while (((animEnd < fco) && (track[animEnd]->img != (-1)))) {
            {
            (animEnd++);
            }
        }
        SprWriter_writeLine(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("      $ANIM_", Str_valueOfI((int32_t)((animIndex++)))), ": {$START: "), Str_valueOfI((int32_t)(animStart))), ","));
        SprExtractor_writeCompressedAnim(w, track, animStart, animEnd, sprDir, imageDimsCache);
        SprWriter_writeLine(w, "      },");
        (tick = animEnd);
        }
    }
}

/* completo: 0 TODO */
void SprExtractor_writeCompressedAnim(SprWriter * w, TickState * * track, int32_t animStart, int32_t animEnd, File * sprDir, J2CMap * imageDimsCache) {
    int32_t frIndex = 0;
    int32_t segStart = animStart;
    bool isFirstSegmentOfAnim = true;
    while ((segStart < animEnd)) {
        {
        int32_t img = track[segStart]->img;
        int32_t mode = track[segStart]->mode;
        bool flipX = track[segStart]->flipX;
        bool flipY = track[segStart]->flipY;
        double cropX = track[segStart]->cropX;
        double cropY = track[segStart]->cropY;
        double cropW = track[segStart]->cropW;
        double cropH = track[segStart]->cropH;
        int32_t bestEnd = (segStart + 1);
        int32_t candidateEnd = (segStart + 1);
        while (((((((((((candidateEnd < animEnd) && (track[candidateEnd]->img == img)) && (track[candidateEnd]->mode == mode)) && (track[candidateEnd]->flipX == flipX)) && (track[candidateEnd]->flipY == flipY)) && (track[candidateEnd]->cropX == cropX)) && (track[candidateEnd]->cropY == cropY)) && (track[candidateEnd]->cropW == cropW)) && (track[candidateEnd]->cropH == cropH)) && SprExtractor_fitsWithinTolerance(track, segStart, candidateEnd))) {
            {
            (bestEnd = (candidateEnd + 1));
            (candidateEnd++);
            }
        }
        int32_t segLen = (bestEnd - segStart);
        TickState * first = track[segStart];
        TickState * dest = track[(bestEnd - 1)];
        bool varies = ((segLen > 1) && ((((((((((fabs((first->midX - dest->midX)) > 0.01) || (fabs((first->midY - dest->midY)) > 0.01)) || (fabs((first->midW - dest->midW)) > 0.01)) || (fabs((first->midH - dest->midH)) > 0.01)) || (fabs((first->rot - dest->rot)) > 0.01)) || (fabs((first->cropX - dest->cropX)) > 0.01)) || (fabs((first->cropY - dest->cropY)) > 0.01)) || (fabs((first->cropW - dest->cropW)) > 0.01)) || (fabs((first->cropH - dest->cropH)) > 0.01)) || (first->alpha != dest->alpha)));
        if ((isFirstSegmentOfAnim && varies)) {
            {
            int32_t * firstDims = SprExtractor_getImageDims(first->img, sprDir, imageDimsCache);
            const char * firstCropOut = SprExtractor_formatCropOrAuto(first->cropX, first->cropY, first->cropW, first->cropH, firstDims);
            const char * firstMidOut = SprExtractor_formatMidOrAuto(first->midX, first->midY, first->midW, first->midH, first->cropW, first->cropH);
            SprWriter_writeLine(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $FR_", Str_valueOfI((int32_t)((frIndex++)))), ":{"), "$TIME: 1, $IMG: "), Str_valueOfI((int32_t)(first->img))), ","), "$CROP:["), firstCropOut), "],"), "$MID:["), firstMidOut), "],"), "$TRANSITION: not,"), "$RAZ:{$OPACITY: "), Str_valueOfI((int32_t)(first->alpha))), ", $MODE: "), Str_valueOfI((int32_t)(first->mode))), ", $ROT: "), Str_valueOfL((int64_t)(SprExtractor_roundRot(first->rot)))), ", $FLIP:{$X: "), (first->flipX ? "yes" : "not")), ", $Y: "), (first->flipY ? "yes" : "not")), "}},"), "},"));
            int32_t * dims = SprExtractor_getImageDims(dest->img, sprDir, imageDimsCache);
            const char * cropOut = SprExtractor_formatCropOrAuto(dest->cropX, dest->cropY, dest->cropW, dest->cropH, dims);
            const char * midOut = SprExtractor_formatMidOrAuto(dest->midX, dest->midY, dest->midW, dest->midH, dest->cropW, dest->cropH);
            SprWriter_writeLine(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $FR_", Str_valueOfI((int32_t)((frIndex++)))), ":{"), "$TIME: "), Str_valueOfI((int32_t)((segLen - 1)))), ", $IMG: "), Str_valueOfI((int32_t)(dest->img))), ","), "$CROP:["), cropOut), "],"), "$MID:["), midOut), "],"), "$TRANSITION: yes,"), "$RAZ:{$OPACITY: "), Str_valueOfI((int32_t)(dest->alpha))), ", $MODE: "), Str_valueOfI((int32_t)(dest->mode))), ", $ROT: "), Str_valueOfL((int64_t)(SprExtractor_roundRot(dest->rot)))), ", $FLIP:{$X: "), (dest->flipX ? "yes" : "not")), ", $Y: "), (dest->flipY ? "yes" : "not")), "}},"), "},"));
            }
        } else {
            {
            int32_t * dims = SprExtractor_getImageDims(dest->img, sprDir, imageDimsCache);
            const char * cropOut = SprExtractor_formatCropOrAuto(dest->cropX, dest->cropY, dest->cropW, dest->cropH, dims);
            const char * midOut = SprExtractor_formatMidOrAuto(dest->midX, dest->midY, dest->midW, dest->midH, dest->cropW, dest->cropH);
            SprWriter_writeLine(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $FR_", Str_valueOfI((int32_t)((frIndex++)))), ":{"), "$TIME: "), Str_valueOfI((int32_t)(segLen))), ", $IMG: "), Str_valueOfI((int32_t)(dest->img))), ","), "$CROP:["), cropOut), "],"), "$MID:["), midOut), "],"), "$TRANSITION: "), (varies ? "yes" : "not")), ","), "$RAZ:{$OPACITY: "), Str_valueOfI((int32_t)(dest->alpha))), ", $MODE: "), Str_valueOfI((int32_t)(dest->mode))), ", $ROT: "), Str_valueOfL((int64_t)(SprExtractor_roundRot(dest->rot)))), ", $FLIP:{$X: "), (dest->flipX ? "yes" : "not")), ", $Y: "), (dest->flipY ? "yes" : "not")), "}},"), "},"));
            }
        }
        (isFirstSegmentOfAnim = false);
        (segStart = bestEnd);
        }
    }
}

/* completo: 0 TODO */
const char * SprExtractor_formatCropOrAuto(double x, double y, double w, double h, int32_t * fullDims) {
    bool isAuto = (((((fullDims != NULL) && (lround(x) == 0)) && (lround(y) == 0)) && (lround(w) == fullDims[0])) && (lround(h) == fullDims[1]));
    if (isAuto) {
        {
        return "$X:0, $Y:0, $W:-1, $H:-1";
        }
    }
    return J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$X:", Str_valueOfD((double)(lround(x)))), ", $Y:"), Str_valueOfD((double)(lround(y)))), ", $W:"), Str_valueOfD((double)(lround(w)))), ", $H:"), Str_valueOfD((double)(lround(h))));
}

/* completo: 0 TODO */
const char * SprExtractor_formatMidOrAuto(double x, double y, double w, double h, double resolvedCropW, double resolvedCropH) {
    bool isAuto = ((lround(w) == lround(resolvedCropW)) && (lround(h) == lround(resolvedCropH)));
    if (isAuto) {
        {
        return J2C_concat(J2C_concat(J2C_concat(J2C_concat("$X:", Str_valueOfD((double)(lround(x)))), ", $Y:"), Str_valueOfD((double)(lround(y)))), ", $W:-1, $H:-1");
        }
    }
    return J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$X:", Str_valueOfD((double)(lround(x)))), ", $Y:"), Str_valueOfD((double)(lround(y)))), ", $W:"), Str_valueOfD((double)(lround(w)))), ", $H:"), Str_valueOfD((double)(lround(h))));
}

/* completo: 0 TODO */
bool SprExtractor_fitsWithinTolerance(TickState * * track, int32_t segStart, int32_t segEnd) {
    int32_t n = ((segEnd - segStart) + 1);
    if ((n <= 2)) {
        return true;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_PX, Field_MID_X))) {
        return false;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_PX, Field_MID_Y))) {
        return false;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_PX, Field_MID_W))) {
        return false;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_PX, Field_MID_H))) {
        return false;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_ALPHA, Field_ALPHA))) {
        return false;
    }
    if ((!SprExtractor_linearRegressionFits(track, segStart, segEnd, SprExtractor_TOLERANCE_ROT_DEGREES, Field_ROT))) {
        return false;
    }
    return true;
}

/* completo: 0 TODO */
double SprExtractor_fieldValue(TickState * ts, int32_t f) {
    switch (f) {
    case 0:
        return ts->midX;
    case 1:
        return ts->midY;
    case 2:
        return ts->midW;
    case 3:
        return ts->midH;
    case 4:
        return ts->cropX;
    case 5:
        return ts->cropY;
    case 6:
        return ts->cropW;
    case 7:
        return ts->cropH;
    case 8:
        return ts->alpha;
    case 9:
        return ts->rot;
    default:
        return 0;
    }
}

/* completo: 0 TODO */
bool SprExtractor_linearRegressionFits(TickState * * track, int32_t segStart, int32_t segEnd, double tolerance, int32_t field) {
    int32_t n = ((segEnd - segStart) + 1);
    double meanT = ((n - 1) / 2.0);
    double sumTY = 0;
    double sumT2 = 0;
    double meanY = 0;
    for (int32_t i = 0; (i < n); (i++)) {
        {
        double y = SprExtractor_fieldValue(track[(segStart + i)], field);
        (meanY += y);
        }
    }
    (meanY /= n);
    for (int32_t i = 0; (i < n); (i++)) {
        {
        double t = (i - meanT);
        double y = (SprExtractor_fieldValue(track[(segStart + i)], field) - meanY);
        (sumTY += (t * y));
        (sumT2 += (t * t));
        }
    }
    double slope = ((sumT2 == 0) ? 0 : (sumTY / sumT2));
    double intercept = (meanY - (slope * meanT));
    for (int32_t i = 0; (i < n); (i++)) {
        {
        double predicted = ((slope * i) + intercept);
        double real = SprExtractor_fieldValue(track[(segStart + i)], field);
        if ((fabs((real - predicted)) > tolerance)) {
            {
            return false;
            }
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
double SprExtractor_angleDiff(double a, double b) {
    double diff = fmod(fabs((a - b)), 360);
    return ((diff > 180) ? (360 - diff) : diff);
}

/* completo: 0 TODO */
int64_t SprExtractor_roundRot(double rotDegrees) {
    return lround(rotDegrees);
}

/* completo: 0 TODO */
int32_t * SprExtractor_getImageDims(int32_t imgIndex, File * sprDir, J2CMap * cache) {
    if ((imgIndex < 0)) {
        return NULL;
    }
    if (J2CMap_has(cache, ((const void *)&(int32_t){(int32_t)(imgIndex)}))) {
        return ((int32_t *)(J2CMap_get(cache, ((const void *)&(int32_t){(int32_t)(imgIndex)}))));
    }
    const char * idx = SprExtractor_idx3(imgIndex);
    int32_t * dims = NULL;
    File * png = File_new2(sprDir, J2C_concat(idx, ".png"));
    if (File_exists(png)) {
        {
        (dims = SprExtractor_readPngDims(png));
        }
    } else {
        {
        File * webp = File_new2(sprDir, J2C_concat(idx, ".webp"));
        if (File_exists(webp)) {
            {
            (dims = SprExtractor_readWebpDims(webp));
            }
        }
        }
    }
    J2CMap_putK(cache, ((const void *)(J2C_box(imgIndex))), (void *)((void *)(dims)), J2C_K_INT);
    return dims;
}

/* completo: 0 TODO */
int32_t * SprExtractor_readPngDims(File * f) {
    int8_t * header = J2C_NEWARR(int8_t, 24);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * in = FileInputStream_new(f);
            int32_t read = InputStream_readArray(((InputStream *)(in)), header);
            if ((read < 24)) {
                int32_t * j2c_return_2 = NULL;
                FileInputStream_close(in);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            FileInputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    int32_t width = (((((header[16] & 0xFF) << 24) | ((header[17] & 0xFF) << 16)) | ((header[18] & 0xFF) << 8)) | (header[19] & 0xFF));
    int32_t height = (((((header[20] & 0xFF) << 24) | ((header[21] & 0xFF) << 16)) | ((header[22] & 0xFF) << 8)) | (header[23] & 0xFF));
    return J2C_ARRLIT(int32_t, 2, width, height);
}

/* parcial: 4 TODO */
int32_t * SprExtractor_readWebpDims(File * f) {
    BitmapFactory_Options * opts = Options_new();
    (opts->inJustDecodeBounds = true);
    J2C_TODO("metodo de objeto sem tipo", "decodeFile");
    if (((opts->outWidth <= 0) || (opts->outHeight <= 0))) {
        return NULL;
    }
    return J2C_ARRLIT(int32_t, 2, opts->outWidth, opts->outHeight);
}

/* completo: 0 TODO */
int8_t * SprExtractor_readFullFileBytes(File * f) {
    int8_t * b = J2C_NEWARR(int8_t, ((int32_t)(File_length(f))));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = {  };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 0);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * in = FileInputStream_new(f);
            InputStream_readArray(((InputStream *)(in)), b);
            FileInputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
        }
    }
    return b;
}

/* completo: 0 TODO */
int16_t SprExtractor_readShortLE(int8_t * a, int32_t p) {
    return ((int16_t)(((a[p] & 0xFF) | ((a[(p + 1)] & 0xFF) << 8))));
}

/* completo: 0 TODO */
int32_t SprExtractor_readIntLE(int8_t * a, int32_t p) {
    return ((((a[p] & 0xFF) | ((a[(p + 1)] & 0xFF) << 8)) | ((a[(p + 2)] & 0xFF) << 16)) | ((a[(p + 3)] & 0xFF) << 24));
}

/* completo: 0 TODO */
int32_t SprExtractor_readIntBE(int8_t * a, int32_t p) {
    return (((((a[p] & 0xFF) << 24) | ((a[(p + 1)] & 0xFF) << 16)) | ((a[(p + 2)] & 0xFF) << 8)) | (a[(p + 3)] & 0xFF));
}

/* completo: 0 TODO */
int8_t * SprExtractor_slice(int8_t * src, int32_t pos, int32_t len) {
    int8_t * out = J2C_NEWARR(int8_t, len);
    J2C_arraycopy(src, pos, out, 0, len, sizeof(*(out)));
    return out;
}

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

/* completo: 0 TODO */
const char * SprExtractor_idx3(int32_t i) {
    return J2C_concat(((i < 10) ? "00" : ((i < 100) ? "0" : "")), Str_valueOfI((int32_t)(i)));
}

void SprExtractor__clinit(void) {
    SprExtractor_TOLERANCE_PX = 1.5;
    SprExtractor_TOLERANCE_ALPHA = 2.0;
    SprExtractor_TOLERANCE_ROT_DEGREES = 1.0;
}

