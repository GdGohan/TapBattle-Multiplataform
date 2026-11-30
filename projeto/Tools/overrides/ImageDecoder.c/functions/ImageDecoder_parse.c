APNG * ImageDecoder_parse(int8_t * bytes) {
    if ((!ImageDecoder_isPng(bytes))) {
        /* throw J2C_TODO("new de classe externa", "IOException") */
    }
    APNG * apng = APNG_new();
    int32_t offset = 8;
    APNGFrame * currentFrame = NULL;
    J2CList * idatChunks = J2CList_new();
    bool seenData = false;
    while (((offset + 12) <= J2C_ALEN(bytes))) {
        {
        int32_t length = ImageDecoder_readInt(bytes, offset);
        if (((length < 0) || (((offset + 12LL) + length) > J2C_ALEN(bytes)))) {
            break;
        }
        const char * type = Str_fromBytesRange(bytes, (offset + 4), 4);
        {
            const char *j2c_switch_string_1 = type;
            int32_t j2c_switch_index_1 = -1;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "IHDR") == 0) j2c_switch_index_1 = 0;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "acTL") == 0) j2c_switch_index_1 = 1;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "fcTL") == 0) j2c_switch_index_1 = 2;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "fdAT") == 0) j2c_switch_index_1 = 3;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "IDAT") == 0) j2c_switch_index_1 = 4;
            if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "IEND") == 0) j2c_switch_index_1 = 5;
            switch (j2c_switch_index_1) {
            case 0:
                (apng->ihdrChunk = J2C_NEWARR(int8_t, (12 + length)));
                J2C_arraycopy(bytes, offset, apng->ihdrChunk, 0, J2C_ALEN(apng->ihdrChunk), sizeof(*(apng->ihdrChunk)));
                (apng->width = ImageDecoder_readInt(bytes, (offset + 8)));
                (apng->height = ImageDecoder_readInt(bytes, (offset + 12)));
                break;
            case 1:
                (apng->numPlays = ImageDecoder_readInt(bytes, (offset + 12)));
                break;
            case 2:
                if ((currentFrame != NULL)) {
                    {
                    (currentFrame->imageData = ImageDecoder_mergeIDATChunks(idatChunks));
                    J2CList_add(apng->frames2, (void *)(currentFrame));
                    J2CList_clear(idatChunks);
                    }
                }
                (currentFrame = APNGFrame_new());
                (currentFrame->width = ImageDecoder_readInt(bytes, (offset + 12)));
                (currentFrame->height = ImageDecoder_readInt(bytes, (offset + 16)));
                (currentFrame->left = ImageDecoder_readInt(bytes, (offset + 20)));
                (currentFrame->top = ImageDecoder_readInt(bytes, (offset + 24)));
                int32_t delayN = ImageDecoder_readShort(bytes, (offset + 28));
                int32_t delayD = ImageDecoder_readShort(bytes, (offset + 30));
                if ((delayD == 0)) {
                    (delayD = 100);
                }
                (currentFrame->delay = ((1000 * delayN) / delayD));
                if ((currentFrame->delay < 10)) {
                    (currentFrame->delay = 100);
                }
                (currentFrame->disposeOp = (bytes[(offset + 32)] & 0xFF));
                (currentFrame->blendOp = (bytes[(offset + 33)] & 0xFF));
                break;
            case 3:
                (seenData = true);
                if (((currentFrame != NULL) && (length >= 4))) {
                    {
                    int8_t * fdData = J2C_NEWARR(int8_t, (length - 4));
                    J2C_arraycopy(bytes, (offset + 12), fdData, 0, J2C_ALEN(fdData), sizeof(*(fdData)));
                    J2CList_add(idatChunks, (void *)(fdData));
                    }
                }
                break;
            case 4:
                (seenData = true);
                if ((currentFrame != NULL)) {
                    {
                    int8_t * idatData = J2C_NEWARR(int8_t, length);
                    J2C_arraycopy(bytes, (offset + 8), idatData, 0, J2C_ALEN(idatData), sizeof(*(idatData)));
                    J2CList_add(idatChunks, (void *)(idatData));
                    }
                }
                break;
            case 5:
                if (((currentFrame != NULL) && (currentFrame->imageData == NULL))) {
                    {
                    (currentFrame->imageData = ImageDecoder_mergeIDATChunks(idatChunks));
                    J2CList_add(apng->frames2, (void *)(currentFrame));
                    }
                }
                return apng;
            default:
                if ((!seenData)) {
                    {
                    int8_t * extra = J2C_NEWARR(int8_t, (12 + length));
                    J2C_arraycopy(bytes, offset, extra, 0, J2C_ALEN(extra), sizeof(*(extra)));
                    J2CList_add(apng->extraChunks, (void *)(extra));
                    }
                }
                break;
            }
        }
        (offset += (12 + length));
        }
    }
    if ((((currentFrame != NULL) && (currentFrame->imageData == NULL)) && (!(J2CList_size(idatChunks) == 0)))) {
        {
        (currentFrame->imageData = ImageDecoder_mergeIDATChunks(idatChunks));
        J2CList_add(apng->frames2, (void *)(currentFrame));
        }
    }
    return apng;
}
