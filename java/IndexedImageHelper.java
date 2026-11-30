package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;

import java.io.*;
import java.nio.*;
import java.util.*;
import java.util.zip.InflaterInputStream;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.ColorMatrix;
import android.graphics.ColorMatrixColorFilter;
import android.graphics.Matrix;

public final class IndexedImageHelper {

    /* ===================== API ===================== */
    public static Bitmap loadWithPalette(
            byte[] imageData,
            File paletteDir,
            int paletteIndex
    ) throws IOException {
    
        Bitmap src = BitmapFactory.decodeByteArray(imageData, 0, imageData.length);
        if (src == null) throw new IOException("Invalid image");
        
        if (Utility.DebugMode2()) savePreview("original_", src, paletteDir, paletteIndex);
        
        // 1️⃣ Carrega paleta externa (ACT/TXT) se existir
        int[] externalPalette;
        PaletteConfig cfg = loadPaletteConfig(paletteDir);
        if (cfg.useGlobal && !cfg.excluded.contains(String.valueOf(paletteIndex))) {
            externalPalette = loadPalette(paletteDir, "");
        } else {
            externalPalette = loadPalette(paletteDir, paletteIndex);
        }
        
        // 2️⃣ Detecta PNG indexado
        PngIndexData pngData = parsePngIndexed(imageData);
    
        if (pngData != null) {
            if (externalPalette == null) return src;
            
            // 3️⃣ Usa ACT/TXT se existir, senão paleta interna do PNG
            Bitmap out = applyActPalette(pngData.indices, pngData.width, pngData.height, externalPalette);
    
            // 4️⃣ Salva previews
            
            if (Utility.DebugMode2()) savePreview("final_", out, paletteDir, paletteIndex);
            
            return out;
        }
        
        IndexData data = createIndex(src, paletteDir, paletteIndex);

        if (externalPalette == null) return src;

        Bitmap out = applyPalette(data.indexBitmap, externalPalette, data.basePalette);
    
        if (Utility.DebugMode2()) savePreview("final_", out, paletteDir, paletteIndex);
    
        src.recycle();
        data.indexBitmap.recycle();

        return out;
    }
    
    public static Bitmap applyShadow(Bitmap src) {
    
        int w = src.getWidth();
        int h = src.getHeight();
    
        // altura extra só para a sombra
        int shadowHeight = h / 2;
    
        Bitmap out = Bitmap.createBitmap(
                w,
                h + shadowHeight,
                Bitmap.Config.ARGB_8888
        );
    
        Canvas canvas = new Canvas(out);
    
        // 1️⃣ desenha sprite normal
        canvas.drawBitmap(src, 0, 0, null);
    
        // 2️⃣ prepara paint da sombra
        Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    
        // deixa cinza escuro
        ColorMatrix cm = new ColorMatrix(new float[]{
                0.3f, 0.3f, 0.3f, 0, 0,
                0.3f, 0.3f, 0.3f, 0, 0,
                0.3f, 0.3f, 0.3f, 0, 0,
                0,    0,    0,    0.4f, 0
        });
    
        paint.setColorFilter(new ColorMatrixColorFilter(cm));
    
        // 3️⃣ matriz para inverter verticalmente
        Matrix m = new Matrix();
        m.postScale(1, -1);
        m.postTranslate(0, h * 2);
    
        // 4️⃣ desenha sombra abaixo
        canvas.save();
        canvas.translate(0, h + shadowHeight / 2);
        canvas.drawBitmap(src, m, paint);
        canvas.restore();
    
        return out;
    }
    
    /* ===================== PNG INDEXADO ===================== */

    private static class PngIndexData {
        int width;
        int height;
        int[] palette;
        int[] indices;
    }

    private static PngIndexData parsePngIndexed(byte[] data) throws IOException {
    
        if (data.length < 24) return null;
    
        byte[] pngSig = {(byte)0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A};
        for (int i=0;i<8;i++) if (data[i]!=pngSig[i]) return null;
    
        DataInputStream dis = new DataInputStream(new ByteArrayInputStream(data));
        dis.skipBytes(8);
    
        int width=0, height=0, bitDepth=0, colorType=-1;
        int[] palette=null;
        byte[] trns=null;
        List<byte[]> idat = new ArrayList<>();
    
        while (dis.available() > 0) {
            int len = dis.readInt();
            byte[] type = new byte[4];
            dis.readFully(type);
            String t = new String(type, "ASCII");
    
            byte[] chunk = new byte[len];
            dis.readFully(chunk);
            dis.readInt(); // CRC
    
            if (t.equals("IHDR")) {
                width  = readIntBE(chunk,0);
                height = readIntBE(chunk,4);
                bitDepth = chunk[8] & 0xFF;
                colorType = chunk[9] & 0xFF;
                if (colorType != 3) return null;
            }
            else if (t.equals("PLTE")) {
                int colors = chunk.length/3;
                palette = new int[colors];
                for (int i=0;i<colors;i++) {
                    int r=chunk[i*3]&0xFF;
                    int g=chunk[i*3+1]&0xFF;
                    int b=chunk[i*3+2]&0xFF;
                    palette[i]=0xFF000000|(r<<16)|(g<<8)|b;
                }
            }
            else if (t.equals("tRNS")) {
                trns = chunk;
            }
            else if (t.equals("IDAT")) {
                idat.add(chunk);
            }
            else if (t.equals("IEND")) {
                break;
            }
        }
    
        if (palette==null || idat.isEmpty()) return null;
    
        if (trns!=null) {
            for (int i=0;i<trns.length && i<palette.length;i++) {
                palette[i]=(trns[i]&0xFF)<<24 | (palette[i]&0x00FFFFFF);
            }
        }
    
        ByteArrayOutputStream baos = new ByteArrayOutputStream();
        for (byte[] c : idat) baos.write(c);
    
        byte[] raw;
        try (InflaterInputStream inf = new InflaterInputStream(new ByteArrayInputStream(baos.toByteArray()))) {
            raw = inf.readAllBytes();
        }
    
        if (bitDepth!=1 && bitDepth!=2 && bitDepth!=4 && bitDepth!=8)
            throw new IOException("Unsupported bitDepth "+bitDepth);
    
        int stride = (width*bitDepth+7)/8;
        int[] indices = new int[width*height];
    
        byte[] prev = new byte[stride];
        byte[] curr = new byte[stride];
    
        int srcPos=0;
        int bpp = 1;
        int mask = (1<<bitDepth)-1;
    
        for (int y=0;y<height;y++) {
    
            int filter = raw[srcPos++] & 0xFF;
    
            Arrays.fill(curr, (byte)0);
            System.arraycopy(raw, srcPos, curr, 0, stride);
            srcPos += stride;
    
            switch (filter) {
    
                case 0: break;
    
                case 1:
                    for (int i=bpp;i<stride;i++)
                        curr[i]=(byte)((curr[i]+curr[i-bpp])&0xFF);
                    break;
    
                case 2:
                    for (int i=0;i<stride;i++)
                        curr[i]=(byte)((curr[i]+prev[i])&0xFF);
                    break;
    
                case 3:
                    for (int i=0;i<stride;i++) {
                        int left = i>=bpp ? curr[i-bpp]&0xFF : 0;
                        int up   = prev[i]&0xFF;
                        curr[i]=(byte)((curr[i]+((left+up)>>1))&0xFF);
                    }
                    break;
    
                case 4:
                    for (int i=0;i<stride;i++) {
                        int a = i>=bpp ? curr[i-bpp]&0xFF : 0;
                        int b = prev[i]&0xFF;
                        int c = i>=bpp ? prev[i-bpp]&0xFF : 0;
    
                        int p = a+b-c;
                        int pa=Math.abs(p-a);
                        int pb=Math.abs(p-b);
                        int pc=Math.abs(p-c);
    
                        int pr = pa<=pb && pa<=pc ? a : (pb<=pc ? b : c);
                        curr[i]=(byte)((curr[i]+pr)&0xFF);
                    }
                    break;
    
                default:
                    throw new IOException("Unsupported filter "+filter);
            }
    
            int bitPos=0;
            for (int x=0;x<width;x++) {
                int byteIndex = bitPos/8;
                int shift = 8-bitDepth-(bitPos%8);
                indices[y*width+x]=(curr[byteIndex]>>shift)&mask;
                bitPos+=bitDepth;
            }
    
            System.arraycopy(curr,0,prev,0,stride);
        }
    
        PngIndexData out = new PngIndexData();
        out.width=width;
        out.height=height;
        out.palette=palette;
        out.indices=indices;
    
        return out;
    }

    private static int readIntBE(byte[] b, int off) {
        return ((b[off] & 0xFF) << 24) | ((b[off + 1] & 0xFF) << 16) |
                ((b[off + 2] & 0xFF) << 8) | (b[off + 3] & 0xFF);
    }

    /* ===================== INDEX EXISTENTE ===================== */
    private static class IndexData {
        Bitmap indexBitmap;
        int[] basePalette;
        int colorCount;
    }

    private static IndexData createIndex(  
            Bitmap src,  
            File paletteDir,  
            int paletteIndex  
    ) throws IOException {  
          
        int w = src.getWidth();  
        int h = src.getHeight();  
    
        int[] pixels = new int[w * h];  
        src.getPixels(pixels, 0, w, 0, 0, w, h);  
    
        LinkedHashMap<Integer, Integer> map = new LinkedHashMap<>();  
        int[] indexPixels = new int[pixels.length];  
    
        for (int i = 0; i < pixels.length; i++) {  
            int color = pixels[i] & 0x00FFFFFF;  
              
            int pixel = pixels[i];  
            int alpha = (pixel >>> 24) & 0xFF;  
            int rgb = pixel & 0x00FFFFFF;  
              
            Integer idx = map.get(rgb);  
            if (idx == null) {  
                idx = map.size();  
                map.put(rgb, idx);  
            }  
              
            indexPixels[i] = encodeIndex(idx) | (alpha << 24);  
        }  
          
        File f = new File(paletteDir, "base_palette_" + paletteIndex + ".png");  
          
        int colorCount = 0;  
        int[] basePalette = null;  
        if (!f.exists()) {
            colorCount = map.size();  
            basePalette = new int[colorCount];  
      
            for (Map.Entry<Integer, Integer> e : map.entrySet()) {  
                basePalette[e.getValue()] = 0xFF000000 | e.getKey();  
            }  
      
            savePalette(basePalette, f, paletteIndex);  
        }
          
        Bitmap indexBmp = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);  
        indexBmp.setPixels(indexPixels, 0, w, 0, 0, w, h);  
    
        IndexData data = new IndexData();  
        data.indexBitmap = indexBmp;  
        data.basePalette = null /*basePalette*/;  
        data.colorCount = colorCount;  
    
        return data;  
    }  
    
    /* ===================== PALETA ===================== */
    private static void savePalette(
            int[] palette,
            File f,
            int index
    ) throws IOException {

        if (!f.getParentFile().exists()) f.getParentFile().mkdirs();
        if (f.exists()) return;

        final int cols = 256;
        int rows = (int) Math.ceil(palette.length / (float) cols);

        Bitmap bmp = Bitmap.createBitmap(cols, rows, Bitmap.Config.ARGB_8888);

        int[] pixels = new int[cols * rows];
        Arrays.fill(pixels, 0x00000000);
        for (int i = 0; i < palette.length; i++) {
            pixels[i] = palette[i];
        }

        bmp.setPixels(pixels, 0, cols, 0, 0, cols, rows);

        try (FileOutputStream fos = new FileOutputStream(f)) {
            bmp.compress(Bitmap.CompressFormat.PNG, 100, fos);
        }
        bmp.recycle();
    }
    
    private static int[] loadPalette(File dir, int index) throws IOException {
        return loadPalette(dir, "_" + String.valueOf(index));
    }

    private static int[] loadPalette(File dir, String index) throws IOException {
        File txt = new File(dir, "palette" + index + ".txt");
        if (txt.exists()) return loadTextPalette(txt);

        File png = new File(dir, "palette" + index + ".png");
        if (png.exists()) return loadPaletteFromPng(dir, index, "");

        File act = new File(dir, "palette" + index + ".act");
        if (act.exists()) {
            int[] pal = loadActPalette(act);
            saveActAsText(pal, txt);
            return pal;
        }

        return null;
    }
    
    private static int[] loadActPalette(File actFile) throws IOException {
    
        byte[] data = new byte[(int) actFile.length()];
        try (FileInputStream fis = new FileInputStream(actFile)) {
            if (fis.read(data) != data.length) {
                throw new IOException("Error reading ACT");
            }
        }
    
        if (data.length < 768)
            throw new IOException("ACT inválido");
    
        int colors = 256;
    
        if (data.length >= 770) {
            int declared = ((data[768] & 0xFF) << 8) | (data[769] & 0xFF);
            if (declared > 0 && declared <= 256)
                colors = declared;
        }
    
        int[] palette = new int[colors];
    
        for (int i = 0; i < colors; i++) {
            int r = data[i * 3] & 0xFF;
            int g = data[i * 3 + 1] & 0xFF;
            int b = data[i * 3 + 2] & 0xFF;
    
            // inverter aqui: último índice vira primeiro
            palette[colors - 1 - i] = 0xFF000000 | (r << 16) | (g << 8) | b;
        }
    
        return palette;
    }
    
    /* ===================== APLICAÇÃO ===================== */
    private static Bitmap applyPalette(  
            Bitmap indexMap,  
            int[] palette,  
            int[] basePalette  
    ) {  
        int w = indexMap.getWidth();  
        int h = indexMap.getHeight();  
      
        int[] pixels = new int[w * h];  
        indexMap.getPixels(pixels, 0, w, 0, 0, w, h);  
      
        for (int i = 0; i < pixels.length; i++) {  
            int pixel = pixels[i];  
            int alpha = (pixel >>> 24) & 0xFF;  
      
            int idx = decodeIndex(pixel);  
            if (idx < palette.length) {  
                pixels[i] = (alpha << 24) | (palette[idx] & 0x00FFFFFF);  
            } else if (basePalette != null) {  
                // fallback seguro  
                int base = basePalette[Math.min(idx, basePalette.length - 1)];  
                pixels[i] = (alpha << 24) | (base & 0x00FFFFFF);  
            }  
        }  
      
        Bitmap out = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);  
        out.setPixels(pixels, 0, w, 0, 0, w, h);  
        return out;  
    }
                    
    private static Bitmap applyActPalette(int[] indices, int w, int h, int[] actPalette) {
    
        int[] pixels = new int[w * h];
    
        for (int i = 0; i < pixels.length; i++) {
    
            int idx = indices[i];
    
            if (idx <= 0 || idx >= actPalette.length) {
                pixels[i] = 0x00000000;
            } else {
                pixels[i] = 0xFF000000 | (actPalette[idx] & 0x00FFFFFF);
            }
        }
    
        Bitmap bmp = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        bmp.setPixels(pixels, 0, w, 0, 0, w, h);
        return bmp;
    }

    private static void saveActAsText(int[] palette, File txtFile) throws IOException {
        if (!txtFile.getParentFile().exists()) txtFile.getParentFile().mkdirs();
        try (PrintWriter pw = new PrintWriter(new FileWriter(txtFile))) {
            for (int i = 0; i < palette.length; i++) {
                int c = palette[i];
                int r = (c >> 16) & 0xFF;
                int g = (c >> 8) & 0xFF;
                int b = c & 0xFF;
                pw.printf("%d: %02X%02X%02X%n", i, r, g, b);
            }
        }
    }

    private static int[] loadTextPalette(File txtFile) throws IOException {
        List<Integer> list = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(txtFile))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] parts = line.split(":");
                if (parts.length != 2) continue;
                String hex = parts[1].trim();
                int rgb = Integer.parseInt(hex, 16);
                list.add(0xFF000000 | rgb);
            }
        }
        int[] palette = new int[list.size()];
        for (int i = 0; i < palette.length; i++) palette[i] = list.get(i);
        return palette;
    }

    private static int[] loadPaletteFromPng(File dir, String index, String str) {
        File f = new File(dir, str + "palette" + index + ".png");
        if (!f.exists()) return null;
        Bitmap bmp = BitmapFactory.decodeFile(f.getAbsolutePath());
        if (bmp == null) return null;

        int w = bmp.getWidth();
        int h = bmp.getHeight();
        int[] pal = new int[w * h];
        bmp.getPixels(pal, 0, w, 0, 0, w, h);
        bmp.recycle();

        for (int i = 0; i < pal.length; i++) pal[i] |= 0xFF000000;
        return pal;
    }

    private static void savePreview(String prefix, Bitmap bmp, File paletteDir, int paletteIndex) throws IOException {
        if (!paletteDir.exists()) paletteDir.mkdirs();
        File f = new File(paletteDir, prefix + "preview_" + paletteIndex + ".png");
        try (FileOutputStream fos = new FileOutputStream(f)) {
            bmp.compress(Bitmap.CompressFormat.PNG, 100, fos);
        }
    }
    
    private static int encodeIndex(int idx) {  
        int r = (idx >> 16) & 0xFF;  
        int g = (idx >> 8) & 0xFF;  
        int b = idx & 0xFF;  
        return (r << 16) | (g << 8) | b;  
    }  
      
    private static int decodeIndex(int pixel) {  
        return ((pixel >> 16) & 0xFF) << 16 |  
               ((pixel >> 8) & 0xFF) << 8 |  
               (pixel & 0xFF);  
    }

    private static class PaletteConfig {
        boolean useGlobal;
        Set<String> excluded = new HashSet<>();
    }
    
    private static PaletteConfig loadPaletteConfig(File paletteDir) {
        PaletteConfig cfg = new PaletteConfig();
        File f = new File(paletteDir, "palette_config.ini");
        if (!f.exists()) {
            Utility.createFileIfNotExists(paletteDir, "palette_config.ini", "use_global_palette=false\n" +
            "exclude=1,-1");
            return cfg;
        }
    
        try (BufferedReader br = new BufferedReader(new FileReader(f))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
    
                String[] kv = line.split("=", 2);
                if (kv.length != 2) continue;
    
                String key = kv[0].trim();
                String value = kv[1].trim();
    
                if (key.equalsIgnoreCase("use_global_palette")) {
                    cfg.useGlobal = value.equalsIgnoreCase("true");
                } else if (key.equalsIgnoreCase("exclude")) {
                    String[] names = value.split(",");
                    for (String name : names) cfg.excluded.add(name.trim());
                }
            }
        } catch (IOException ignored) {}
        return cfg;
    }
}