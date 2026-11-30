package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.util.Log;
import android.graphics.Movie;
import android.os.SystemClock;
import java.io.ByteArrayInputStream;
import android.graphics.Canvas;
import javax.microedition.khronos.opengles.GL10;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;
import android.graphics.Bitmap;
import android.opengl.GLES10;
import java.io.ByteArrayInputStream;
import java.io.InputStream;
import android.os.Build;
import java.io.*;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.ArrayList;
import java.util.List;
import java.util.zip.CRC32;
import android.graphics.Paint;
import android.graphics.PorterDuff;
import android.graphics.PorterDuffXfermode;
import java.util.Arrays;

public class ImageDecoder {

    public List<Bitmap> frames = new ArrayList<>();
    public List<Integer> delays = new ArrayList<>();

    public int currentFrame = 0;

    /** Quantas vezes a animacao toca. 0 = infinito. */
    public int plays = 1;

    public ImageDecoder(byte[] data, int offset, int length) {
        decode(data, offset, length);
    }
    
    public static boolean isGIF(byte[] bArr, int offset, int length) {
        if (length < 6) return false;
        return bArr[offset] == 'G' && bArr[offset+1] == 'I' && bArr[offset+2] == 'F' &&
               bArr[offset+3] == '8' && (bArr[offset+4] == '7' || bArr[offset+4] == '9') &&
               bArr[offset+5] == 'a';
    }

    public static int getGifLoopCount(byte[] gifBytes) {
        int pos = 0;
        int length = gifBytes.length;
        while (pos + 17 < length) {
            if ((gifBytes[pos] & 0xFF) == 0x21 && (gifBytes[pos + 1] & 0xFF) == 0xFF) {
                int blockSize = gifBytes[pos + 2] & 0xFF;
                if (blockSize >= 11) {
                    String appId = new String(gifBytes, pos + 3, 11);
                    if ("NETSCAPE2.0".equals(appId)) {
                        int loopLow = gifBytes[pos + 16] & 0xFF;
                        int loopHigh = gifBytes[pos + 17] & 0xFF;
                        int loopCount = (loopHigh << 8) | loopLow;
                        return loopCount;
                    }
                }
            }
            pos++;
        }
        return -1;
    }

    public int getFrameCount() {
        return frames.size();
    }

    public boolean isAnimated() {
        return frames.size() > 1;
    }

    public int getCurrentFrameIndex() {
        return currentFrame;
    }

    public int getDelay(int index) {
        if (index < 0 || index >= delays.size()) return 100;
        return delays.get(index);
    }

    public Bitmap getFrame(int index) {
        if (frames.isEmpty()) return null;
        if (index < 0 || index >= frames.size()) return null;

        currentFrame = index;
        return frames.get(currentFrame);
    }

    public Bitmap nextFrame() {
        if (frames.isEmpty()) return null;

        currentFrame++;
        if (currentFrame >= frames.size())
            currentFrame = 0;

        return frames.get(currentFrame);
    }

    private void decode(byte[] data, int offset, int length) {
        if (isAPNG(data, offset, length)) {
            decodeAPNG(data, offset, length);
        } else if (isGIF(data, offset, length)) {
            decodeGIF(data, offset, length);
        }
    }

    /* =========================
       APNG
       ========================= */

    private void decodeAPNG(byte[] data, int offset, int length) {
        try {
            byte[] bytes = (offset == 0 && length == data.length)
                    ? data : Arrays.copyOfRange(data, offset, offset + length);

            APNG apng = parse(bytes);
            if (apng.ihdrChunk == null || apng.frames2.isEmpty()
                    || apng.width <= 0 || apng.height <= 0) return;

            plays = apng.numPlays; // 0 = infinito

            Bitmap canvasBmp = Bitmap.createBitmap(apng.width, apng.height, Bitmap.Config.ARGB_8888);
            Canvas canvas = new Canvas(canvasBmp);

            Paint srcPaint = new Paint();
            srcPaint.setXfermode(new PorterDuffXfermode(PorterDuff.Mode.SRC));
            Paint clearPaint = new Paint();
            clearPaint.setXfermode(new PorterDuffXfermode(PorterDuff.Mode.CLEAR));
            Paint overPaint = new Paint();

            BitmapFactory.Options opts = new BitmapFactory.Options();
            opts.inPreferredConfig = Bitmap.Config.ARGB_8888;
            opts.inScaled = false;

            for (int i = 0; i < apng.frames2.size(); i++) {
                APNGFrame f = apng.frames2.get(i);
                if (f.imageData == null) continue;

                // DISPOSE_OP_PREVIOUS: guarda o estado antes de desenhar o frame
                // (no primeiro frame vale como DISPOSE_OP_BACKGROUND)
                Bitmap snapshot = null;
                if (f.disposeOp == 2 && i > 0) {
                    snapshot = canvasBmp.copy(Bitmap.Config.ARGB_8888, false);
                }

                byte[] png = buildFramePNG(apng, f);
                Bitmap fb = BitmapFactory.decodeByteArray(png, 0, png.length, opts);
                if (fb != null) {
                    // blendOp 0 = SOURCE (substitui), 1 = OVER (compoe por cima)
                    canvas.drawBitmap(fb, f.left, f.top, f.blendOp == 0 ? srcPaint : overPaint);
                    fb.recycle();
                }

                frames.add(canvasBmp.copy(Bitmap.Config.ARGB_8888, false));
                delays.add(f.delay);

                // Dispose, aplicado depois de exibir o frame
                if (f.disposeOp == 1 || (f.disposeOp == 2 && snapshot == null)) {
                    canvas.drawRect(f.left, f.top, f.left + f.width, f.top + f.height, clearPaint);
                } else if (f.disposeOp == 2) {
                    canvas.drawBitmap(snapshot, 0, 0, srcPaint);
                    snapshot.recycle();
                }
            }

            canvasBmp.recycle();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    /* =========================
       GIF
       ========================= */

    private void decodeGIF(byte[] data, int offset, int length) {

        byte[] gifBytes = (offset == 0 && length == data.length)
                ? data : Arrays.copyOfRange(data, offset, offset + length);
        int loop = getGifLoopCount(gifBytes);
        // sem extensao NETSCAPE = toca 1 vez; 0 = infinito; N = N repeticoes (N+1 execucoes)
        plays = loop < 0 ? 1 : (loop == 0 ? 0 : loop + 1);

        int frameCount = countGifFrames(data, offset, length);
        if (frameCount <= 0) return;

        Movie movie = Movie.decodeByteArray(data, offset, length);
        if (movie == null) return;

        int w = movie.width();
        int h = movie.height();

        Bitmap temp = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        Canvas canvas = new Canvas(temp);

        int duration = movie.duration();
        if (duration <= 0) duration = 1000;

        int step = duration / frameCount;
        if (step <= 0) step = 1;

        for (int t = 0; t < duration; t += step) {
            temp.eraseColor(0x00000000);
            movie.setTime(t);
            movie.draw(canvas, 0, 0);

            Bitmap frame = temp.copy(Bitmap.Config.ARGB_8888, false);
            frames.add(frame);
        }

        // Se não conseguiu ler os delays, cria defaults
        while (delays.size() < frames.size()) {
            delays.add(100);
        }
    }

    // Conta frames e também extrai delays
    public int countGifFrames(byte[] data, int offset, int length) {

        int pos = offset;
        int end = offset + length;
        int framesCount = 0;

        // Pula header + logical screen descriptor
        pos += 13;
        if (pos >= end) return 0;

        int packed = data[offset + 10] & 0xFF;
        boolean hasGCT = (packed & 0x80) != 0;

        if (hasGCT) {
            int gctSize = 3 * (2 << (packed & 0x07));
            pos += gctSize;
        }

        int lastDelay = 100;

        while (pos < end) {

            int block = data[pos] & 0xFF;

            // Graphic Control Extension
            if (block == 0x21 && pos + 1 < end && data[pos + 1] == (byte) 0xF9) {

                pos += 2;
                int blockSize = data[pos] & 0xFF;
                pos++;

                if (blockSize >= 4 && pos + 3 < end) {

                    int delay = ((data[pos + 2] & 0xFF) << 8) |
                                 (data[pos + 1] & 0xFF);

                    lastDelay = delay * 10; // centésimos -> ms

                    if (lastDelay <= 0) lastDelay = 100;
                }

                pos += blockSize + 1;
                continue;
            }

            // Image Descriptor
            if (block == 0x2C) {

                framesCount++;
                delays.add(lastDelay);

                pos++;

                pos += 9;
                if (pos >= end) break;

                int packedFields = data[pos - 1] & 0xFF;
                boolean hasLCT = (packedFields & 0x80) != 0;

                if (hasLCT) {
                    int lctSize = 3 * (2 << (packedFields & 0x07));
                    pos += lctSize;
                }

                pos++; // LZW min code

                while (pos < end) {
                    int size = data[pos] & 0xFF;
                    pos++;
                    if (size == 0) break;
                    pos += size;
                }

                continue;
            }

            // Extension block normal
            if (block == 0x21) {
                pos += 2;
                while (pos < end) {
                    int size = data[pos] & 0xFF;
                    pos++;
                    if (size == 0) break;
                    pos += size;
                }
                continue;
            }

            // Trailer
            if (block == 0x3B) break;

            pos++;
        }

        return framesCount;
    }

    public static final byte[] PNG_SIGNATURE = 
        {(byte)0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

    public static boolean isAPNG(byte[] data, int offset, int length) {
        if (data == null || offset < 0 || length < 8 || offset > data.length - length) {
            return false;
        }

        // A assinatura PNG e obrigatoria antes de procurar o chunk acTL.
        if (data[offset] != (byte) 0x89 || data[offset + 1] != 0x50 ||
            data[offset + 2] != 0x4E || data[offset + 3] != 0x47 ||
            data[offset + 4] != 0x0D || data[offset + 5] != 0x0A ||
            data[offset + 6] != 0x1A || data[offset + 7] != 0x0A) {
            return false;
        }

        int pos = offset + 8;
        int end = offset + length;
        while (pos <= end - 12) {
            long chunkLength = ((long)(data[pos] & 0xFF) << 24) |
                               ((long)(data[pos + 1] & 0xFF) << 16) |
                               ((long)(data[pos + 2] & 0xFF) << 8) |
                               (long)(data[pos + 3] & 0xFF);
            if (chunkLength > end - pos - 12) {
                // Chunk incompleto/malformado: nao classificar como APNG.
                return false;
            }

            int typePos = pos + 4;
            if (data[typePos] == 'a' && data[typePos + 1] == 'c' &&
                data[typePos + 2] == 'T' && data[typePos + 3] == 'L') {
                return chunkLength >= 8;
            }

            // PNG termina no chunk IEND; um PNG comum nao tem acTL.
            if (data[typePos] == 'I' && data[typePos + 1] == 'E' &&
                data[typePos + 2] == 'N' && data[typePos + 3] == 'D') {
                return false;
            }
            pos += (int) chunkLength + 12;
        }
        return false;
    }

    public static int getApngLoopCount(byte[] data, int offset, int length) {
    
        int pos = offset + 8;
        int end = offset + length;
    
        while (pos + 8 < end) {
    
            int chunkLength =
                    ((data[pos] & 0xFF) << 24) |
                    ((data[pos+1] & 0xFF) << 16) |
                    ((data[pos+2] & 0xFF) << 8) |
                    (data[pos+3] & 0xFF);
    
            pos += 4;
    
            String chunkType = new String(data, pos, 4);
            pos += 4;
    
            // Chunk de controle de animação
            if ("acTL".equals(chunkType)) {
    
                if (chunkLength < 8) return -1;
    
                int loopCount =
                    ((data[pos + 4] & 0xFF) << 24) |
                    ((data[pos + 5] & 0xFF) << 16) |
                    ((data[pos + 6] & 0xFF) << 8) |
                    (data[pos + 7] & 0xFF);
    
                // 0 = infinito
                return loopCount;
            }
    
            pos += chunkLength + 4;
        }
    
        return -1; // Não tem loop definido
    }
    
    public static APNG parse(byte[] bytes) throws IOException {
        if (!isPng(bytes)) throw new IOException("Not a PNG");

        APNG apng = new APNG();
        int offset = 8;

        APNGFrame currentFrame = null;
        List<byte[]> idatChunks = new ArrayList<>();
        boolean seenData = false;

        while (offset + 12 <= bytes.length) {

            int length = readInt(bytes, offset);
            if (length < 0 || offset + 12L + length > bytes.length) break;
            String type = new String(bytes, offset + 4, 4, "ASCII");

            switch (type) {

                case "IHDR":
                    apng.ihdrChunk = new byte[12 + length];
                    System.arraycopy(bytes, offset, apng.ihdrChunk, 0, apng.ihdrChunk.length);

                    apng.width = readInt(bytes, offset + 8);
                    apng.height = readInt(bytes, offset + 12);
                    break;

                case "acTL":
                    apng.numPlays = readInt(bytes, offset + 12);
                    break;

                case "fcTL":
                    if (currentFrame != null) {
                        currentFrame.imageData = mergeIDATChunks(idatChunks);
                        apng.frames2.add(currentFrame);
                        idatChunks.clear();
                    }

                    currentFrame = new APNGFrame();
                    currentFrame.width = readInt(bytes, offset + 12);
                    currentFrame.height = readInt(bytes, offset + 16);
                    currentFrame.left = readInt(bytes, offset + 20);
                    currentFrame.top = readInt(bytes, offset + 24);

                    int delayN = readShort(bytes, offset + 28);
                    int delayD = readShort(bytes, offset + 30);
                    if (delayD == 0) delayD = 100;

                    currentFrame.delay = (1000 * delayN) / delayD;
                    if (currentFrame.delay < 10) currentFrame.delay = 100;

                    currentFrame.disposeOp = bytes[offset + 32] & 0xFF;
                    currentFrame.blendOp   = bytes[offset + 33] & 0xFF;
                    break;

                case "fdAT":
                    seenData = true;
                    if (currentFrame != null && length >= 4) {
                        byte[] fdData = new byte[length - 4];
                        System.arraycopy(bytes, offset + 12, fdData, 0, fdData.length);
                        idatChunks.add(fdData);
                    }
                    break;

                case "IDAT":
                    seenData = true;
                    // Sem fcTL antes do IDAT, a imagem padrao nao faz parte da animacao
                    if (currentFrame != null) {
                        byte[] idatData = new byte[length];
                        System.arraycopy(bytes, offset + 8, idatData, 0, idatData.length);
                        idatChunks.add(idatData);
                    }
                    break;

                case "IEND":
                    if (currentFrame != null && currentFrame.imageData == null) {
                        currentFrame.imageData = mergeIDATChunks(idatChunks);
                        apng.frames2.add(currentFrame);
                    }
                    return apng;

                default:
                    // PLTE, tRNS, gAMA, sRGB, iCCP... (antes dos dados) sao necessarios
                    // para decodificar cada frame, principalmente PNG indexado
                    if (!seenData) {
                        byte[] extra = new byte[12 + length];
                        System.arraycopy(bytes, offset, extra, 0, extra.length);
                        apng.extraChunks.add(extra);
                    }
                    break;
            }

            offset += 12 + length;
        }

        // Arquivo truncado (sem IEND)
        if (currentFrame != null && currentFrame.imageData == null && !idatChunks.isEmpty()) {
            currentFrame.imageData = mergeIDATChunks(idatChunks);
            apng.frames2.add(currentFrame);
        }

        return apng;
    }

    private static byte[] mergeIDATChunks(List<byte[]> chunks) throws IOException {
        ByteArrayOutputStream out = new ByteArrayOutputStream();
    
        for (byte[] c : chunks) {
            writeChunk(out, "IDAT", c);
        }
    
        return out.toByteArray();
    }
        
    public static byte[] buildFramePNG(APNG apng, APNGFrame frame) throws Exception {

        ByteArrayOutputStream out = new ByteArrayOutputStream();

        out.write(PNG_SIGNATURE);
        out.write(buildIHDR(frame.width, frame.height, apng.ihdrChunk));

        // PLTE, tRNS etc.
        for (byte[] c : apng.extraChunks) out.write(c);

        out.write(frame.imageData);
        writeChunk(out, "IEND", new byte[0]);

        return out.toByteArray();
    }

    public static byte[] buildFramePNG(byte[] ihdrChunk, APNGFrame frame) throws Exception {

        ByteArrayOutputStream out = new ByteArrayOutputStream();
    
        // Assinatura PNG
        out.write(PNG_SIGNATURE);
    
        // IHDR ajustado pro tamanho do frame
        byte[] newIHDR = buildIHDR(frame.width, frame.height, ihdrChunk);
        out.write(newIHDR);
    
        // IDAT
        out.write(frame.imageData);
    
        // IEND
        writeChunk(out, "IEND", new byte[0]);
    
        return out.toByteArray();
    }
    
    private static byte[] buildIHDR(int width, int height, byte[] originalIHDR) throws Exception {
    
        byte[] data = new byte[13];
    
        System.arraycopy(intToBytes(width), 0, data, 0, 4);
        System.arraycopy(intToBytes(height), 0, data, 4, 4);
    
        // copia bit depth, color type, compression, filter, interlace
        System.arraycopy(originalIHDR, 16, data, 8, 5);
    
        ByteArrayOutputStream chunk = new ByteArrayOutputStream();
    
        chunk.write(intToBytes(13));
        chunk.write(new byte[] {73,72,68,82}); // IHDR
        chunk.write(data);
        chunk.write(intToBytes(crc("IHDR", data)));
    
        return chunk.toByteArray();
    }
    
    // escreve chunk PNG
    private static void writeChunk(OutputStream os, String type, byte[] data) throws IOException {
        ByteBuffer buf = ByteBuffer.allocate(4).order(ByteOrder.BIG_ENDIAN);
        buf.putInt(data.length);
        os.write(buf.array());
        os.write(type.getBytes("ASCII"));
        os.write(data);
        // CRC
        java.util.zip.CRC32 crc = new java.util.zip.CRC32();
        crc.update(type.getBytes("ASCII"));
        crc.update(data);
        buf.clear();
        buf.putInt((int) crc.getValue());
        os.write(buf.array());
    }
    
    public static boolean isPng(byte[] bytes) {
        if (bytes.length < 8) return false;
        for (int i = 0; i < 8; i++) {
            if (bytes[i] != PNG_SIGNATURE[i]) return false;
        }
        return true;
    }

    public static int readInt(byte[] bytes, int offset) {
        return ByteBuffer.wrap(bytes, offset, 4).order(ByteOrder.BIG_ENDIAN).getInt();
    }

    public static int readShort(byte[] bytes, int offset) {
        return ByteBuffer.wrap(bytes, offset, 2).order(ByteOrder.BIG_ENDIAN).getShort() & 0xFFFF;
    }
    
    public static byte[] intToBytes(int value) {
        return new byte[] {
            (byte) (value >> 24),
            (byte) (value >> 16),
            (byte) (value >> 8),
            (byte) value
        };
    }
    
    public static byte[] shortToBytes(short value) {
        return new byte[] {
            (byte) (value >> 8),
            (byte) value
        };
    }
    
    public static int crc(String type, byte[] data) {
        CRC32 crc = new CRC32();
    
        byte[] typeBytes = type.getBytes(); // IHDR, IDAT, etc.
    
        crc.update(typeBytes, 0, typeBytes.length);
        crc.update(data, 0, data.length);
    
        return (int) crc.getValue();
    }
    
    public static void saveAllFrames(APNG apng, File outputDir) throws Exception {
    
        if (apng.ihdrChunk == null)
            throw new IllegalStateException("IHDR não foi carregado.");
    
        if (!outputDir.exists()) outputDir.mkdirs();
    
        int i = 0;
    
        for (APNGFrame frame : apng.frames2) {
    
            byte[] png = buildFramePNG(apng, frame);
    
            File out = new File(outputDir, "frame_" + i + ".png");
    
            FileOutputStream fos = new FileOutputStream(out);
            fos.write(png);
            fos.close();
    
            i++;
        }
    }
    
    public static List<byte[]> extractAllFrames(APNG apng) throws Exception {
    
        if (apng.ihdrChunk == null)
            throw new IllegalStateException("IHDR não foi carregado.");
    
        List<byte[]> frames = new ArrayList<>();
    
        for (APNGFrame frame : apng.frames2) {
    
            byte[] png = buildFramePNG(apng, frame);
            frames.add(png);
        }
    
        return frames;
    }
    
    public static class APNGFrame {
        public int width;
        public int height;
        public int left;
        public int top;
        public int delay;
        public int disposeOp;
        public int blendOp;
        public byte[] imageData;
    }
    
    public static class APNG {
        public int width;
        public int height;
        public int numPlays;
        public byte[] ihdrChunk;
        public List<APNGFrame> frames2 = new ArrayList<>();
        public List<byte[]> extraChunks = new ArrayList<>();
        public int playTime;
    }
}