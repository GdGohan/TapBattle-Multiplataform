/* j2c v4: SprBuilder */
#include "j2c_all.h"

Pattern * SprBuilder_PSZ_P;
Pattern * SprBuilder_PCO_P;
Pattern * SprBuilder_SSZ_P;
Pattern * SprBuilder_SCO_P;
Pattern * SprBuilder_FCO_P;
Pattern * SprBuilder_LP_P;
Pattern * SprBuilder_TP_P;
Pattern * SprBuilder_START_P;
Pattern * SprBuilder_TIME_P;
Pattern * SprBuilder_IMG_P;
Pattern * SprBuilder_TRANSITION_P;
Pattern * SprBuilder_OPACITY_P;
Pattern * SprBuilder_MODE_P;
Pattern * SprBuilder_ROT_P;
Pattern * SprBuilder_FLIP_P;
Pattern * SprBuilder_FIELD_FLIP_X_P;
Pattern * SprBuilder_FIELD_FLIP_Y_P;
Pattern * SprBuilder_CROP_P;
Pattern * SprBuilder_MID_P;
Pattern * SprBuilder_FIELD_X_P;
Pattern * SprBuilder_FIELD_Y_P;
Pattern * SprBuilder_FIELD_W_P;
Pattern * SprBuilder_FIELD_H_P;
double SprBuilder_EASE_PARAM_NOT;
void SprBuilder___init(SprBuilder *self) {
    if (!self) return;
}

SprBuilder *SprBuilder_new(void) {
    SprBuilder *self = (SprBuilder *)J2C_OBJECT_CALLOC(1, sizeof(SprBuilder));
    if (!self) return NULL;
    self->__cls = SprBuilder_CLSID;
    SprBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
void SprBuilder_build__0(File * sprDir) {
    SprBuilder_build__1(sprDir, NULL);
}

/* completo: 0 TODO */
void SprBuilder_build__1(File * sprDir, ErrorReporter * reporter) {
    if (((sprDir == NULL) || (!File_isDirectory(sprDir)))) {
        return;
    }
    File * * files = File_listFilesFiltered(sprDir, SprBuilder_anon1_new());
    if (((files == NULL) || (J2C_ALEN(files) == 0))) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)SprBuilder_anon2_compare, (void *)SprBuilder_anon2_new(), J2C_K_STR);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        int8_t * compiled = SprBuilder_buildBinFromText__1(f, sprDir, reporter);
        File * outFile = File_new2(sprDir, SprBuilder_stripTxtExtension(File_getName(f)));
        SprBuilder_writeFile(outFile, compiled);
        }
    }
}

/* completo: 0 TODO */
const char * SprBuilder_stripTxtExtension(const char * name) {
    int32_t idx = Str_lastIndexOf(Str_toLower(name), ".txt");
    return ((idx > 0) ? Str_sub2(name, 0, idx) : name);
}

/* completo: 0 TODO */
void SprBuilder_writeFile(File * target, int8_t * data) {
    FileOutputStream * out = FileOutputStream_new(target);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(((OutputStream *)(out)), data);
    FileOutputStream_close(out);
}

/* parcial: 1 TODO */
int8_t * SprBuilder_buildBinFromText__0(InputStream * in) {
    ByteArrayOutputStream * bo = ByteArrayOutputStream_new();
    int8_t * buf = J2C_NEWARR(int8_t, (64 * 1024));
    int32_t volatile n;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            while (((n = InputStream_readArray(in, buf)) != (-1))) {
                ByteArrayOutputStream_write(bo, buf, 0, n);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                InputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            InputStream_close(in);
        }
    }
    return SprBuilder_buildBinFromText__2(J2C_TODO("new de classe externa", "String"), "(zip)", NULL, NULL);
}

/* completo: 0 TODO */
int8_t * SprBuilder_buildBinFromText__1(File * txtFile, File * sprDir, ErrorReporter * reporter) {
    return SprBuilder_buildBinFromText__2(SprBuilder_readFileUtf8(txtFile), File_getName(txtFile), sprDir, reporter);
}

/* completo: 0 TODO */
int8_t * SprBuilder_buildBinFromText__2(const char * fullText, const char * fileName, File * sprDir, ErrorReporter * reporter) {
    ErrCtx * ctx = ErrCtx_new(reporter, fileName);
    J2CList * movieBlocks = SprBuilder_splitTopLevelBlocks(fullText, "$MOVIE_");
    ByteArrayOutputStream * moviesData = ByteArrayOutputStream_new();
    J2CList * offsets = J2CList_new();
    J2CList * sizes = J2CList_new();
    J2CMap * imageDimsCache = J2CMap_new();
    int32_t movieIdx = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(movieBlocks); j2c_iNone++) {
        const char * movieBlock = (const char *)J2CList_get(movieBlocks, j2c_iNone);
        {
        (ctx->movieIndex = movieIdx);
        ByteArrayOutputStream * movieOut = ByteArrayOutputStream_new();
        const char * infoBlock = SprBuilder_extractBraceBlock(movieBlock, "$INFO");
        int32_t psz = SprBuilder_extractIntChecked(infoBlock, SprBuilder_PSZ_P, "$PSZ", ctx, 0, 65535);
        int32_t pco = SprBuilder_extractIntChecked(infoBlock, SprBuilder_PCO_P, "$PCO", ctx, 0, 255);
        int32_t fco = SprBuilder_extractIntChecked(infoBlock, SprBuilder_FCO_P, "$FCO", ctx, 0, 65535);
        SprBuilder_writeShortLE(movieOut, psz);
        SprBuilder_writeShortLE(movieOut, pco);
        SprBuilder_writeShortLE(movieOut, SprBuilder_extractIntChecked(infoBlock, SprBuilder_SSZ_P, "$SSZ", ctx, 0, 65535));
        SprBuilder_writeShortLE(movieOut, SprBuilder_extractIntChecked(infoBlock, SprBuilder_SCO_P, "$SCO", ctx, 0, 65535));
        SprBuilder_writeShortLE(movieOut, fco);
        SprBuilder_writeShortLE(movieOut, SprBuilder_extractIntChecked(infoBlock, SprBuilder_LP_P, "$LP", ctx, 0, 65535));
        SprBuilder_writeIntLE(movieOut, SprBuilder_extractIntChecked(infoBlock, SprBuilder_TP_P, "$TP", ctx, Integer_MIN_VALUE, Integer_MAX_VALUE));
        J2CList * layerBlocks = SprBuilder_splitTopLevelBlocks(movieBlock, "$LAYER_");
        if ((J2CList_size(layerBlocks) > pco)) {
            {
            ErrCtx_report(ctx, "$LAYER_N", J2C_concat(J2C_concat(J2C_concat(J2C_concat("há ", Str_valueOfI((int32_t)(J2CList_size(layerBlocks)))), " bloco(s) $LAYER_N no texto, mas $PCO declara "), Str_valueOfI((int32_t)(pco))), " — os blocos excedentes serão ignorados"));
            }
        }
        int32_t * * imgG = J2C_NEWARR2(int32_t *, pco, fco);
        double * * midXG = J2C_NEWARR2(double *, pco, fco);
        double * * midYG = J2C_NEWARR2(double *, pco, fco);
        double * * midWG = J2C_NEWARR2(double *, pco, fco);
        double * * midHG = J2C_NEWARR2(double *, pco, fco);
        double * * rotG = J2C_NEWARR2(double *, pco, fco);
        bool * * flipXG = J2C_NEWARR2(bool *, pco, fco);
        bool * * flipYG = J2C_NEWARR2(bool *, pco, fco);
        double * * cropXG = J2C_NEWARR2(double *, pco, fco);
        double * * cropYG = J2C_NEWARR2(double *, pco, fco);
        double * * cropWG = J2C_NEWARR2(double *, pco, fco);
        double * * cropHG = J2C_NEWARR2(double *, pco, fco);
        int32_t * * alphaG = J2C_NEWARR2(int32_t *, pco, fco);
        int32_t * * modeG = J2C_NEWARR2(int32_t *, pco, fco);
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(imgG); j2c_iNone++) {
            int32_t * row = imgG[j2c_iNone];
            ({ __typeof__(row) j2c_fa = (row); __typeof__(*j2c_fa) j2c_fv = ((-1)); if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (0), (J2C_ALEN(j2c_fa)), &j2c_fv); });
        }
        for (int32_t layerIdx = 0; ((layerIdx < J2CList_size(layerBlocks)) && (layerIdx < pco)); (layerIdx++)) {
            {
            (ctx->layerIndex = layerIdx);
            LayerBlock * layer = SprBuilder_parseLayerBlock(((const char *)(J2CList_get(layerBlocks, layerIdx))), ctx);
            SprBuilder_expandLayerIntoTicks(layer, fco, sprDir, imageDimsCache, imgG[layerIdx], midXG[layerIdx], midYG[layerIdx], midWG[layerIdx], midHG[layerIdx], rotG[layerIdx], flipXG[layerIdx], flipYG[layerIdx], cropXG[layerIdx], cropYG[layerIdx], cropWG[layerIdx], cropHG[layerIdx], alphaG[layerIdx], modeG[layerIdx], ctx);
            }
        }
        (ctx->layerIndex = NULL);
        for (int32_t tick = 0; (tick < fco); (tick++)) {
            {
            for (int32_t layerIdx = 0; (layerIdx < pco); (layerIdx++)) {
                {
                int32_t start = ByteArrayOutputStream_size(movieOut);
                int32_t img = imgG[layerIdx][tick];
                SprBuilder_writeShortLE(movieOut, img);
                if ((img != (-1))) {
                    {
                    SprBuilder_writeQuadFlippedAndRotated(movieOut, midXG[layerIdx][tick], midYG[layerIdx][tick], midWG[layerIdx][tick], midHG[layerIdx][tick], rotG[layerIdx][tick], flipXG[layerIdx][tick], flipYG[layerIdx][tick]);
                    SprBuilder_writeQuadFromRect(movieOut, cropXG[layerIdx][tick], cropYG[layerIdx][tick], cropWG[layerIdx][tick], cropHG[layerIdx][tick]);
                    ByteArrayOutputStream_writeArray(movieOut, (alphaG[layerIdx][tick] & 0xFF));
                    ByteArrayOutputStream_writeArray(movieOut, (modeG[layerIdx][tick] & 0xFF));
                    }
                }
                while (((ByteArrayOutputStream_size(movieOut) - start) < psz)) {
                    {
                    ByteArrayOutputStream_writeArray(movieOut, 0);
                    }
                }
                }
            }
            }
        }
        int8_t * movieBytes = ByteArrayOutputStream_toByteArray(movieOut);
        J2CList_add(offsets, J2C_box(ByteArrayOutputStream_size(moviesData)));
        J2CList_add(sizes, J2C_box(J2C_ALEN(movieBytes)));
        ByteArrayOutputStream_writeArray(moviesData, movieBytes);
        (movieIdx++);
        }
    }
    return SprBuilder_finalizeBin(J2CList_size(movieBlocks), offsets, sizes, moviesData);
}

/* completo: 0 TODO */
LayerBlock * SprBuilder_parseLayerBlock(const char * layerText, ErrCtx * ctx) {
    LayerBlock * layer = LayerBlock_new();
    J2CList * animBlocks = SprBuilder_splitTopLevelBlocks(layerText, "$ANIM_");
    int32_t animIdx = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(animBlocks); j2c_iNone++) {
        const char * animText = (const char *)J2CList_get(animBlocks, j2c_iNone);
        {
        (ctx->animIndex = animIdx);
        AnimBlock * anim = AnimBlock_new();
        (anim->sourceIndex = animIdx);
        (anim->start = SprBuilder_extractIntChecked(animText, SprBuilder_START_P, "$START", ctx, 0, Integer_MAX_VALUE));
        J2CList * frBlocks = SprBuilder_splitTopLevelBlocks(animText, "$FR_");
        int32_t frIdx = 0;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(frBlocks); j2c_iNone++) {
            const char * frText = (const char *)J2CList_get(frBlocks, j2c_iNone);
            {
            (ctx->frIndex = frIdx);
            RawFr * rawFr = SprBuilder_parseRawFr(frText, ctx);
            (rawFr->sourceIndex = frIdx);
            J2CList_add(anim->frames, (void *)(rawFr));
            (frIdx++);
            }
        }
        (ctx->frIndex = NULL);
        J2CList_add(layer->anims, (void *)(anim));
        (animIdx++);
        }
    }
    (ctx->animIndex = NULL);
    J2CList_sortCmp(layer->anims, (J2CCmpFn)SprBuilder_anon3_compare, (void *)SprBuilder_anon3_new(), J2C_K_PTR);
    return layer;
}

/* completo: 0 TODO */
RawFr * SprBuilder_parseRawFr(const char * frText, ErrCtx * ctx) {
    RawFr * fr = RawFr_new();
    int32_t rawTime = SprBuilder_extractIntChecked(frText, SprBuilder_TIME_P, "$TIME", ctx, 0, Integer_MAX_VALUE);
    (fr->time = J2C_maxI(1, rawTime));
    (fr->img = SprBuilder_extractIntChecked(frText, SprBuilder_IMG_P, "$IMG", ctx, Integer_MIN_VALUE, Integer_MAX_VALUE));
    double * crop = SprBuilder_extractRect(frText, SprBuilder_CROP_P, "$CROP", ctx);
    (fr->cropX = crop[0]);
    (fr->cropY = crop[1]);
    (fr->cropW = crop[2]);
    (fr->cropH = crop[3]);
    double * mid = SprBuilder_extractRect(frText, SprBuilder_MID_P, "$MID", ctx);
    (fr->midX = mid[0]);
    (fr->midY = mid[1]);
    (fr->midW = mid[2]);
    (fr->midH = mid[3]);
    (fr->easeParam = SprBuilder_parseTransition(frText, ctx));
    (fr->opacity = SprBuilder_extractIntChecked(frText, SprBuilder_OPACITY_P, "$OPACITY", ctx, 0, 255));
    (fr->mode = SprBuilder_extractIntChecked(frText, SprBuilder_MODE_P, "$MODE", ctx, 0, 255));
    (fr->rot = SprBuilder_extractDouble(frText, SprBuilder_ROT_P));
    Matcher * flipMatch = Pattern_matcher(SprBuilder_FLIP_P, frText);
    if (Matcher_find(flipMatch)) {
        {
        const char * flipInner = Matcher_group(flipMatch, 1);
        (fr->flipX = SprBuilder_parseYesNo(flipInner, SprBuilder_FIELD_FLIP_X_P));
        (fr->flipY = SprBuilder_parseYesNo(flipInner, SprBuilder_FIELD_FLIP_Y_P));
        }
    }
    return fr;
}

/* completo: 0 TODO */
bool SprBuilder_parseYesNo(const char * text, Pattern * p) {
    Matcher * m = Pattern_matcher(p, text);
    if ((!Matcher_find(m))) {
        return false;
    }
    const char * v = Str_toLower(Matcher_group(m, 1));
    return (Str_eq(v, "yes") || Str_eq(v, "1"));
}

/* completo: 0 TODO */
double SprBuilder_parseTransition(const char * text, ErrCtx * ctx) {
    Matcher * m = Pattern_matcher(SprBuilder_TRANSITION_P, text);
    if ((!Matcher_find(m))) {
        return SprBuilder_EASE_PARAM_NOT;
    }
    const char * v = Str_toLower(Matcher_group(m, 1));
    if (Str_eq(v, "yes")) {
        return 0.0;
    }
    if (Str_eq(v, "not")) {
        return SprBuilder_EASE_PARAM_NOT;
    }
    double val = ((double)(J2C_parseDouble((const char *)(v))));
    if (((ctx != NULL) && ((val < 0.0) || (val > 1.0)))) {
        {
        ErrCtx_report(ctx, "$TRANSITION", J2C_concat(J2C_concat(J2C_concat("$TRANSITION = ", Str_valueOfD((double)(val))), " está fora do range esperado [0.0..1.0] "), "— valores fora desse intervalo produzem interpolação incorreta (ver effectiveProgress)"));
        }
    }
    return val;
}

/* completo: 0 TODO */
ResolvedFr * SprBuilder_resolveFrKeyframe(RawFr * raw, File * sprDir, J2CMap * imageDimsCache, ErrCtx * ctx) {
    ResolvedFr * out = ResolvedFr_new();
    (out->img = raw->img);
    (out->opacity = raw->opacity);
    (out->mode = raw->mode);
    (out->rot = raw->rot);
    (out->flipX = raw->flipX);
    (out->flipY = raw->flipY);
    int32_t * dims = SprBuilder_getImageDims(raw->img, sprDir, imageDimsCache);
    bool cropIsAuto = ((raw->cropW < 0) && (raw->cropH < 0));
    if (cropIsAuto) {
        {
        (out->cropX = 0);
        (out->cropY = 0);
        (out->cropW = ((dims != NULL) ? dims[0] : 0));
        (out->cropH = ((dims != NULL) ? dims[1] : 0));
        if ((((dims == NULL) && (raw->img >= 0)) && (ctx != NULL))) {
            {
            ErrCtx_report(ctx, "$IMG", J2C_concat(J2C_concat(J2C_concat(J2C_concat("$IMG:", Str_valueOfI((int32_t)(raw->img))), " referenciado com $CROP automático, mas nenhuma imagem "), SprBuilder_idx3(raw->img)), ".png/.webp foi encontrada na pasta — $CROP ficará 0x0"));
            }
        }
        }
    } else {
        {
        (out->cropX = raw->cropX);
        (out->cropY = raw->cropY);
        (out->cropW = raw->cropW);
        (out->cropH = raw->cropH);
        }
    }
    bool midIsAuto = ((raw->midW < 0) && (raw->midH < 0));
    (out->midX = raw->midX);
    (out->midY = raw->midY);
    if (midIsAuto) {
        {
        (out->midW = out->cropW);
        (out->midH = out->cropH);
        }
    } else {
        {
        (out->midW = raw->midW);
        (out->midH = raw->midH);
        }
    }
    return out;
}

/* completo: 0 TODO */
void SprBuilder_expandLayerIntoTicks(LayerBlock * layer, int32_t fco, File * sprDir, J2CMap * imageDimsCache, int32_t * imgOut, double * midXOut, double * midYOut, double * midWOut, double * midHOut, double * rotOut, bool * flipXOut, bool * flipYOut, double * cropXOut, double * cropYOut, double * cropWOut, double * cropHOut, int32_t * alphaOut, int32_t * modeOut, ErrCtx * ctx) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(layer->anims); j2c_iNone++) {
        AnimBlock * anim = (AnimBlock *)J2CList_get(layer->anims, j2c_iNone);
        {
        (ctx->animIndex = anim->sourceIndex);
        int32_t tick = anim->start;
        ResolvedFr * prev = NULL;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(anim->frames); j2c_iNone++) {
            RawFr * rawFr = (RawFr *)J2CList_get(anim->frames, j2c_iNone);
            {
            (ctx->frIndex = rawFr->sourceIndex);
            ResolvedFr * fr = SprBuilder_resolveFrKeyframe(rawFr, sprDir, imageDimsCache, ctx);
            if (((prev == NULL) || (rawFr->easeParam == SprBuilder_EASE_PARAM_NOT))) {
                {
                for (int32_t t = 0; ((t < rawFr->time) && (tick < fco)); (t++), (tick++)) {
                    {
                    SprBuilder_writeTick(tick, fr->img, fr->midX, fr->midY, fr->midW, fr->midH, fr->rot, fr->flipX, fr->flipY, fr->cropX, fr->cropY, fr->cropW, fr->cropH, fr->opacity, fr->mode, imgOut, midXOut, midYOut, midWOut, midHOut, rotOut, flipXOut, flipYOut, cropXOut, cropYOut, cropWOut, cropHOut, alphaOut, modeOut);
                    }
                }
                }
            } else {
                {
                for (int32_t t = 0; ((t < rawFr->time) && (tick < fco)); (t++), (tick++)) {
                    {
                    double rawProgress = (((double)((t + 1))) / ((double)(rawFr->time)));
                    double progress = SprBuilder_effectiveProgress(rawProgress, rawFr->easeParam);
                    double midX = SprBuilder_lerp(prev->midX, fr->midX, progress);
                    double midY = SprBuilder_lerp(prev->midY, fr->midY, progress);
                    double midW = SprBuilder_lerp(prev->midW, fr->midW, progress);
                    double midH = SprBuilder_lerp(prev->midH, fr->midH, progress);
                    double rot = SprBuilder_lerp(prev->rot, fr->rot, progress);
                    int32_t alpha = ((int32_t)(lround(SprBuilder_lerp(prev->opacity, fr->opacity, progress))));
                    SprBuilder_writeTick(tick, fr->img, midX, midY, midW, midH, rot, fr->flipX, fr->flipY, fr->cropX, fr->cropY, fr->cropW, fr->cropH, alpha, fr->mode, imgOut, midXOut, midYOut, midWOut, midHOut, rotOut, flipXOut, flipYOut, cropXOut, cropYOut, cropWOut, cropHOut, alphaOut, modeOut);
                    }
                }
                }
            }
            (prev = fr);
            }
        }
        }
    }
    (ctx->animIndex = NULL);
    (ctx->frIndex = NULL);
}

/* completo: 0 TODO */
double SprBuilder_effectiveProgress(double rawProgress, double easeParam) {
    if ((rawProgress <= easeParam)) {
        return 0.0;
    }
    if ((easeParam >= 1.0)) {
        return 0.0;
    }
    return ((rawProgress - easeParam) / (1.0 - easeParam));
}

/* completo: 0 TODO */
void SprBuilder_writeTick(int32_t tick, int32_t img, double midX, double midY, double midW, double midH, double rot, bool flipX, bool flipY, double cropX, double cropY, double cropW, double cropH, int32_t alpha, int32_t mode, int32_t * imgOut, double * midXOut, double * midYOut, double * midWOut, double * midHOut, double * rotOut, bool * flipXOut, bool * flipYOut, double * cropXOut, double * cropYOut, double * cropWOut, double * cropHOut, int32_t * alphaOut, int32_t * modeOut) {
    (imgOut[tick] = img);
    (midXOut[tick] = midX);
    (midYOut[tick] = midY);
    (midWOut[tick] = midW);
    (midHOut[tick] = midH);
    (rotOut[tick] = rot);
    (flipXOut[tick] = flipX);
    (flipYOut[tick] = flipY);
    (cropXOut[tick] = cropX);
    (cropYOut[tick] = cropY);
    (cropWOut[tick] = cropW);
    (cropHOut[tick] = cropH);
    (alphaOut[tick] = alpha);
    (modeOut[tick] = mode);
}

/* completo: 0 TODO */
double SprBuilder_lerp(double a, double b, double t) {
    return (a + ((b - a) * t));
}

/* completo: 0 TODO */
int32_t * SprBuilder_getImageDims(int32_t imgIndex, File * sprDir, J2CMap * cache) {
    if ((imgIndex < 0)) {
        return NULL;
    }
    if (J2CMap_has(cache, ((const void *)&(int32_t){(int32_t)(imgIndex)}))) {
        return ((int32_t *)(J2CMap_get(cache, ((const void *)&(int32_t){(int32_t)(imgIndex)}))));
    }
    const char * idx = SprBuilder_idx3(imgIndex);
    int32_t * dims = NULL;
    File * png = File_new2(sprDir, J2C_concat(idx, ".png"));
    if (File_exists(png)) {
        {
        (dims = SprBuilder_readPngDims(png));
        }
    } else {
        {
        File * webp = File_new2(sprDir, J2C_concat(idx, ".webp"));
        if (File_exists(webp)) {
            {
            (dims = SprBuilder_readWebpDims(webp));
            }
        }
        }
    }
    J2CMap_putK(cache, ((const void *)(J2C_box(imgIndex))), (void *)((void *)(dims)), J2C_K_INT);
    return dims;
}

/* completo: 0 TODO */
int32_t * SprBuilder_readPngDims(File * f) {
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
int32_t * SprBuilder_readWebpDims(File * f) {
    BitmapFactory_Options * opts = Options_new();
    (opts->inJustDecodeBounds = true);
    J2C_TODO("metodo de objeto sem tipo", "decodeFile");
    if (((opts->outWidth <= 0) || (opts->outHeight <= 0))) {
        return NULL;
    }
    return J2C_ARRLIT(int32_t, 2, opts->outWidth, opts->outHeight);
}

/* completo: 0 TODO */
J2CList * SprBuilder_splitTopLevelBlocks(const char * text, const char * prefix) {
    J2CList * result = J2CList_new();
    int32_t searchFrom = 0;
    while (true) {
        {
        int32_t prefixPos = Str_indexOfFrom(text, prefix, searchFrom);
        if ((prefixPos < 0)) {
            break;
        }
        int32_t bracePos = Str_indexOfCharFrom(text, '{', prefixPos);
        if ((bracePos < 0)) {
            break;
        }
        int32_t endPos = SprBuilder_findMatchingBrace(text, bracePos);
        if ((endPos < 0)) {
            break;
        }
        J2CList_add(result, (void *)(J2C_strkeep(Str_sub2(text, (bracePos + 1), endPos))));
        (searchFrom = (endPos + 1));
        }
    }
    return result;
}

/* completo: 0 TODO */
const char * SprBuilder_extractBraceBlock(const char * text, const char * name) {
    int32_t pos = Str_indexOf(text, name);
    if ((pos < 0)) {
        return "";
    }
    int32_t bracePos = Str_indexOfCharFrom(text, '{', pos);
    if ((bracePos < 0)) {
        return "";
    }
    int32_t endPos = SprBuilder_findMatchingBrace(text, bracePos);
    if ((endPos < 0)) {
        return "";
    }
    return Str_sub2(text, (bracePos + 1), endPos);
}

/* completo: 0 TODO */
int32_t SprBuilder_findMatchingBrace(const char * text, int32_t openPos) {
    int32_t depth = 0;
    for (int32_t i = openPos; (i < Str_len(text)); (i++)) {
        {
        uint16_t c = Str_charAt(text, i);
        if ((c == '{')) {
            (depth++);
        } else if ((c == '}')) {
            {
            (depth--);
            if ((depth == 0)) {
                return i;
            }
            }
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
double * SprBuilder_extractRect(const char * text, Pattern * outerPattern, const char * fieldTag, ErrCtx * ctx) {
    Matcher * m = Pattern_matcher(outerPattern, text);
    if ((!Matcher_find(m))) {
        return J2C_ARRLIT(double, 4, 0, 0, 0, 0);
    }
    const char * inner = Matcher_group(m, 1);
    if ((((Str_contains(inner, "$X") || Str_contains(inner, "$Y")) || Str_contains(inner, "$W")) || Str_contains(inner, "$H"))) {
        {
        double x = SprBuilder_extractIntChecked(inner, SprBuilder_FIELD_X_P, J2C_concat(fieldTag, ".$X"), ctx, Integer_MIN_VALUE, Integer_MAX_VALUE);
        double y = SprBuilder_extractIntChecked(inner, SprBuilder_FIELD_Y_P, J2C_concat(fieldTag, ".$Y"), ctx, Integer_MIN_VALUE, Integer_MAX_VALUE);
        double w = SprBuilder_extractIntChecked(inner, SprBuilder_FIELD_W_P, J2C_concat(fieldTag, ".$W"), ctx, Integer_MIN_VALUE, Integer_MAX_VALUE);
        double h = SprBuilder_extractIntChecked(inner, SprBuilder_FIELD_H_P, J2C_concat(fieldTag, ".$H"), ctx, Integer_MIN_VALUE, Integer_MAX_VALUE);
        return J2C_ARRLIT(double, 4, x, y, w, h);
        }
    }
    const char * * parts = Str_split(inner, ",");
    if ((J2C_ALEN(parts) == 4)) {
        {
        return J2C_ARRLIT(double, 4, SprBuilder_i(parts[0]), SprBuilder_i(parts[1]), SprBuilder_i(parts[2]), SprBuilder_i(parts[3]));
        }
    }
    if ((ctx != NULL)) {
        {
        ErrCtx_report(ctx, fieldTag, J2C_concat(fieldTag, " não tem 4 valores no formato esperado ($X:/$Y:/$W:/$H: ou 4 números separados por vírgula) — usando 0,0,0,0"));
        }
    }
    return J2C_ARRLIT(double, 4, 0, 0, 0, 0);
}

/* completo: 0 TODO */
void SprBuilder_writeQuadFlippedAndRotated(ByteArrayOutputStream * out, double x, double y, double w, double h, double rotDegrees, bool flipX, bool flipY) {
    double cx = (x + (w / 2.0));
    double cy = (y + (h / 2.0));
    double halfW = (w / 2.0);
    double halfH = (h / 2.0);
    double * * localCorners = J2C_ARRLIT(double *, 4, J2C_ARRLIT(double, 2, (-halfW), (-halfH)), J2C_ARRLIT(double, 2, (-halfW), halfH), J2C_ARRLIT(double, 2, halfW, halfH), J2C_ARRLIT(double, 2, halfW, (-halfH)));
    double rad = ((rotDegrees) * 0.017453292519943295);
    double cosR = cosf(rad);
    double sinR = sinf(rad);
    int32_t * xs = J2C_NEWARR(int32_t, 4);
    int32_t * ys = J2C_NEWARR(int32_t, 4);
    for (int32_t i = 0; (i < 4); (i++)) {
        {
        double localX = localCorners[i][0];
        double localY = localCorners[i][1];
        double rotatedX = ((localX * cosR) - (localY * sinR));
        double rotatedY = ((localX * sinR) + (localY * cosR));
        (xs[i] = ((int32_t)(lround((cx + rotatedX)))));
        (ys[i] = ((int32_t)(lround((cy + rotatedY)))));
        }
    }
    int32_t * order = J2C_ARRLIT(int32_t, 4, 0, 1, 2, 3);
    if (flipX) {
        {
        (order = J2C_ARRLIT(int32_t, 4, order[3], order[2], order[1], order[0]));
        }
    }
    if (flipY) {
        {
        (order = J2C_ARRLIT(int32_t, 4, order[1], order[0], order[3], order[2]));
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(order); j2c_iNone++) {
        int32_t idx = order[j2c_iNone];
        {
        SprBuilder_writeShortLE(out, xs[idx]);
        SprBuilder_writeShortLE(out, ys[idx]);
        }
    }
}

/* completo: 0 TODO */
void SprBuilder_writeQuadFromRect(ByteArrayOutputStream * out, double x, double y, double w, double h) {
    int32_t ix = ((int32_t)(lround(x)));
    int32_t iy = ((int32_t)(lround(y)));
    int32_t iw = ((int32_t)(lround(w)));
    int32_t ih = ((int32_t)(lround(h)));
    SprBuilder_writeShortLE(out, ix);
    SprBuilder_writeShortLE(out, iy);
    SprBuilder_writeShortLE(out, ix);
    SprBuilder_writeShortLE(out, (iy + ih));
    SprBuilder_writeShortLE(out, (ix + iw));
    SprBuilder_writeShortLE(out, (iy + ih));
    SprBuilder_writeShortLE(out, (ix + iw));
    SprBuilder_writeShortLE(out, iy);
}

/* completo: 0 TODO */
int32_t SprBuilder_i(const char * s) {
    return ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(s)), (int32_t)(10))));
}

/* completo: 0 TODO */
int8_t * SprBuilder_finalizeBin(int32_t count, J2CList * offs, J2CList * szs, ByteArrayOutputStream * data) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    SprBuilder_writeShortLE(out, count);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        SprBuilder_writeIntLE(out, J2C_unboxi(J2CList_get(offs, i)));
        SprBuilder_writeIntLE(out, J2C_unboxi(J2CList_get(szs, i)));
        }
    }
    ByteArrayOutputStream_writeArray(out, ByteArrayOutputStream_toByteArray(data));
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
double SprBuilder_extractDouble(const char * src, Pattern * p) {
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? ((double)(J2C_parseDouble((const char *)(Matcher_group(m, 1))))) : 0.0);
}

/* completo: 0 TODO */
int32_t SprBuilder_extractIntChecked(const char * src, Pattern * p, const char * fieldTag, ErrCtx * ctx, int32_t min, int32_t max) {
    Matcher * m = Pattern_matcher(p, src);
    if ((!Matcher_find(m))) {
        return 0;
    }
    int32_t volatile value;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (value = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                if ((ctx != NULL)) {
                    ErrCtx_report(ctx, fieldTag, J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um inteiro, mas recebeu \""), Matcher_group(m, 1)), "\""));
                }
                return 0;
            }
        }
    }
    if (((ctx != NULL) && ((value < min) || (value > max)))) {
        {
        ErrCtx_report(ctx, fieldTag, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(fieldTag, " = "), Str_valueOfI((int32_t)(value))), " está fora do range esperado ["), Str_valueOfI((int32_t)(min))), ".."), Str_valueOfI((int32_t)(max))), "]"));
        }
    }
    return value;
}

/* completo: 0 TODO */
const char * SprBuilder_readFileUtf8(File * f) {
    int8_t * bytes = SprBuilder_readFullFileBytes(f);
    return J2C_strFromBytesCS(bytes, 0, 0x7FFFFFFF, "UTF-8");
}

/* completo: 0 TODO */
int8_t * SprBuilder_readFullFileBytes(File * f) {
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
const char * SprBuilder_idx3(int32_t i) {
    return J2C_concat(((i < 10) ? "00" : ((i < 100) ? "0" : "")), Str_valueOfI((int32_t)(i)));
}

/* completo: 0 TODO */
void SprBuilder_writeShortLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
}

/* completo: 0 TODO */
void SprBuilder_writeIntLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (16)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (24)) & 0xFF));
}

void SprBuilder__clinit(void) {
    SprBuilder_PSZ_P = Pattern_compile("\\$PSZ:\\s*(\\d+)");
    SprBuilder_PCO_P = Pattern_compile("\\$PCO:\\s*(\\d+)");
    SprBuilder_SSZ_P = Pattern_compile("\\$SSZ:\\s*(\\d+)");
    SprBuilder_SCO_P = Pattern_compile("\\$SCO:\\s*(\\d+)");
    SprBuilder_FCO_P = Pattern_compile("\\$FCO:\\s*(\\d+)");
    SprBuilder_LP_P = Pattern_compile("\\$LP:\\s*(\\d+)");
    SprBuilder_TP_P = Pattern_compile("\\$TP:\\s*(\\d+)");
    SprBuilder_START_P = Pattern_compile("\\$START\\s*:\\s*(\\d+)");
    SprBuilder_TIME_P = Pattern_compile("\\$TIME\\s*:\\s*(\\d+)");
    SprBuilder_IMG_P = Pattern_compile("\\$IMG\\s*:\\s*(-?\\d+)");
    SprBuilder_TRANSITION_P = Pattern_compileFlags("\\$TRANSITION\\s*:\\s*(yes|not|-?\\d+(?:\\.\\d+)?)", Pattern_CASE_INSENSITIVE);
    SprBuilder_OPACITY_P = Pattern_compile("\\$OPACITY\\s*:\\s*(\\d+)");
    SprBuilder_MODE_P = Pattern_compile("\\$MODE\\s*:\\s*(\\d+)");
    SprBuilder_ROT_P = Pattern_compile("\\$ROT\\s*:\\s*(-?\\d+(?:\\.\\d+)?)");
    SprBuilder_FLIP_P = Pattern_compile("\\$FLIP\\s*:\\s*\\{([^}]*)\\}");
    SprBuilder_FIELD_FLIP_X_P = Pattern_compileFlags("\\$X\\s*:\\s*(yes|not|1|0)", Pattern_CASE_INSENSITIVE);
    SprBuilder_FIELD_FLIP_Y_P = Pattern_compileFlags("\\$Y\\s*:\\s*(yes|not|1|0)", Pattern_CASE_INSENSITIVE);
    SprBuilder_CROP_P = Pattern_compile("\\$CROP\\s*:\\s*\\[([^\\]]+)\\]");
    SprBuilder_MID_P = Pattern_compile("\\$MID\\s*:\\s*\\[([^\\]]+)\\]");
    SprBuilder_FIELD_X_P = Pattern_compile("\\$X\\s*:\\s*(-?\\d+)");
    SprBuilder_FIELD_Y_P = Pattern_compile("\\$Y\\s*:\\s*(-?\\d+)");
    SprBuilder_FIELD_W_P = Pattern_compile("\\$W\\s*:\\s*(-?\\d+)");
    SprBuilder_FIELD_H_P = Pattern_compile("\\$H\\s*:\\s*(-?\\d+)");
    SprBuilder_EASE_PARAM_NOT = (-1.0);
}

