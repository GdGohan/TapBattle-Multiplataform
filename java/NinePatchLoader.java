package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.NinePatch;
import android.graphics.Rect;
import android.graphics.drawable.NinePatchDrawable;

import java.io.ByteArrayOutputStream;
import java.io.FileInputStream;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;

public class NinePatchLoader {

    public static NinePatchDrawable load(Context ctx, int rawResId) {
        byte[] pngData = readAll(ctx, rawResId);
        if (pngData == null) return null;

        Bitmap bmp = BitmapFactory.decodeByteArray(pngData, 0, pngData.length);
        byte[] chunk = findChunk(pngData);

        if (chunk == null || !NinePatch.isNinePatchChunk(chunk)) {
            return null;
        }

        return new NinePatchDrawable(
                ctx.getResources(),
                bmp,
                chunk,
                new Rect(),
                null
        );
    }
    
    public static NinePatchDrawable loadFromFile(Context ctx, File file) {
        try (FileInputStream fis = new FileInputStream(file)) {
            byte[] pngData = new byte[(int) file.length()];
            int read = fis.read(pngData);
            if (read <= 0) return null;
    
            Bitmap bmp = BitmapFactory.decodeByteArray(pngData, 0, pngData.length);
            byte[] chunk = findChunk(pngData);
    
            if (chunk == null || !NinePatch.isNinePatchChunk(chunk)) return null;
    
            return new NinePatchDrawable(
                    ctx.getResources(),
                    bmp,
                    chunk,
                    new Rect(),
                    null
            );
        } catch (IOException e) {
            return null;
        }
    }
    
    private static byte[] readAll(Context ctx, int resId) {
        try (InputStream is = ctx.getResources().openRawResource(resId);
             ByteArrayOutputStream bos = new ByteArrayOutputStream()) {

            byte[] buf = new byte[4096];
            int n;
            while ((n = is.read(buf)) > 0) bos.write(buf, 0, n);
            return bos.toByteArray();

        } catch (IOException e) {
            return null;
        }
    }

    private static byte[] findChunk(byte[] png) {
        byte[] npTc = new byte[]{ 'n','p','T','c' };

        int idx = indexOf(png, npTc);
        if (idx < 0) return null;

        int length = readInt(png, idx - 4);

        int start = idx + 4;
        int end = start + length;

        if (end > png.length) return null;

        return Arrays.copyOfRange(png, start, end);
    }

    private static int indexOf(byte[] data, byte[] pattern) {
        for (int i = 0; i < data.length - pattern.length; i++) {
            boolean ok = true;
            for (int j = 0; j < pattern.length; j++) {
                if (data[i + j] != pattern[j]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return i;
        }
        return -1;
    }

    private static int readInt(byte[] data, int off) {
        return ((data[off] & 0xFF) << 24) |
               ((data[off+1] & 0xFF) << 16) |
               ((data[off+2] & 0xFF) <<  8) |
               ((data[off+3] & 0xFF));
    }
}