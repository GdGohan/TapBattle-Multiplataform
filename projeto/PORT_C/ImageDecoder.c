/* j2c v4: ImageDecoder */
#include "j2c_all.h"

int8_t * ImageDecoder_PNG_SIGNATURE;
void ImageDecoder___init(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    if (!self) return;
    ImageDecoder_decode(self, data, offset, length);
}

ImageDecoder *ImageDecoder_new(int8_t * data, int32_t offset, int32_t length) {
    ImageDecoder *self = (ImageDecoder *)J2C_OBJECT_CALLOC(1, sizeof(ImageDecoder));
    if (!self) return NULL;
    self->__cls = ImageDecoder_CLSID;
    self->frames = J2CList_new();
    self->delays = J2CList_new();
    self->currentFrame = 0;
    self->plays = 1;
    ImageDecoder___init(self, data, offset, length);
    return self;
}

/* completo: 0 TODO */
bool ImageDecoder_isGIF(int8_t * bArr, int32_t offset, int32_t length) {
    if ((length < 6)) {
        return false;
    }
    return ((((((bArr[offset] == 'G') && (bArr[(offset + 1)] == 'I')) && (bArr[(offset + 2)] == 'F')) && (bArr[(offset + 3)] == '8')) && ((bArr[(offset + 4)] == '7') || (bArr[(offset + 4)] == '9'))) && (bArr[(offset + 5)] == 'a'));
}

/* completo: 0 TODO */
int32_t ImageDecoder_getGifLoopCount(int8_t * gifBytes) {
    int32_t pos = 0;
    int32_t length = J2C_ALEN(gifBytes);
    while (((pos + 17) < length)) {
        {
        if ((((gifBytes[pos] & 0xFF) == 0x21) && ((gifBytes[(pos + 1)] & 0xFF) == 0xFF))) {
            {
            int32_t blockSize = (gifBytes[(pos + 2)] & 0xFF);
            if ((blockSize >= 11)) {
                {
                const char * appId = Str_fromBytesRange(gifBytes, (pos + 3), 11);
                if (Str_eq("NETSCAPE2.0", appId)) {
                    {
                    int32_t loopLow = (gifBytes[(pos + 16)] & 0xFF);
                    int32_t loopHigh = (gifBytes[(pos + 17)] & 0xFF);
                    int32_t loopCount = ((loopHigh << 8) | loopLow);
                    return loopCount;
                    }
                }
                }
            }
            }
        }
        (pos++);
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t ImageDecoder_getFrameCount(ImageDecoder *self) {
    return J2CList_size(self->frames);
}

/* completo: 0 TODO */
bool ImageDecoder_isAnimated(ImageDecoder *self) {
    return (J2CList_size(self->frames) > 1);
}

/* completo: 0 TODO */
int32_t ImageDecoder_getCurrentFrameIndex(ImageDecoder *self) {
    return self->currentFrame;
}

/* completo: 0 TODO */
int32_t ImageDecoder_getDelay(ImageDecoder *self, int32_t index) {
    if (((index < 0) || (index >= J2CList_size(self->delays)))) {
        return 100;
    }
    return J2C_unboxi(J2CList_get(self->delays, index));
}

/* completo: 0 TODO */
Bitmap * ImageDecoder_getFrame(ImageDecoder *self, int32_t index) {
    if ((J2CList_size(self->frames) == 0)) {
        return NULL;
    }
    if (((index < 0) || (index >= J2CList_size(self->frames)))) {
        return NULL;
    }
    (self->currentFrame = index);
    return ((Bitmap *)(J2CList_get(self->frames, self->currentFrame)));
}

/* completo: 0 TODO */
Bitmap * ImageDecoder_nextFrame(ImageDecoder *self) {
    if ((J2CList_size(self->frames) == 0)) {
        return NULL;
    }
    (self->currentFrame++);
    if ((self->currentFrame >= J2CList_size(self->frames))) {
        (self->currentFrame = 0);
    }
    return ((Bitmap *)(J2CList_get(self->frames, self->currentFrame)));
}

/* completo: 0 TODO */
void ImageDecoder_decode(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    if (ImageDecoder_isAPNG(data, offset, length)) {
        {
        ImageDecoder_decodeAPNG(self, data, offset, length);
        }
    } else if (ImageDecoder_isGIF(data, offset, length)) {
        {
        ImageDecoder_decodeGIF(self, data, offset, length);
        }
    }
}

/* parcial: 12 TODO */
void ImageDecoder_decodeAPNG(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * bytes = (((offset == 0) && (length == J2C_ALEN(data))) ? data : J2C_arrcopyRange(data, offset, (offset + length), sizeof(*(data))));
            APNG * apng = ImageDecoder_parse(bytes);
            if (((((apng->ihdrChunk == NULL) || (J2CList_size(apng->frames2) == 0)) || (apng->width <= 0)) || (apng->height <= 0))) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            (self->plays = apng->numPlays);
            Bitmap * canvasBmp = Bitmap_createBitmap(apng->width, apng->height, Bitmap_Config_ARGB_8888);
            Canvas * canvas = Canvas_new(canvasBmp);
            Paint * srcPaint = J2C_TODO("new de classe externa", "Paint");
            Paint_setXfermode(srcPaint, J2C_TODO("new de classe externa", "PorterDuffXfermode"), NULL);
            Paint * clearPaint = J2C_TODO("new de classe externa", "Paint");
            Paint_setXfermode(clearPaint, J2C_TODO("new de classe externa", "PorterDuffXfermode"), NULL);
            Paint * overPaint = J2C_TODO("new de classe externa", "Paint");
            Options * opts = J2C_TODO("new de classe externa", "Options");
            (J2C_TODO("campo de objeto externo", "Options.inPreferredConfig") = Bitmap_Config_ARGB_8888);
            (J2C_TODO("campo de objeto externo", "Options.inScaled") = false);
            for (int32_t i = 0; (i < J2CList_size(apng->frames2)); (i++)) {
                {
                APNGFrame * f = ((APNGFrame *)(J2CList_get(apng->frames2, i)));
                if ((f->imageData == NULL)) {
                    continue;
                }
                Bitmap * volatile snapshot = NULL;
                if (((f->disposeOp == 2) && (i > 0))) {
                    {
                    (snapshot = Bitmap_copy(canvasBmp, Bitmap_Config_ARGB_8888, false));
                    }
                }
                int8_t * png = ImageDecoder_buildFramePNG__0(apng, f);
                Bitmap * fb = BitmapFactory_decodeByteArray(png, 0, J2C_ALEN(png), opts);
                if ((fb != NULL)) {
                    {
                    Canvas_drawBitmap(canvas, fb, f->left, f->top, ((f->blendOp == 0) ? srcPaint : overPaint));
                    Bitmap_recycle(fb);
                    }
                }
                J2CList_add(self->frames, (void *)(Bitmap_copy(canvasBmp, Bitmap_Config_ARGB_8888, false)));
                J2CList_add(self->delays, J2C_box(f->delay));
                if (((f->disposeOp == 1) || ((f->disposeOp == 2) && (snapshot == NULL)))) {
                    {
                    Canvas_drawRect(canvas, f->left, f->top, (f->left + f->width), (f->top + f->height), clearPaint);
                    }
                } else if ((f->disposeOp == 2)) {
                    {
                    Canvas_drawBitmap(canvas, snapshot, 0, 0, srcPaint);
                    Bitmap_recycle(snapshot);
                    }
                }
                }
            }
            Bitmap_recycle(canvasBmp);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* parcial: 6 TODO */
void ImageDecoder_decodeGIF(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    int8_t * gifBytes = (((offset == 0) && (length == J2C_ALEN(data))) ? data : J2C_arrcopyRange(data, offset, (offset + length), sizeof(*(data))));
    int32_t loop = ImageDecoder_getGifLoopCount(gifBytes);
    (self->plays = ((loop < 0) ? 1 : ((loop == 0) ? 0 : (loop + 1))));
    int32_t frameCount = ImageDecoder_countGifFrames(self, data, offset, length);
    if ((frameCount <= 0)) {
        return;
    }
    Movie * movie = J2C_TODO("metodo de objeto sem tipo", "decodeByteArray");
    if ((movie == NULL)) {
        return;
    }
    int32_t w = J2C_TODO("metodo de objeto externo", "Movie.width");
    int32_t h = J2C_TODO("metodo de objeto externo", "Movie.height");
    Bitmap * temp = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    Canvas * canvas = Canvas_new(temp);
    int32_t duration = J2C_TODO("metodo de objeto externo", "Movie.duration");
    if ((duration <= 0)) {
        (duration = 1000);
    }
    int32_t step = (duration / frameCount);
    if ((step <= 0)) {
        (step = 1);
    }
    for (int32_t t = 0; (t < duration); (t += step)) {
        {
        Bitmap_eraseColor(temp, 0x00000000);
        j2c_virt_setTime_1((void *)(movie), t);
        J2C_TODO("metodo de objeto externo", "Movie.draw");
        Bitmap * frame = Bitmap_copy(temp, Bitmap_Config_ARGB_8888, false);
        J2CList_add(self->frames, (void *)(frame));
        }
    }
    while ((J2CList_size(self->delays) < J2CList_size(self->frames))) {
        {
        J2CList_add(self->delays, J2C_box(100));
        }
    }
}

/* completo: 0 TODO */
int32_t ImageDecoder_countGifFrames(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    int32_t pos = offset;
    int32_t end = (offset + length);
    int32_t framesCount = 0;
    (pos += 13);
    if ((pos >= end)) {
        return 0;
    }
    int32_t packed = (data[(offset + 10)] & 0xFF);
    bool hasGCT = ((packed & 0x80) != 0);
    if (hasGCT) {
        {
        int32_t gctSize = (3 * (2 << (packed & 0x07)));
        (pos += gctSize);
        }
    }
    int32_t lastDelay = 100;
    while ((pos < end)) {
        {
        int32_t block = (data[pos] & 0xFF);
        if ((((block == 0x21) && ((pos + 1) < end)) && (data[(pos + 1)] == ((int8_t)(0xF9))))) {
            {
            (pos += 2);
            int32_t blockSize = (data[pos] & 0xFF);
            (pos++);
            if (((blockSize >= 4) && ((pos + 3) < end))) {
                {
                int32_t delay = (((data[(pos + 2)] & 0xFF) << 8) | (data[(pos + 1)] & 0xFF));
                (lastDelay = (delay * 10));
                if ((lastDelay <= 0)) {
                    (lastDelay = 100);
                }
                }
            }
            (pos += (blockSize + 1));
            continue;
            }
        }
        if ((block == 0x2C)) {
            {
            (framesCount++);
            J2CList_add(self->delays, J2C_box(lastDelay));
            (pos++);
            (pos += 9);
            if ((pos >= end)) {
                break;
            }
            int32_t packedFields = (data[(pos - 1)] & 0xFF);
            bool hasLCT = ((packedFields & 0x80) != 0);
            if (hasLCT) {
                {
                int32_t lctSize = (3 * (2 << (packedFields & 0x07)));
                (pos += lctSize);
                }
            }
            (pos++);
            while ((pos < end)) {
                {
                int32_t size = (data[pos] & 0xFF);
                (pos++);
                if ((size == 0)) {
                    break;
                }
                (pos += size);
                }
            }
            continue;
            }
        }
        if ((block == 0x21)) {
            {
            (pos += 2);
            while ((pos < end)) {
                {
                int32_t size = (data[pos] & 0xFF);
                (pos++);
                if ((size == 0)) {
                    break;
                }
                (pos += size);
                }
            }
            continue;
            }
        }
        if ((block == 0x3B)) {
            break;
        }
        (pos++);
        }
    }
    return framesCount;
}

/* completo: 0 TODO */
bool ImageDecoder_isAPNG(int8_t * data, int32_t offset, int32_t length) {
    if (((((data == NULL) || (offset < 0)) || (length < 8)) || (offset > (J2C_ALEN(data) - length)))) {
        {
        return false;
        }
    }
    if (((((((((data[offset] != ((int8_t)(0x89))) || (data[(offset + 1)] != 0x50)) || (data[(offset + 2)] != 0x4E)) || (data[(offset + 3)] != 0x47)) || (data[(offset + 4)] != 0x0D)) || (data[(offset + 5)] != 0x0A)) || (data[(offset + 6)] != 0x1A)) || (data[(offset + 7)] != 0x0A))) {
        {
        return false;
        }
    }
    int32_t pos = (offset + 8);
    int32_t end = (offset + length);
    while ((pos <= (end - 12))) {
        {
        int64_t chunkLength = ((((((int64_t)((data[pos] & 0xFF))) << 24) | (((int64_t)((data[(pos + 1)] & 0xFF))) << 16)) | (((int64_t)((data[(pos + 2)] & 0xFF))) << 8)) | ((int64_t)((data[(pos + 3)] & 0xFF))));
        if ((chunkLength > ((end - pos) - 12))) {
            {
            return false;
            }
        }
        int32_t typePos = (pos + 4);
        if (((((data[typePos] == 'a') && (data[(typePos + 1)] == 'c')) && (data[(typePos + 2)] == 'T')) && (data[(typePos + 3)] == 'L'))) {
            {
            return (chunkLength >= 8);
            }
        }
        if (((((data[typePos] == 'I') && (data[(typePos + 1)] == 'E')) && (data[(typePos + 2)] == 'N')) && (data[(typePos + 3)] == 'D'))) {
            {
            return false;
            }
        }
        (pos += (((int32_t)(chunkLength)) + 12));
        }
    }
    return false;
}

/* completo: 0 TODO */
int32_t ImageDecoder_getApngLoopCount(int8_t * data, int32_t offset, int32_t length) {
    int32_t pos = (offset + 8);
    int32_t end = (offset + length);
    while (((pos + 8) < end)) {
        {
        int32_t chunkLength = (((((data[pos] & 0xFF) << 24) | ((data[(pos + 1)] & 0xFF) << 16)) | ((data[(pos + 2)] & 0xFF) << 8)) | (data[(pos + 3)] & 0xFF));
        (pos += 4);
        const char * chunkType = Str_fromBytesRange(data, pos, 4);
        (pos += 4);
        if (Str_eq("acTL", chunkType)) {
            {
            if ((chunkLength < 8)) {
                return (-1);
            }
            int32_t loopCount = (((((data[(pos + 4)] & 0xFF) << 24) | ((data[(pos + 5)] & 0xFF) << 16)) | ((data[(pos + 6)] & 0xFF) << 8)) | (data[(pos + 7)] & 0xFF));
            return loopCount;
            }
        }
        (pos += (chunkLength + 4));
        }
    }
    return (-1);
}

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

/* completo: 0 TODO */
int8_t * ImageDecoder_mergeIDATChunks(J2CList * chunks) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(chunks); j2c_iNone++) {
        int8_t * c = (int8_t *)J2CList_get(chunks, j2c_iNone);
        {
        ImageDecoder_writeChunk(out, "IDAT", c);
        }
    }
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int8_t * ImageDecoder_buildFramePNG__0(APNG * apng, APNGFrame * frame) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    ByteArrayOutputStream_writeArray(out, ImageDecoder_PNG_SIGNATURE);
    ByteArrayOutputStream_writeArray(out, ImageDecoder_buildIHDR(frame->width, frame->height, apng->ihdrChunk));
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(apng->extraChunks); j2c_iNone++) {
        int8_t * c = (int8_t *)J2CList_get(apng->extraChunks, j2c_iNone);
        ByteArrayOutputStream_writeArray(out, c);
    }
    ByteArrayOutputStream_writeArray(out, frame->imageData);
    ImageDecoder_writeChunk(out, "IEND", J2C_NEWARR(int8_t, 0));
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int8_t * ImageDecoder_buildFramePNG__1(int8_t * ihdrChunk, APNGFrame * frame) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    ByteArrayOutputStream_writeArray(out, ImageDecoder_PNG_SIGNATURE);
    int8_t * newIHDR = ImageDecoder_buildIHDR(frame->width, frame->height, ihdrChunk);
    ByteArrayOutputStream_writeArray(out, newIHDR);
    ByteArrayOutputStream_writeArray(out, frame->imageData);
    ImageDecoder_writeChunk(out, "IEND", J2C_NEWARR(int8_t, 0));
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int8_t * ImageDecoder_buildIHDR(int32_t width, int32_t height, int8_t * originalIHDR) {
    int8_t * data = J2C_NEWARR(int8_t, 13);
    J2C_arraycopy(ImageDecoder_intToBytes(width), 0, data, 0, 4, sizeof(*(data)));
    J2C_arraycopy(ImageDecoder_intToBytes(height), 0, data, 4, 4, sizeof(*(data)));
    J2C_arraycopy(originalIHDR, 16, data, 8, 5, sizeof(*(data)));
    ByteArrayOutputStream * chunk = ByteArrayOutputStream_new();
    ByteArrayOutputStream_writeArray(chunk, ImageDecoder_intToBytes(13));
    ByteArrayOutputStream_writeArray(chunk, J2C_ARRLIT(int8_t, 4, 73, 72, 68, 82));
    ByteArrayOutputStream_writeArray(chunk, data);
    ByteArrayOutputStream_writeArray(chunk, ImageDecoder_intToBytes(ImageDecoder_crc("IHDR", data)));
    return ByteArrayOutputStream_toByteArray(chunk);
}

/* parcial: 8 TODO */
void ImageDecoder_writeChunk(OutputStream * os, const char * type, int8_t * data) {
    ByteBuffer * buf = ByteBuffer_order(ByteBuffer_allocate(4), J2C_TODO("campo de objeto sem tipo", "BIG_ENDIAN"));
    ByteBuffer_putInt(buf, J2C_ALEN(data));
    OutputStream_writeArray(os, J2C_TODO("API externa sem esse metodo", "ByteBuffer.array"));
    OutputStream_writeArray(os, Str_getBytes(type));
    OutputStream_writeArray(os, data);
    CRC32 * crc = J2C_TODO("new de classe externa", "CRC32");
    J2C_TODO("metodo de objeto externo", "CRC32.update");
    J2C_TODO("metodo de objeto externo", "CRC32.update");
    ByteBuffer_clear(buf);
    ByteBuffer_putInt(buf, ((int32_t)(J2C_TODO("metodo de objeto externo", "CRC32.getValue"))));
    OutputStream_writeArray(os, J2C_TODO("API externa sem esse metodo", "ByteBuffer.array"));
}

/* completo: 0 TODO */
bool ImageDecoder_isPng(int8_t * bytes) {
    if ((J2C_ALEN(bytes) < 8)) {
        return false;
    }
    for (int32_t i = 0; (i < 8); (i++)) {
        {
        if ((bytes[i] != ImageDecoder_PNG_SIGNATURE[i])) {
            return false;
        }
        }
    }
    return true;
}

/* parcial: 5 TODO */
int32_t ImageDecoder_readInt(int8_t * bytes, int32_t offset) {
    return J2C_TODO("metodo de objeto sem tipo", "getInt");
}

/* parcial: 5 TODO */
int32_t ImageDecoder_readShort(int8_t * bytes, int32_t offset) {
    return ((intptr_t)(J2C_TODO("metodo de objeto sem tipo", "getShort")) & (intptr_t)(0xFFFF));
}

/* completo: 0 TODO */
int8_t * ImageDecoder_intToBytes(int32_t value) {
    return J2C_ARRLIT(int8_t, 4, ((int8_t)((value >> 24))), ((int8_t)((value >> 16))), ((int8_t)((value >> 8))), ((int8_t)(value)));
}

/* completo: 0 TODO */
int8_t * ImageDecoder_shortToBytes(int16_t value) {
    return J2C_ARRLIT(int8_t, 2, ((int8_t)((value >> 8))), ((int8_t)(value)));
}

/* parcial: 4 TODO */
int32_t ImageDecoder_crc(const char * type, int8_t * data) {
    CRC32 * crc = J2C_TODO("new de classe externa", "CRC32");
    int8_t * typeBytes = Str_getBytes(type);
    J2C_TODO("metodo de objeto externo", "CRC32.update");
    J2C_TODO("metodo de objeto externo", "CRC32.update");
    return ((int32_t)(J2C_TODO("metodo de objeto externo", "CRC32.getValue")));
}

void ImageDecoder_saveAllFrames(APNG * apng, File * outputDir) {
    if ((apng->ihdrChunk == NULL)) {
        /* throw J2C_TODO("new de classe externa", "IllegalStateException") */
    }
    if ((!File_exists(outputDir))) {
        File_mkdirs(outputDir);
    }
    int32_t i = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(apng->frames2); j2c_iNone++) {
        APNGFrame * frame = (APNGFrame *)J2CList_get(apng->frames2, j2c_iNone);
        {
        int8_t * png = ImageDecoder_buildFramePNG__0(apng, frame);
        File * out = File_new2(outputDir, J2C_concat(J2C_concat("frame_", Str_valueOfI((int32_t)(i))), ".png"));
        FileOutputStream * fos = FileOutputStream_new(out);
        OutputStream_writeArray(&fos->out, (const uint8_t *)png);
        FileOutputStream_close(fos);
        (i++);
        }
    }
}

/* completo: 0 TODO */
J2CList * ImageDecoder_extractAllFrames(APNG * apng) {
    if ((apng->ihdrChunk == NULL)) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalStateException, (const char *)("IHDR não foi carregado."))))) return (J2CList *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    J2CList * frames = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(apng->frames2); j2c_iNone++) {
        APNGFrame * frame = (APNGFrame *)J2CList_get(apng->frames2, j2c_iNone);
        {
        int8_t * png = ImageDecoder_buildFramePNG__0(apng, frame);
        J2CList_add(frames, (void *)(png));
        }
    }
    return frames;
}

void ImageDecoder__clinit(void) {
    ImageDecoder_PNG_SIGNATURE = J2C_ARRLIT(int8_t, 8, ((int8_t)(0x89)), 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A);
}

