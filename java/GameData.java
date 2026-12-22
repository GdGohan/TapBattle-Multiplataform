package com.gdgohan.tapbattle.apk;

import android.os.Environment;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.util.ArrayList;
import org.apache.http.protocol.HTTP;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.Arrays;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.BufferedReader;
import java.io.FileWriter;
import java.util.Collections;
import java.util.Map;
import java.util.HashMap;
import android.widget.Toast;
import java.util.Comparator;
import java.util.List;
import java.io.DataInputStream;
import java.io.ByteArrayInputStream;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;
import com.gdgohan.tapbattle.apk.build.*;
import com.zue.gd.util.*;

public class GameData {
    /** true se o ultimo Init(byte[]) guardou referencia ao buffer de origem (video com alfa): o chamador nao pode liberar. */
    public boolean keepsSource;
    public static final int SOUND_MAX = 30;
    public static final int TYPE_ACT = 1;
    public static final int TYPE_BIN = 2;
    public static final int TYPE_CNV = 0;
    public static final int TYPE_DAC = 3;
    public static final int TYPE_MAX = 4;
    protected String NAME;
    public String SUB; // subforma (pasta dentro do pac) carregada por InitSub, ou null
    public byte[][] data = new byte[4][];
    public int iSoundCount = 0;
    /** se_NNN.ogg que vieram dentro do pac/pasta do char: substituem o da pasta principal. */
    public final java.util.HashMap<Integer, byte[]> charSe = new java.util.HashMap<Integer, byte[]>();
    public ArrayList<AndroidGLTexture> imageList = new ArrayList<>();
    public short[] piGameData = null;
    /**
     * Formato de TIME/SE do .dac (getData(3)): o proprio binario do dac declara. Se terminar com o rodape "tfm"+2
     * (4 bytes: 't','f','m',2), TIME/SE usam 1 byte (0..254) ou 0xFF + 2 bytes little-endian (255..65535).
     * Sem o rodape (pac original) o byte e sempre o valor (0..255). Vale para qualquer fonte: pac, zip, pasta do Dump.
     */
    private byte[] fmtArr = null;
    private boolean fmtVal = false;
    public boolean isExpandedTime() {
        byte[] d = this.data[TYPE_DAC];
        if (d != fmtArr) {
            fmtArr = d;
            int n = d == null ? 0 : d.length;
            fmtVal = n >= 4 && d[n - 4] == 't' && d[n - 3] == 'f' && d[n - 2] == 'm' && d[n - 1] == 2;
        }
        return fmtVal;
    }
    public int[] piGameDataPos = null;
    public int[] piGameDataXSize = null;
    public int[] piGameDataYSize = null;
    public byte[][] sound = new byte[30][];
    public SpriteData sprite = null;
    public static List<byte[]> obj = new ArrayList<>();
    public static List<byte[]> mtl = new ArrayList<>();
    public static List<byte[]> obj2 = new ArrayList<>();
    public static List<byte[]> mtl2 = new ArrayList<>();
    public List<AndroidGLModel.AndroidGLModelWithTransform> models = new ArrayList<>();
    public static GameData temp;
    public static SpriteData temp2;
    public static byte[] key1 = null;
    public static byte[] key2 = null;
    public int id = -1;
    public int imglistsize = 0;
    public int newimglistsize = 0;

    // ------------------------------------------------------------------------
    // Deteccao de formato: tudo delega ao FormatDetector (ponto unico).
    // Os nomes antigos foram mantidos para nao quebrar chamadores externos.
    // ------------------------------------------------------------------------

    public static boolean isGIF(byte[] data)  { return FormatDetector.isGIF(data); }
    public static boolean isAPNG(byte[] data) { return FormatDetector.isAPNG(data); }
    public static boolean isVideo(byte[] data) { return FormatDetector.isVideo(data); }

    /** Qualquer coisa que o AndroidGLTexture sabe carregar: png, apng, jpg, webp, gif, mp4, webm. */
    public static boolean isTexture(byte[] data) { return FormatDetector.isTexture(data); }

    /**
     * Entrada de pac: vale se a tag de 3 letras for "png" OU se o conteudo (a fatia
     * [off, off+len)) for reconhecido pelo detector. Antes o conteudo era checado no pac
     * INTEIRO (bArr), o que nunca casava para GIF/APNG dentro de pac.
     */
    private static boolean isTextureEntry(byte[] b, int tag, int off, int len) {
        if (tag >= 0 && tag + 2 < b.length && b[tag] == 112 && b[tag + 1] == 110 && b[tag + 2] == 103) return true; // "png"
        return FormatDetector.isTexture(b, off, len);
    }

    public static class SpriteData {
        public ArrayList<AndroidGLTexture> _imageList = new ArrayList<>();
        public byte[][] pData = new byte[1][];
        public List<AndroidGLModel.AndroidGLModelWithTransform> models2 = new ArrayList<>();
        public int id = -1;
        /** true se o ultimo Init(byte[]) guardou referencia ao buffer (video com alfa): o chamador nao pode liberar. */
        public boolean keepsSource;

        public ArrayList<AndroidGLTexture> getImageList() {
            return _imageList;
        }

        public void Clear(GlobalWork globalWork) {
            if (this.pData != null) {
                for (int i = 0; i < this.pData.length; i++) {
                    this.pData[i] = null;
                }
            }
            for (int i2 = 0; i2 < this._imageList.size(); i2++) {
                this._imageList.get(i2).Dispose(globalWork.gl);
            }
            this._imageList.clear();
            models2.clear();
        }

    public void Dispose(GlobalWork globalWork) {
            Clear(globalWork);
            this.pData = null;
            this._imageList = null;
            temp2 = null;
        }

        public boolean Init(GlobalWork globalWork, int i, ByteBuffer byteBuffer) {
            return false;
        }

        public boolean Init(GlobalWork globalWork, byte[] bArr) {
            try {
                Clear(globalWork);
                this.keepsSource = false;
                if (bArr == null) {
                    return false;
                }
                int i = (bArr[0] & 255) + ((bArr[1] & 255) << 8);
                for (int i2 = 0; i2 < i; i2++) {
                    int i3 = (i2 << 4) + 2;
                    int i4 = (bArr[i3] & 255) + ((bArr[i3 + 1] & 255) << 8) + ((bArr[i3 + 2] & 255) << 16) + ((bArr[i3 + 3] & 255) << 24);
                    int i5 = (bArr[i3 + 4] & 255) + ((bArr[i3 + 5] & 255) << 8) + ((bArr[i3 + 6] & 255) << 16) + ((bArr[i3 + 7] & 255) << 24);
                    int i6 = (i << 4) + 2 + i4;
                    int i7 = i3 + 8;
                    if (isTextureEntry(bArr, i7, i6, i5)
                            || (bArr[i7] == 103 && bArr[i7 + 1] == 105 && bArr[i7 + 2] == 102)) { // tag "gif"
                        if (FormatDetector.isVideo(FormatDetector.detect(bArr, i6, i5))) this.keepsSource = true; // video com alfa le o buffer depois
                        AndroidGLTexture androidGLTexture = new AndroidGLTexture();
                        if (!androidGLTexture.loadTexture(globalWork.gl, bArr, i6, i5, true, id)) {
                            return false;
                        }
                        this._imageList.add(androidGLTexture);
                    } else if (bArr[i7] == 98 && bArr[i7 + 1] == 105 && bArr[i7 + 2] == 110) {
                        this.pData[0] = new byte[i5];
                        System.arraycopy(bArr, i6, this.pData[0], 0, i5);
                    }
                }
                return true;
            } catch (Exception e) {
                return false;
            }
        }

        public boolean Init(GlobalWork globalWork, int i, byte[] bArr) {
            try {
                Clear(globalWork);
                if (bArr == null) {
                    return false;
                }
                int i2 = (bArr[i] & 255) | ((bArr[i + 1] & 255) << 8);
                for (int i3 = 0; i3 < i2; i3++) {
                    int i4 = (i3 << 4) + i + 2;
                    int i5 = (bArr[i4 + 4] & 255) | ((bArr[i4 + 5] & 255) << 8) | ((bArr[i4 + 6] & 255) << 16) | ((bArr[i4 + 7] & 255) << 24);
                    int i6 = (i2 << 4) + 2 + i + ((bArr[i4] & 255) | ((bArr[i4 + 1] & 255) << 8) | ((bArr[i4 + 2] & 255) << 16) | ((bArr[i4 + 3] & 255) << 24));
                    int i7 = i4 + 8;
                    if (isTextureEntry(bArr, i7, i6, i5)) {
                        AndroidGLTexture androidGLTexture = new AndroidGLTexture();
                        if (!androidGLTexture.loadTexture(globalWork.gl, bArr, i6, i5, true, id)) {
                            return false;
                        }
                        this._imageList.add(androidGLTexture);
                    } else if (bArr[i7] == 98 && bArr[i7 + 1] == 105 && bArr[i7 + 2] == 110) {
                        this.pData[0] = new byte[i5];
                        System.arraycopy(bArr, i6, this.pData[0], 0, i5);
                    }
                }
                return true;
            } catch (Exception e) {
                return false;
            }
        }

        public boolean Init(GlobalWork globalWork, File folder) {
            try {
                Clear(globalWork);
                File[] files = folder.listFiles();
                if (files == null) return false;
                Arrays.sort(files, new Comparator<File>() {
                    @Override public int compare(File a, File b) {
                        return a.getName().compareTo(b.getName());
                    }
                });
                for (File f : files) {
                    if (f.isDirectory()) continue;
                    String name = f.getName().toLowerCase();
                    byte[] fileBytes = GameData.fileToBytes(f);
                    if (FormatDetector.isTexture(fileBytes)) {
                        AndroidGLTexture texture = new AndroidGLTexture();
                        if (!texture.loadTexture(globalWork.gl, fileBytes, 0, fileBytes.length, true, id)) {
                            return false;
                        }
                        this._imageList.add(texture);
                    } else if (name.endsWith(".bin")) {
                        this.pData[0] = new byte[fileBytes.length];
                        System.arraycopy(fileBytes, 0, this.pData[0], 0, fileBytes.length);
                    }
                }
                return true;
            } catch (Exception e) {
                e.printStackTrace();
                Utility.showToast(String.valueOf(e.getMessage()));
                return false;
            }
        }

        public boolean InitZip(GlobalWork globalWork, ByteArrayInputStream sprZip) {
            try {
                Clear(globalWork);

                try (ZipInputStream zis = new ZipInputStream(sprZip)) {

                    List<ZipEntry> entries = new ArrayList<>();
                    Map<String, byte[]> entryData = new HashMap<>();

                    ZipEntry e;

                    while ((e = zis.getNextEntry()) != null) {
                        if (e.isDirectory()) continue;

                        byte[] data = BuildBinary.readAllBytes(zis);
                        entries.add(e);
                        entryData.put(e.getName(), data);
                    }

                    // 2. Ordene as entradas pelo nome (ignore case)
                    Collections.sort(entries, new Comparator<ZipEntry>() {
                        @Override
                        public int compare(ZipEntry a, ZipEntry b) {
                            return a.getName().compareToIgnoreCase(b.getName());
                        }
                    });

                    for (ZipEntry entry : entries) {
                        if (entry.isDirectory()) continue;

                        String name = entry.getName().toLowerCase();
                        byte[] fileBytes = BuildBinary.readAllBytes(zis);

                        if (FormatDetector.isTexture(fileBytes)) {

                            AndroidGLTexture texture = new AndroidGLTexture();
                            if (!texture.loadTexture(globalWork.gl, fileBytes, 0, fileBytes.length, true, id)) {
                                return false;
                            }
                            this._imageList.add(texture);

                        } else if (name.endsWith(".bin.txt")) {
                            ByteArrayInputStream ba = new ByteArrayInputStream(fileBytes);
                            byte[] data = SprBuilder.buildBinFromText(ba);
                            this.pData[0] = Arrays.copyOf(data, data.length);
                        } else if (name.endsWith(".bin")) {
                            this.pData[0] = Arrays.copyOf(fileBytes, fileBytes.length);
                        }
                    }
                }

                return true;

            } catch (Exception e) {
                e.printStackTrace();
                Utility.showToast(String.valueOf(e.getMessage()));
                return false;
            }
        }

    private boolean contains(List<byte[]> list, byte[] data) {
            for (byte[] b : list) {
                if (Arrays.equals(b, data)) return true;
            }
            return false;
        }

        public byte[] getData() {
            return this.pData[0];
        }

        public byte[] getData(int i) {
            return this.pData[i];
        }

        public int getImage(int i) {
            AndroidGLTexture androidGLTexture;
            if (i < 0 || i >= this._imageList.size() || (androidGLTexture = this._imageList.get(i)) == null) {
                return 0;
            }
            return androidGLTexture.GetImage();
        }

        public int getImageHeight(int i) {
            AndroidGLTexture androidGLTexture;
            if (i < 0 || i >= this._imageList.size() || (androidGLTexture = this._imageList.get(i)) == null) {
                return 1;
            }
            return androidGLTexture.GetHeight();
        }

        public int getImageWidth(int i) {
            AndroidGLTexture androidGLTexture;
            if (i < 0 || i >= this._imageList.size() || (androidGLTexture = this._imageList.get(i)) == null) {
                return 1;
            }
            return androidGLTexture.GetWidth();
        }
    }

    private boolean binCnv(byte[] bArr, int i, int i2) {
        releaseTables();
        try {
            this.piGameData = new short[i2];
            for (int i3 = 0; i3 < i2; i3++) {
                this.piGameData[i3] = (short) (bArr[i + i3] & 255);
            }
            int i4 = (this.piGameData[1] << 8) | this.piGameData[0];
            this.piGameDataPos = new int[i4];
            this.piGameDataXSize = new int[i4];
            this.piGameDataYSize = new int[i4];
            for (int i5 = 0; i5 < i4; i5++) {
                int i6 = (i5 * 8) + 2;
                this.piGameDataPos[i5] = (this.piGameData[i6 + 3] << 24) | (this.piGameData[i6 + 2] << 16) | (this.piGameData[i6 + 1] << 8) | this.piGameData[i6 + 0];
                int i7 = i6 + 4;
                this.piGameDataXSize[i5] = (this.piGameData[i7 + 1] << 8) | this.piGameData[i7 + 0];
                int i8 = i7 + 2;
                this.piGameDataYSize[i5] = (this.piGameData[i8 + 1] << 8) | this.piGameData[i8 + 0];
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    private boolean binCnv(int i, byte[] bArr, int i2, int i3) {
        releaseTables();
        try {
            this.piGameData = new short[i3];
            for (int i4 = 0; i4 < i3; i4++) {
                this.piGameData[i4] = (short) (bArr[i2 + i4] & 255);
            }
            int i5 = this.piGameData[0] | (this.piGameData[1] << 8);
            this.piGameDataPos = new int[i5];
            this.piGameDataXSize = new int[i5];
            this.piGameDataYSize = new int[i5];
            for (int i6 = 0; i6 < i5; i6++) {
                int i7 = (i6 << 3) + 2;
                this.piGameDataPos[i6] = (this.piGameData[i7 + 3] << 24) | (this.piGameData[i7 + 2] << 16) | (this.piGameData[i7 + 1] << 8) | this.piGameData[i7];
                int i8 = i7 + 4;
                this.piGameDataXSize[i6] = (this.piGameData[i8 + 1] << 8) | this.piGameData[i8];
                int i9 = i8 + 2;
                this.piGameDataYSize[i6] = this.piGameData[i9] | (this.piGameData[i9 + 1] << 8);
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    /** Solta as tabelas do bin. No port C (sem GC) devolve a memoria: cada InitGameData refazia ~170 KB sem liberar a anterior.
     *  Seguro porque ninguem guarda alias delas (todo acesso e via gd.piGameData[...]). */
    protected void releaseTables() {
        Utility.freeArray(this.piGameData);
        Utility.freeArray(this.piGameDataPos);
        Utility.freeArray(this.piGameDataXSize);
        Utility.freeArray(this.piGameDataYSize);
        this.piGameData = null;
        this.piGameDataPos = null;
        this.piGameDataXSize = null;
        this.piGameDataYSize = null;
    }

    public void Dispose(GlobalWork globalWork) {
        releaseTables();
        if (this.sprite != null) {
            this.sprite.Dispose(globalWork);
            this.sprite = null;
        }
        for (int i = 0; i < this.data.length; i++) {
            this.data[i] = null;
        }
        for (int i2 = 0; i2 < this.imageList.size(); i2++) {
            this.imageList.get(i2).Dispose(globalWork.gl); // tambem libera o MediaPlayer se for video
        }
        this.imageList.clear();
        this.iSoundCount = 0;
        charSe.clear();
        for (int i3 = 0; i3 < this.sound.length; i3++) {
            this.sound[i3] = null;
        }
        models.clear();
        temp = null;
    }

    public boolean Init(GlobalWork globalWork, byte[] bArr, int i, int i2) {
        if (false /* forcado publico */) {
            Dispose(globalWork);
            if (bArr == null) {
                return false;
            }
            int i3 = (bArr[0] & 255) | ((bArr[1] & 255) << 8);
            for (int i4 = 0; i4 < i3; i4++) {
                int i5 = (i4 << 4) + 2;
                byte b = bArr[i5 + 4];
                byte b2 = bArr[i5 + 5];
                byte b3 = bArr[i5 + 6];
                byte b4 = bArr[i5 + 7];
                byte b5 = bArr[i5];
                byte b6 = bArr[i5 + 1];
                byte b7 = bArr[i5 + 2];
                byte b8 = bArr[i5 + 3];
                int i6 = i5 + 8;
                if (!decodeData(globalWork, bArr, ((b5 & 255) | ((b6 & 255) << 8) | ((b7 & 255) << 16) | ((b8 & 255) << 24)) + (i3 << 4) + 2, (b & 255) | ((b2 & 255) << 8) | ((b3 & 255) << 16) | ((b4 & 255) << 24), ((bArr[i6] & 255) << 24) | ((bArr[i6 + 1] & 255) << 16) | ((bArr[i6 + 2] & 255) << 8) | (bArr[i6 + 3] & 255), i, i2)) {
                    return false;
                }
            }
            return true;
        }
        byte[] bArr2;
        Dispose(globalWork);
        this.keepsSource = false;
        if (bArr == null) {
            return false;
        }
        int i3 = (bArr[0] & 255) + ((bArr[1] & 255) << 8);
        if ((i3 << 4) + 2 > bArr.length) return false;   // tabela maior que o buffer: nao e um pac
        for (int i4 = 0; i4 < i3; i4++) {
            int i5 = (i4 << 4) + 2;
            int i6 = (bArr[i5] & 255) + ((bArr[i5 + 1] & 255) << 8) + ((bArr[i5 + 2] & 255) << 16) + ((bArr[i5 + 3] & 255) << 24);
            int i7 = (bArr[i5 + 4] & 255) + ((bArr[i5 + 5] & 255) << 8) + ((bArr[i5 + 6] & 255) << 16) + ((bArr[i5 + 7] & 255) << 24);
            int i8 = (i3 << 4) + 2 + i6;
            int i9 = i5 + 8;
            // entrada fora do buffer (pac invalido/corrompido): no Java estourava ArrayIndexOutOfBounds e o chamador tratava como
            // falha; o port C nao checa limites e caia (versus 2v2: pre-carga do reserva no FormCache)
            if (i6 < 0 || i7 < 0 || i8 < 0 || i7 > bArr.length || i8 > bArr.length - i7) return false;
            if (isTextureEntry(bArr, i9, i8, i7)) {
                if ((i2 & 1) == 0) {
                    if (FormatDetector.isVideo(FormatDetector.detect(bArr, i8, i7))) this.keepsSource = true; // video com alfa le o buffer depois
                    AndroidGLTexture androidGLTexture = new AndroidGLTexture();
                    androidGLTexture.loadTexture(globalWork.gl, bArr, i8, i7, true, id);
                    this.imageList.add(androidGLTexture);
                } else {
                    continue;
                }
            } else if (bArr[i9] == 97 && bArr[i9 + 1] == 99 && bArr[i9 + 2] == 116) {
                if ((i2 & 2) != 0) {
                    continue;
                } else if (i != 1) {
                    this.data[1] = null;
                    this.data[1] = new byte[i7];
                    System.arraycopy(bArr, i8, this.data[1], 0, i7);
                } else if (!binCnv(bArr, i8, i7)) {
                    Dispose(globalWork);
                    return false;
                }
            } else if (bArr[i9] == 98 && bArr[i9 + 1] == 105 && bArr[i9 + 2] == 110) {
                if ((i2 & 4) != 0) {
                    continue;
                } else if (i != 2) {
                    this.data[2] = null;
                    this.data[2] = new byte[i7];
                    System.arraycopy(bArr, i8, this.data[2], 0, i7);
                } else if (!binCnv(bArr, i8, i7)) {
                    Dispose(globalWork);
                    return false;
                }
            } else if (bArr[i9] == 99 && bArr[i9 + 1] == 110 && bArr[i9 + 2] == 118) {
                if ((i2 & 8) != 0) {
                    continue;
                } else if (i != 0) {
                    this.data[0] = null;
                    this.data[0] = new byte[i7];
                    System.arraycopy(bArr, i8, this.data[0], 0, i7);
                } else if (!binCnv(bArr, i8, i7)) {
                    Dispose(globalWork);
                    return false;
                }
            } else if (bArr[i9] == 100 && bArr[i9 + 1] == 97 && bArr[i9 + 2] == 99) {
                if ((i2 & 16) != 0) {
                    continue;
                } else if (i != 3) {
                    this.data[3] = null;
                    this.data[3] = new byte[i7];
                    System.arraycopy(bArr, i8, this.data[3], 0, i7);
                } else if (!binCnv(bArr, i8, i7)) {
                    Dispose(globalWork);
                    return false;
                }
            } else if (bArr[i9] == 115 && bArr[i9 + 1] == 112 && bArr[i9 + 2] == 114) {
                if ((i2 & 32) == 0 && (bArr2 = new byte[i7]) != null) {
                    System.arraycopy(bArr, i8, bArr2, 0, i7);
                    if (this.sprite != null) {
                        this.sprite.Dispose(globalWork);
                        this.sprite = null;
                    }
                    this.sprite = new SpriteData();
                    this.sprite.id = id;
                    this.sprite.Init(globalWork, bArr2);
                    if (!this.sprite.keepsSource) Utility.freeArray(bArr2);   // port C (sem GC): copia temporaria da secao spr (MBs por lutador)
                }
            } else if (bArr[i9] == 119 && bArr[i9 + 1] == 97 && bArr[i9 + 2] == 118 && (i2 & 64) == 0) {
                this.sound[this.iSoundCount] = null;
                this.sound[this.iSoundCount] = new byte[i7];
                if (this.sound[this.iSoundCount] != null) {
                    System.arraycopy(bArr, i8, this.sound[this.iSoundCount], 0, i7);
                    this.iSoundCount++;
                }
            }
        }
        return true;
    }

    private boolean decodeData(GlobalWork globalWork, byte[] bArr, int i, int i2, int i3, int i4, int i5) {
        switch (i3) {
            case 1633907712:
                if ((i5 & 2) != 0) {
                    return true;
                }
                if (i4 != 1) {
                    this.data[1] = null;
                    this.data[1] = new byte[i2];
                    System.arraycopy(bArr, i, this.data[1], 0, i2);
                    return true;
                }
                if (binCnv(1, bArr, i, i2)) {
                    return true;
                }
                Dispose(globalWork);
                return false;
            case 1651076608:
                if ((i5 & 4) != 0) {
                    return true;
                }
                if (i4 != 2) {
                    this.data[2] = null;
                    this.data[2] = new byte[i2];
                    System.arraycopy(bArr, i, this.data[2], 0, i2);
                    return true;
                }
                if (binCnv(2, bArr, i, i2)) {
                    return true;
                }
                Dispose(globalWork);
                return false;
            case 1668183552:
                if ((i5 & 8) != 0) {
                    return true;
                }
                if (i4 != 0) {
                    this.data[0] = null;
                    this.data[0] = new byte[i2];
                    System.arraycopy(bArr, i, this.data[0], 0, i2);
                    return true;
                }
                if (binCnv(3, bArr, i, i2)) {
                    return true;
                }
                Dispose(globalWork);
                return false;
            case 1684103936:
                if ((i5 & 16) != 0) {
                    return true;
                }
                if (i4 != 3) {
                    this.data[3] = null;
                    this.data[3] = new byte[i2];
                    System.arraycopy(bArr, i, this.data[3], 0, i2);
                    return true;
                }
                if (binCnv(4, bArr, i, i2)) {
                    return true;
                }
                Dispose(globalWork);
                return false;
            case 1886283520:
                if ((i5 & 1) != 0) {
                    return true;
                }
                AndroidGLTexture androidGLTexture = new AndroidGLTexture();
                androidGLTexture.loadTexture(globalWork.gl, bArr, i, i2, true, id);
                this.imageList.add(androidGLTexture);
                return true;
            case 1936749056:
                if ((i5 & 32) != 0) {
                    return true;
                }
                if (this.sprite != null) {
                    this.sprite.Dispose(globalWork);
                    this.sprite = null;
                }
                if (i2 <= 0) {
                    return true;
                }
                this.sprite = new SpriteData();
                this.sprite.id = id;
                this.sprite.Init(globalWork, i, bArr);
                return true;
            case 2002875904:
                this.sound[this.iSoundCount] = null;
                this.sound[this.iSoundCount] = new byte[i2];
                if (this.sound[this.iSoundCount] == null) {
                    return true;
                }
                byte[][] bArr2 = this.sound;
                int i6 = this.iSoundCount;
                this.iSoundCount = i6 + 1;
                System.arraycopy(bArr, i, bArr2[i6], 0, i2);
                return true;
            default:
                // tag desconhecida: tenta pelo conteudo da fatia (png/gif/apng/jpg/webp/mp4/webm)
                if (FormatDetector.isTexture(bArr, i, i2)) decodeData(globalWork, bArr, i, i2, 1886283520, i4, i5);
                return true;
        }
    }

    public byte[] getData(int i) {
        return this.data[i];
    }

    public int getImage(int i) {
        if (imglistsize > 0 && newimglistsize > 0) i = imglistsize + i;
        AndroidGLTexture androidGLTexture;
        if (i < 0 || i >= this.imageList.size() || (androidGLTexture = this.imageList.get(i)) == null) {
            return 0;
        }
        return androidGLTexture.GetImage();
    }

    public int getImageHeight(int i) {
        if (imglistsize > 0 && newimglistsize > 0) i = imglistsize + i;
        AndroidGLTexture androidGLTexture;
        if (i < 0 || i >= this.imageList.size() || (androidGLTexture = this.imageList.get(i)) == null) {
            return 1;
        }
        return androidGLTexture.GetHeight();
    }

    public int getImageWidth(int i) {
        if (imglistsize > 0 && newimglistsize > 0) i = imglistsize + i;
        AndroidGLTexture androidGLTexture;
        if (i < 0 || i >= this.imageList.size() || (androidGLTexture = this.imageList.get(i)) == null) {
            return 1;
        }
        return androidGLTexture.GetWidth();
    }

    public int getSoundCount() {
        return this.iSoundCount;
    }

    private boolean addCharSe(String name, byte[] data) {
        String n = name.substring(name.lastIndexOf('/') + 1).toLowerCase(java.util.Locale.ROOT);
        if (!n.matches("se_\\d{1,6}\\.(ogg|wav)")) return false;
        charSe.put(Integer.valueOf(n.substring(3, n.length() - 4)), data);
        return true;
    }

    public byte[] getSoundData(int i) {
        return this.sound[i];
    }

    public SpriteData getSprite() {
        return this.sprite;
    }

    public boolean InitSlot(GlobalWork globalWork, String str, int i, int i2) {
        return Init2(globalWork, str, i, i2);
    }

    public boolean Init(GlobalWork globalWork, String str, int i, int i2) {
        return Init2(globalWork, str, i, i2);
    }

    public boolean Init2(GlobalWork globalWork, String str, int i, int i2) {
        if (this.SUB != null) return InitSub(globalWork, str, this.SUB, i, i2); // recarga de uma subforma
        this.NAME = str;
        Dispose(globalWork);
        if (str == null || str.length() <= 0) {
            return false;
        }
        File file = AndroidData.getFile(Utility.activ, "");
        if (!file.exists()) {
            file.mkdirs();
        }
        try {
            byte[] bytes = readPacBytes(str);

            // pacs exclusivos do Story são lidos direto do .pac, mesmo no modo Dump
            if (Utility.Dump() && !AndroidData.privatem && !StoryChar.isStoryRes(str)) {
                com.zue.gd.util.Compiler compilerInstance = new com.zue.gd.util.Compiler();
                return compilerInstance.startCompile(globalWork, globalWork.getTCBM(), id, i, bytes);
            }
            if (isZip(bytes)) return InitFromZip(globalWork, bytes, i, str);
            else return Init(globalWork, bytes, i, i2);
        } catch (Throwable e) {
            LogUtil.log("Init " + str + ": " + e);
            return false;
        }
    }

    /**
     * Subforma (SUBCHAR) do pac {@code str}. Ordem de busca (a primeira que existir vence):
     *  1) {@code sub}.zip dentro do pac  -> carregado como um zip de char normal;
     *  2) pasta {@code sub}/ dentro do pac (zip).
     * No modo Dump a mesma regra vale sobre a pasta extraida (Dump/&lt;pac&gt;/{@code sub}.zip, depois Dump/&lt;pac&gt;/{@code sub}/).
     */
    public boolean InitSub(GlobalWork globalWork, String str, String sub, int i, int i2) {
        this.NAME = str;
        this.SUB = sub;
        Dispose(globalWork);
        if (str == null || str.length() <= 0 || sub == null) {
            return false;
        }
        try {
            byte[] bytes = readPacBytes(str);
            if (Utility.Dump() && !AndroidData.privatem && !StoryChar.isStoryRes(str)) {
                return new com.zue.gd.util.Compiler().startCompileSub(globalWork, globalWork.getTCBM(), this, id, sub, i, bytes);
            }
            if (!isZip(bytes)) {
                LogUtil.log("InitSub: " + str + ".pac não é zip, não tem pastas nem zips internos (" + sub + ")");
                return false;
            }
            byte[] nested = findNestedZip(bytes, sub);
            if (nested != null) return InitFromZip(globalWork, nested, i, str, null); // zip tem prioridade sobre a pasta
            return InitFromZip(globalWork, bytes, i, str, sub);
        } catch (Throwable e) {
            LogUtil.log("InitSub " + str + "/" + sub + ": " + e);
            return false;
        }
    }

    /** Procura {@code sub}.zip na raiz do zip {@code outer}; devolve o conteudo ou null. */
    private static byte[] findNestedZip(byte[] outer, String sub) throws IOException {
        String want = sub + ".zip";
        try (ZipInputStream zis = new ZipInputStream(new ByteArrayInputStream(outer))) {
            ZipEntry e;
            while ((e = zis.getNextEntry()) != null) {
                if (e.isDirectory()) continue;
                String n = e.getName().replace('\\', '/').toLowerCase();
                if (n.equals(want)) return BuildBinary.readAllBytes(zis);
            }
        }
        return null;
    }

    /** Le o .pac (disco ou assets) e remove a criptografia "gdgohan", se houver. */
    protected byte[] readPacBytes(String str) throws Exception {
        byte[] bytes = null;
        File pacFile = AndroidData.getFile(Utility.activ, str + ".pac");
        byte[] marker = "gdgohan".getBytes(HTTP.UTF_8);
        if (AndroidData.assets && !pacFile.exists())
            bytes = Utility.getBytes(Utility.activ.getAssets().open(str + ".pac"));
        else bytes = Utility.getBytes(new FileInputStream(pacFile));
        if (bytes != null && startsWith(bytes, marker)) {
            if (key1 == null) key1 = hexStringToByteArray("EFC12001DCF7BB72FACBF201");
            if (key2 == null) key2 = hexStringToByteArray("7A7565206D6F64736D6F6473");

            for (int i3 = 0; i3 < bytes.length; i3++) {
                if (bytes[i3] == 1) {
                    bytes[i3] = 5;
                } else if (bytes[i3] == 5) {
                    bytes[i3] = 1;
                }
            }
            int length = marker.length;
            int length2 = bytes.length - length;
            byte[] bArr = new byte[length2];
            System.arraycopy(bytes, length, bArr, 0, length2);
            xorInPlace(bArr, key1);
            xorInPlace(bArr, key2);
            bytes = bArr;
        }
        return bytes;
    }

    public static boolean isZip(byte[] data) {
        return data != null &&
               data.length > 4 &&
               data[0] == 0x50 &&
               data[1] == 0x4B &&
               data[2] == 0x03 &&
               data[3] == 0x04;
    }

    public static boolean isZipFast(File file) {
        try (FileInputStream fis = new FileInputStream(file)) {
            byte[] header = new byte[4];
            if (fis.read(header) != 4) return false;
            return header[0] == 0x50 &&
                   header[1] == 0x4B &&
                   header[2] == 0x03 &&
                   header[3] == 0x04;
        } catch (IOException e) {
            return false;
        }
    }

    public static byte[] hexStringToByteArray(String str) {
        int length = str.length();
        byte[] bArr = new byte[(length / 2)];
        for (int i = 0; i < length; i += 2) {
            bArr[i / 2] = (byte) ((Character.digit(str.charAt(i), 16) << 4) + Character.digit(str.charAt(i + 1), 16));
        }
        return bArr;
    }

    private byte[] xorDecrypt(byte[] bArr, byte[] bArr2) {
        byte[] bArr3 = new byte[bArr.length];
        for (int i = 0; i < bArr.length; i++) {
            bArr3[i] = (byte) (bArr[i] ^ bArr2[i % bArr2.length]);
        }
        return bArr3;
    }

    public static void xorInPlace(byte[] data, byte[] key) {
        for (int i = 0; i < data.length; i++) {
            data[i] ^= key[i % key.length];
        }
    }

    public static boolean startsWith(byte[] data, byte[] prefix) {
        if (data.length < prefix.length) return false;
        for (int i = 0; i < prefix.length; i++) {
            if (data[i] != prefix[i]) return false;
        }
        return true;
    }

    public boolean InitFromFolder(GlobalWork globalWork, File folder, int i) {

        Dispose(globalWork);

        try {

        File[] files = folder.listFiles();
        if (files == null) return false;
        Arrays.sort(files, new Comparator<File>() {
            @Override
            public int compare(File a, File b) {
                return a.getName().compareToIgnoreCase(b.getName());
            }
        });

        String folderName = folder.getName();

        for (File f : files) {

            byte[] data = null;
            String name = f.getName().toLowerCase();

            if (f.isFile() && name.endsWith(".zip") && CharT.isSubFolder(name.substring(0, name.length() - 4))) continue; // subforma em zip
            if (f.isFile()) {
                try {
                    data = Utility.getBytes(new FileInputStream(f));
                } catch (Exception e) {
                    continue;
                }
                if(name.endsWith(".cnv")) {
                    if (folderName.contains("gamedata") || folderName.contains("text00")) {
                        if (i != TYPE_CNV) this.data[TYPE_CNV] = data;
                        continue;
                    }
                    if (i != TYPE_CNV) this.data[TYPE_CNV] = data;
                    else binCnv(data, 0, data.length);
                }
                else if(name.endsWith(".act")) {
                    if (i != TYPE_ACT) this.data[TYPE_ACT] = data;
                    else binCnv(data, 0, data.length);
                }
                else if(name.endsWith(".bin")) {
                    if (i != TYPE_BIN) this.data[TYPE_BIN] = data;
                    else binCnv(data, 0, data.length);
                }
                else if(name.endsWith(".dac")) {
                    if (i != TYPE_DAC) this.data[TYPE_DAC] = data;
                    else binCnv(data, 0, data.length);
                }
                else if(FormatDetector.isTexture(data)) {
                    AndroidGLTexture tex = new AndroidGLTexture();
                    tex.loadTexture(globalWork.gl, data, 0, data.length, true, id);
                    this.imageList.add(tex);
                }
                else if(name.endsWith(".spr")) {
                    this.sprite = new SpriteData();
                    this.sprite.id = id;
                    this.sprite.Init(globalWork, data);
                }
                else if (addCharSe(name, data)) {
                    // SE proprio do char
                }
                else if(name.endsWith(".wav")) {
                    this.sound[this.iSoundCount++] = data;
                }
                else if (isDumpTextFile(name)) {
                    // .txt/.gdt/.db do Dump: sao so o texto-fonte; nunca viram modelo 3D nem entram na lista estatica obj
                }
                else if (detectOBJorMTL(data).equals("OBJ") && obj != null) {
                    boolean exists = false;
                    for (byte[] item : obj) {
                        if (Arrays.equals(item, data)) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        obj.add(data);
                    }
                }
                else if (detectOBJorMTL(data).equals("MTL") && mtl != null) {
                    boolean exists = false;
                    for (byte[] item : mtl) {
                        if (Arrays.equals(item, data)) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        mtl.add(data);
                        if (obj.size() != mtl.size()) continue;
                        for (int v = 0; v < obj.size(); v++) {
                            if (obj.get(v) != null && mtl.get(v) != null) {
                                AndroidGLModel.AndroidGLModelWithTransform model = Utility.createModel(
                                    obj.get(v),
                                    mtl.get(v),
                                    0f, 0f, 0f,
                                    0f, 0f, 0f,
                                    1.0f);
                                models.add(model);
                            }
                        }
                        temp = this;
                    }
                }
            } else if (name.endsWith(".spr")) {
                try {
                    this.sprite = new SpriteData();
                    this.sprite.id = id;
                    this.sprite.Init(globalWork, f);
                } catch (Exception e) {
                    Utility.showToast(String.valueOf(e.getMessage()));
                }
            }
        }

        } catch (Throwable e) {
            LogUtil.log("InitFromFolder " + folder + ": " + e);
            e.printStackTrace();
            return false;
        }

        return true;
    }

    /** Arquivos que o modo Dump deixa na pasta ao lado dos binarios: texto-fonte, nunca dados do jogo. */
    static boolean isDumpTextFile(String lowerName) {
        return lowerName.endsWith(".txt") || lowerName.endsWith(".gdt") || lowerName.endsWith(".db")
            || lowerName.endsWith(".json") || lowerName.endsWith(".dumpfmt") || lowerName.startsWith(".");
    }

    public boolean InitFromZip(GlobalWork globalWork, byte[] zip, int i, String str) {
        return InitFromZip(globalWork, zip, i, str, null);
    }

    /**
     * @param sub null = carrega o pac normal (ignorando as pastas de subforma);
     *            senao carrega so as entradas de "sub/..." (sem o prefixo).
     */
    public boolean InitFromZip(GlobalWork globalWork, byte[] zip, int i, String str, String sub) {

        Dispose(globalWork);

        try (ZipInputStream zis = new ZipInputStream(new ByteArrayInputStream(zip))) {

            // 1. Colete todas as entradas do ZIP em uma lista
            List<ZipEntry> entries = new ArrayList<>();
            Map<String, byte[]> entryData = new HashMap<>();

            ZipEntry entry;
            while ((entry = zis.getNextEntry()) != null) {
                if (entry.isDirectory()) continue;

                byte[] data = BuildBinary.readAllBytes(zis);
                entries.add(entry);
                entryData.put(entry.getName(), data);
            }

            // 2. Ordene as entradas pelo nome (ignore case)
            Collections.sort(entries, new Comparator<ZipEntry>() {
                @Override
                public int compare(ZipEntry a, ZipEntry b) {
                    return a.getName().compareToIgnoreCase(b.getName());
                }
            });

            // 3. Processar cada entrada na ordem
            for (ZipEntry e : entries) {
                String name = e.getName().replace('\\', '/').toLowerCase();
                int slash = name.indexOf('/');
                String first = slash > 0 ? name.substring(0, slash) : null;
                if (sub == null) {
                    if (first != null && CharT.isSubFolder(first)) continue; // pertence a uma subforma
                    if (first == null && name.endsWith(".zip") && CharT.isSubFolder(name.substring(0, name.length() - 4))) continue; // subforma em zip
                } else {
                    if (first == null || !first.equals(sub)) continue;
                    name = name.substring(slash + 1);
                }
                byte[] data = entryData.get(e.getName());

                ByteArrayInputStream ba = new ByteArrayInputStream(data);
                if (name.endsWith(".dac.txt")) {
                    byte[] data2 = str.toLowerCase().equals("gamedata") ? BinBuilder.build(PacBuilder.readFastText(ba)) : str.toLowerCase().equals("text00") ? Text00Builder.build(PacBuilder.readFastText(ba)) : PacBuilder.buildDacBinary(data);
                    if (i != TYPE_DAC) this.data[TYPE_DAC] = data2;
                    else {
                        binCnv(data2, 0, data2.length);
                    }
                }
                else if (name.endsWith(".cnv.txt")) {
                    byte[] data2 = CnvBuilder.build(str, PacBuilder.readFastText(ba));
                    if (i != TYPE_CNV) this.data[TYPE_CNV] = data;
                    else {
                        binCnv(data2, 0, data2.length);
                    }
                }
                else if (name.endsWith(".bin.txt")) {
                    byte[] data2 = BinBuilder.build(PacBuilder.readFastText(ba));
                    if (i != TYPE_CNV) this.data[TYPE_CNV] = data;
                    else {
                        binCnv(data2, 0, data2.length);
                    }
                }
                else if (name.endsWith(".cnv")) {
                    if (i != TYPE_CNV) this.data[TYPE_CNV] = data;
                    else binCnv(data, 0, data.length);
                }
                else if (name.endsWith(".act")) {
                    if (i != TYPE_ACT) this.data[TYPE_ACT] = data;
                    else binCnv(data, 0, data.length);
                }
                else if (name.endsWith(".bin")) {
                    if (i != TYPE_BIN) this.data[TYPE_BIN] = data;
                    else binCnv(data, 0, data.length);
                }
                else if (name.endsWith(".dac")) {
                    if (i != TYPE_DAC) this.data[TYPE_DAC] = data;
                    else binCnv(data, 0, data.length);
                }
                else if (FormatDetector.isTexture(data)) { // png, apng, jpg, webp, gif, mp4, webm
                    AndroidGLTexture tex = new AndroidGLTexture();
                    tex.loadTexture(globalWork.gl, data, 0, data.length, true, id);
                    this.imageList.add(tex);
                }
                else if (name.endsWith(".spr")) {
                    this.sprite = new SpriteData();
                    this.sprite.id = id;
                    this.sprite.InitZip(globalWork, new ByteArrayInputStream(data));
                }
                else if (addCharSe(name, data)) {
                    // SE proprio do char
                }
                else if (name.endsWith(".wav")) {
                    this.sound[this.iSoundCount++] = data;
                }
                else {
                    String type = detectOBJorMTL(data);

                    if ("OBJ".equals(type) && obj != null) {
                        if (!contains(obj, data)) obj.add(data);
                    } else if ("MTL".equals(type) && mtl != null) {
                        if (!contains(mtl, data)) {
                            mtl.add(data);

                            if (obj.size() != mtl.size()) continue;

                            for (int v = 0; v < obj.size(); v++) {
                                if (obj.get(v) != null && mtl.get(v) != null) {
                                    AndroidGLModel.AndroidGLModelWithTransform model =
                                        Utility.createModel(
                                            obj.get(v), mtl.get(v),
                                            0f, 0f, 0f,
                                            0f, 0f, 0f,
                                            1.0f
                                        );
                                    models.add(model);
                                }
                            }
                            temp = this;
                        }
                    }
                }
            }

        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }

        return true;
    }

    private boolean contains(List<byte[]> list, byte[] data) {
        for (byte[] b : list) {
            if (Arrays.equals(b, data)) return true;
        }
        return false;
    }

    public static byte[] fileToBytes(File file) throws IOException {
        FileInputStream fis = new FileInputStream(file);
        byte[] bytes = new byte[(int) file.length()];
        DataInputStream dis = new DataInputStream(fis);
        dis.readFully(bytes);
        dis.close();
        return bytes;
    }

    public static String detectOBJorMTL(byte[] data) {
        String content = new String(data).toLowerCase();

        if (content.contains("newmtl")) return "MTL";
        if (content.contains("v ") || content.contains("f ") || content.contains("vt ") || content.contains("vn ")) return "OBJ";

        return "UNKNOWN";
    }
}
