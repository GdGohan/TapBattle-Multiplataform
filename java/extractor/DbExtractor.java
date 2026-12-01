package com.zue.gd.util;

import java.io.*;
import java.nio.charset.Charset;

import org.apache.poi.poifs.filesystem.*;

public final class DbExtractor {

private DbExtractor() {}  

// =========================================================  
// API pública  
// =========================================================  
public static void process(String pacName,  
                           String index,  
                           byte[] src,  
                           int dataPos,  
                           int dataSize,  
                           File outDir) throws Exception {  

    if (!outDir.exists()) outDir.mkdirs();  

    byte[] data = new byte[dataSize];  
    System.arraycopy(src, dataPos, data, 0, dataSize);  

    extractDb(data, new File(outDir, index + ".db"));  
}  

// =========================================================  
// Core  
// =========================================================  
private static void extractDb(byte[] data, File baseOut) throws Exception {  

    try (ByteArrayInputStream bais = new ByteArrayInputStream(data);  
         POIFSFileSystem fs = new POIFSFileSystem(bais)) {  

        DirectoryNode root = fs.getRoot();  

        File rootDir = new File(baseOut.getAbsolutePath() + "_streams");  
        if (!rootDir.exists()) rootDir.mkdirs();  

        dumpDirectory(root, rootDir);  
    }  
}  

// =========================================================  
// Dump recursivo  
// =========================================================  
private static void dumpDirectory(DirectoryNode dir, File outDir) throws Exception {  

    for (Entry entry : dir) {  

        if (entry instanceof DirectoryNode) {  

            DirectoryNode sub = (DirectoryNode) entry;  
            File subDir = new File(outDir, sanitize(sub.getName()));  
            if (!subDir.exists()) subDir.mkdirs();  

            dumpDirectory(sub, subDir);  
        }  
        else if (entry instanceof DocumentNode) {  

            DocumentNode doc = (DocumentNode) entry;  
            File outFile = new File(outDir, sanitize(doc.getName()));  

            extractDocument(doc, outFile);  
        }  
    }  
}  

// =========================================================  
// Extrai um stream  
// =========================================================  
private static void extractDocument(DocumentNode doc, File outFile)  
        throws Exception {  

    byte[] data;  

    try (DocumentInputStream dis = new DocumentInputStream(doc)) {  
        data = new byte[doc.getSize()];  
        dis.readFully(data);  
    }  

    // salva bin cru  
    try (FileOutputStream fos = new FileOutputStream(outFile)) {  
        fos.write(data);  
    }  

    // tenta extrair imagens reais  
    extractEmbeddedAssets(data, outFile.getParentFile(), outFile.getName());  

    // tenta texto  
    tryGenerateTxt(data, outFile);  
}  

// =========================================================  
// Extração de assets embutidos  
// =========================================================  
private static void extractEmbeddedAssets(byte[] data, File dir, String baseName)  
        throws IOException {  

    int off;  

    // JPEG  
    off = findSignature(data, new byte[]{(byte)0xFF,(byte)0xD8});  
    if (off >= 0) {  
        saveSlice(data, off, data.length - off,  
                new File(dir, baseName + ".jpg"));  
        return;  
    }  

    // PNG  
    off = findSignature(data, new byte[]{(byte)0x89,0x50,0x4E,0x47});  
    if (off >= 0) {  
        saveSlice(data, off, data.length - off,  
                new File(dir, baseName + ".png"));  
        return;  
    }  

    // BMP  
    off = findSignature(data, new byte[]{0x42,0x4D});  
    if (off >= 0) {  
        saveSlice(data, off, data.length - off,  
                new File(dir, baseName + ".bmp"));  
        return;  
    }  

    // PSD  
    off = findSignature(data, new byte[]{0x38,0x42,0x50,0x53});  
    if (off >= 0) {  
        saveSlice(data, off, data.length - off,  
                new File(dir, baseName + ".psd"));  
    }  
}  

// =========================================================  
// Texto (Shift_JIS)  
// =========================================================  
private static void tryGenerateTxt(byte[] data, File binFile) {  

    int printable = 0;  
    for (byte b : data) {  
        int c = b & 0xFF;  
        if (c == 0x09 || c == 0x0A || c == 0x0D ||  
            (c >= 0x20 && c <= 0x7E))  
            printable++;  
    }  

    if (printable < data.length * 0.6)  
        return;  

    File txt = new File(binFile.getParentFile(),  
            binFile.getName() + ".txt");  

    try (OutputStreamWriter w =  
                 new OutputStreamWriter(  
                         new FileOutputStream(txt),  
                         Charset.forName("Shift_JIS"))) {  
        w.write(new String(data, Charset.forName("Shift_JIS")));  
    }  
    catch (Exception ignored) {}  
}  

// =========================================================  
// Utils  
// =========================================================  
private static int findSignature(byte[] data, byte[] sig) {  
    outer:  
    for (int i = 0; i <= data.length - sig.length; i++) {  
        for (int j = 0; j < sig.length; j++) {  
            if (data[i + j] != sig[j])  
                continue outer;  
        }  
        return i;  
    }  
    return -1;  
}  

private static void saveSlice(byte[] data, int off, int len, File out)  
        throws IOException {  
    try (FileOutputStream fos = new FileOutputStream(out)) {  
        fos.write(data, off, len);  
    }  
}  

private static String sanitize(String s) {  
    return s.replaceAll("[\\\\/:*?\"<>|]", "_");  
}

}