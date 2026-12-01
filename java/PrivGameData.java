package com.gdgohan.tapbattle.apk;

import java.nio.ByteBuffer;
import com.gdgohan.tapbattle.apk.GameData;
import java.nio.ByteOrder;
import ext.o;
import android.os.Environment;
import java.util.Arrays;
import java.io.File;
import java.io.FileOutputStream;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import java.io.FileWriter;
import java.io.IOException;
import android.content.res.AssetManager;
import java.io.InputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.OutputStream;

public class PrivGameData extends GameData {
    public static final ByteBuffer temporalFile;
    public static final int temporalFile_size = 7000000;
    public static int m = ext.o.m;
    public static int j = ext.o.j;
    public static int k = ext.o.k;
    public static int l = ext.o.l;
    public static int p = ext.o.p;
    public static int iext = ext.o.i;
    public static int q = ext.o.q;
    public static int r = ext.o.r;
    public static int n = ext.o.n;
    public static int o = ext.o.o;
    public static int f = ext.o.f;
    public static int c = ext.o.c;
    public static int b = ext.o.b;
    public static int d = ext.o.d;
    public static int e = ext.o.e;
    public static int g = ext.o.g;
    public static int h = ext.o.h;
    public static boolean isPriv = ext.o.a;

    static {
        ByteBuffer allocateDirect = ByteBuffer.allocateDirect(temporalFile_size);
        temporalFile = allocateDirect;
        allocateDirect.order(ByteOrder.nativeOrder());
        if (GlobalH.isPriv) {
            m = GlobalH.codec_Count;
            j = GlobalH.codec_Offset;
            k = GlobalH.codec_Size;
            l = GlobalH.codec_Type;
            p = GlobalH.codec_XYCount;
            iext = GlobalH.codec_XYOffset;
            q = GlobalH.codec_X;
            r = GlobalH.codec_Y;
            n = GlobalH.codec_W;
            o = GlobalH.codec_H;
            f = GlobalH.PNG_TYPE;
            c = GlobalH.BIN_TYPE;
            b = GlobalH.ACT_TYPE;
            d = GlobalH.CNV_TYPE;
            e = GlobalH.DAC_TYPE;
            g = GlobalH.SPR_TYPE;
            h = GlobalH.WAV_TYPE;
            isPriv = true;
        }
    }

    public static class PrivSpriteData extends GameData.SpriteData {
    public boolean Init(GlobalWork var1, int var2, ByteBuffer var3) {
        boolean var15;
        label172: {
            boolean var10001;
            try {
                this.Clear(var1);
            } catch (Exception var41) {
                var10001 = false;
                break label172;
            }

            if (var3 == null) {
                var15 = false;
                return var15;
            }

            int var5;
            try {
                var5 = (var3.get() & 255 | (var3.get() & 255) << 8) ^ m;
            } catch (Exception var40) {
                var10001 = false;
                break label172;
            }

            int var4 = 0;

            while(true) {
                if (var4 >= var5) {
                    var15 = true;
                    return var15;
                }

                try {
                    var3.position((var4 << 4) + var2 + 2);
                } catch (Exception var36) {
                    var10001 = false;
                    break;
                }

                int var11;
                try {
                    var11 = var3.get();
                } catch (Exception var35) {
                    var10001 = false;
                    break;
                }

                byte var8;
                try {
                    var8 = var3.get();
                } catch (Exception var34) {
                    var10001 = false;
                    break;
                }

                byte var7;
                try {
                    var7 = var3.get();
                } catch (Exception var33) {
                    var10001 = false;
                    break;
                }

                byte var9;
                int var10;
                try {
                    var9 = var3.get();
                    var10 = j;
                } catch (Exception var32) {
                    var10001 = false;
                    break;
                }

                int var12;
                try {
                    var12 = var3.get();
                } catch (Exception var31) {
                    var10001 = false;
                    break;
                }

                int var6;
                try {
                    var6 = var3.get();
                } catch (Exception var30) {
                    var10001 = false;
                    break;
                }

                byte var13;
                try {
                    var13 = var3.get();
                } catch (Exception var29) {
                    var10001 = false;
                    break;
                }

                try {
                    var6 = (var12 & 255 | (var6 & 255) << 8 | (var13 & 255) << 16 | (var3.get() & 255) << 24) ^ k ^ var4;
                } catch (Exception var28) {
                    var10001 = false;
                    break;
                }

                byte var14;
                try {
                    var14 = var3.get();
                } catch (Exception var27) {
                    var10001 = false;
                    break;
                }

                try {
                    var13 = var3.get();
                } catch (Exception var26) {
                    var10001 = false;
                    break;
                }

                try {
                    var12 = var3.get();
                } catch (Exception var25) {
                    var10001 = false;
                    break;
                }

                try {
                    var12 = ((var14 & 255) << 24 | (var13 & 255) << 16 | (var12 & 255) << 8 | var3.get() & 255) ^ l ^ var4;
                } catch (Exception var24) {
                    var10001 = false;
                    break;
                }

                try {
                    var3.position(((var11 & 255 | (var8 & 255) << 8 | (var7 & 255) << 16 | (var9 & 255) << 24) ^ var4 ^ var10) + (var5 << 4) + 2 + var2);
                } catch (Exception var23) {
                    var10001 = false;
                    break;
                }

                label157: {
                    label174: {
                        label175: {
                            try {
                                if (f != var12) {
                                    break label175;
                                }
                            } catch (Exception var39) {
                                var10001 = false;
                                break;
                            }

                            AndroidGLTexture var42;
                            try {
                                var42 = new AndroidGLTexture();
                            } catch (Exception var22) {
                                var10001 = false;
                                break;
                            }

                            byte var43;
                            try {
                                var43 = var3.get();
                                var7 = var3.get();
                                var10 = n;
                            } catch (Exception var21) {
                                var10001 = false;
                                break;
                            }

                            try {
                                var9 = var3.get();
                                var8 = var3.get();
                                var11 = o;
                            } catch (Exception var20) {
                                var10001 = false;
                                break;
                            }

                            try {
                                if (!var42.loadTexture(var3.position(), var6 - 4, ((var43 & 255) << 8 | var7 & 255) ^ var4 ^ var10, ((var9 & 255) << 8 | var8 & 255) ^ var4 ^ var11, true)) {
                                    break label157;
                                }
                            } catch (Exception var38) {
                                var10001 = false;
                                break;
                            }

                            try {
                                this._imageList.add(var42);
                                break label174;
                            } catch (Exception var19) {
                                var10001 = false;
                                break;
                            }
                        }

                        try {
                            if (c != var12) {
                                break label174;
                            }
                        } catch (Exception var37) {
                            var10001 = false;
                            break;
                        }

                        if (var6 <= 0) {
                            var15 = false;
                            return var15;
                        }

                        try {
                            this.pData[0] = null;
                        } catch (Exception var18) {
                            var10001 = false;
                            break;
                        }

                        try {
                            this.pData[0] = new byte[var6];
                        } catch (Exception var17) {
                            var10001 = false;
                            break;
                        }

                        try {
                            var3.get(this.pData[0], 0, var6);
                        } catch (Exception var16) {
                            var10001 = false;
                            break;
                        }
                    }

                    ++var4;
                    continue;
                }

                var15 = false;
                return var15;
            }
        }

        var15 = false;
        return var15;
    }
}
    
    private boolean Init(GlobalWork var1, ByteBuffer var2, int var3, int var4) {
        this.Dispose(var1);
        boolean var22;
        if (var2 == null) {
            var22 = false;
        } else {
            var2.position(0);
            int var6 = (var2.get() & 255 | (var2.get() & 255) << 8) ^ m;
            int var5 = 0;

            while(true) {
                if (var5 >= var6) {
                    var22 = true;
                    break;
                }

                var2.position((var5 << 4) + 2);
                byte var20 = var2.get();
                byte var17 = var2.get();
                byte var21 = var2.get();
                byte var11 = var2.get();
                int var7 = j;
                byte var13 = var2.get();
                byte var19 = var2.get();
                byte var15 = var2.get();
                byte var8 = var2.get();
                int var10 = k;
                byte var9 = var2.get();
                byte var16 = var2.get();
                byte var18 = var2.get();
                byte var12 = var2.get();
                int var14 = l;
                var2.position(((var20 & 255 | (var17 & 255) << 8 | (var21 & 255) << 16 | (var11 & 255) << 24) ^ var5 ^ var7) + (var6 << 4) + 2);
                if (!this.decodeData(var1, var5, var2, (var13 & 255 | (var19 & 255) << 8 | (var15 & 255) << 16 | (var8 & 255) << 24) ^ var5 ^ var10, ((var9 & 255) << 24 | (var16 & 255) << 16 | (var18 & 255) << 8 | var12 & 255) ^ var5 ^ var14, var3, var4)) {
                    var22 = false;
                    break;
                }

                ++var5;
            }
        }

        return var22;
    }

    private boolean binCnv(int var1, ByteBuffer var2, int var3) {
        boolean var7 = true;
        this.piGameData = null;
        this.piGameDataPos = null;
        this.piGameDataXSize = null;
        this.piGameDataYSize = null;

        boolean var6;
        label87: {
            boolean var10001;
            try {
                this.piGameData = new short[var3];
            } catch (Exception var16) {
                var10001 = false;
                break label87;
            }

            for(var1 = 0; var1 < var3; ++var1) {
                try {
                    this.piGameData[var1] = (short)(var2.get() & 255);
                } catch (Exception var15) {
                    var10001 = false;
                    break label87;
                }
            }

            try {
                short var19 = this.piGameData[1];
                short var17 = this.piGameData[0];
                var3 = p ^ (var19 << 8 | var17);
            } catch (Exception var14) {
                var10001 = false;
                break label87;
            }

            try {
                this.piGameDataPos = new int[var3];
            } catch (Exception var13) {
                var10001 = false;
                break label87;
            }

            try {
                this.piGameDataXSize = new int[var3];
            } catch (Exception var12) {
                var10001 = false;
                break label87;
            }

            try {
                this.piGameDataYSize = new int[var3];
            } catch (Exception var11) {
                var10001 = false;
                break label87;
            }

            var1 = 0;

            while(true) {
                var6 = var7;
                if (var1 >= var3) {
                    return var6;
                }

                int var4 = (var1 << 3) + 2;

                try {
                    this.piGameDataPos[var1] = (this.piGameData[var4 + 3] << 24 | this.piGameData[var4 + 2] << 16 | this.piGameData[var4 + 1] << 8 | this.piGameData[var4]) ^ iext ^ var1;
                } catch (Exception var10) {
                    var10001 = false;
                    break;
                }

                var4 += 4;

                try {
                    this.piGameDataXSize[var1] = (this.piGameData[var4 + 1] << 8 | this.piGameData[var4]) ^ q ^ var1;
                } catch (Exception var9) {
                    var10001 = false;
                    break;
                }

                int var5 = var4 + 2;

                try {
                    int[] var18 = this.piGameDataYSize;
                    short var20 = this.piGameData[var5 + 1];
                    var18[var1] = (this.piGameData[var5] | var20 << 8) ^ r ^ var1;
                } catch (Exception var8) {
                    var10001 = false;
                    break;
                }

                ++var1;
            }
        }

        var6 = false;
        return var6;
    }

    private boolean decodeData(GlobalWork var1, int var2, ByteBuffer var3, int var4, int var5, int var6, int var7) {
        int var8;
        boolean var11;
        byte var14;
        byte var15;
        byte var16;
        if (f == var5) {
            if ((var7 & 1) == 0) {
                AndroidGLTexture var12 = new AndroidGLTexture();
                var14 = var3.get();
                var16 = var3.get();
                var8 = n;
                byte var9 = var3.get();
                var15 = var3.get();
                int var10 = o;
                if (!var12.loadTexture(var3.position(), var4 - 4, ((var14 & 255) << 8 | var16 & 255) ^ var2 ^ var8, ((var9 & 255) << 8 | var15 & 255) ^ var2 ^ var10, true)) {
                    var11 = false;
                    return var11;
                }

                this.imageList.add(var12);
            }
        } else if (b == var5) {
            if ((var7 & 2) == 0) {
                if (var6 != 1) {
                    this.data[1] = null;
                    this.data[1] = new byte[var4];
                    var3.get(this.data[1], 0, var4);
                } else if (!this.binCnv(1, var3, var4)) {
                    this.Dispose(var1);
                    var11 = false;
                    return var11;
                }
            }
        } else if (c == var5) {
            if ((var7 & 4) == 0) {
                if (var6 != 2) {
                    this.data[2] = null;
                    this.data[2] = new byte[var4];
                    var3.get(this.data[2], 0, var4);
                } else if (!this.binCnv(2, var3, var4)) {
                    this.Dispose(var1);
                    var11 = false;
                    return var11;
                }
            }
        } else if (d == var5) {
            if ((var7 & 8) == 0) {
                if (var6 != 0) {
                    this.data[0] = null;
                    this.data[0] = new byte[var4];
                    var3.get(this.data[0], 0, var4);
                } else if (!this.binCnv(3, var3, var4)) {
                    this.Dispose(var1);
                    var11 = false;
                    return var11;
                }
            }
        } else if (e == var5) {
            if ((var7 & 16) == 0) {
                if (var6 != 3) {
                    this.data[3] = null;
                    this.data[3] = new byte[var4];
                    var3.get(this.data[3], 0, var4);
                } else if (!this.binCnv(4, var3, var4)) {
                    this.Dispose(var1);
                    var11 = false;
                    return var11;
                }
            }
        } else if (g == var5) {
            if ((var7 & 32) == 0) {
                if (this.sprite != null) {
                    this.sprite.Dispose(var1);
                    this.sprite = null;
                }

                if (var4 > 0) {
                    this.sprite = new PrivSpriteData();
                    this.sprite.Init(var1, var3.position(), var3);
                }
            }
        } else if (h == var5) {
            this.sound[this.iSoundCount] = null;
            byte[][] var13 = this.sound;
            var8 = this.iSoundCount;
            var14 = var3.get();
            var15 = var3.get();
            var16 = var3.get();
            var13[var8] = new byte[(var14 & 255 | (var15 & 255) << 8 | (var16 & 255) << 16 | (var3.get() & 255) << 24) ^ m ^ var2];
            if (this.sound[this.iSoundCount] != null) {
                if (var3.get() == 0) {
                    var3.get(this.sound[this.iSoundCount], 0, var4 - 5);
                } else {
                    touhouflowerstap.privData.loadSound(var3.position(), var4 - 5, this.sound[this.iSoundCount]);
                }
                ++this.iSoundCount;
            }
        }

        var11 = true;
        return var11;
    }

    public static final GameData newGameDataInstance() {
        Object var0;
        if (isPriv) {
            var0 = new PrivGameData();
        } else {
            var0 = new GameData();
        }

        return (GameData)var0;
    }

    public boolean Init(GlobalWork var1, String var2, int var3, int var4) {
        if (!TCBManajer.slotprefix.isEmpty()) {
        boolean z = InitSlot(var1, var2, var3, var4); 
        if (z) return z;
        else var2 = var2.replace(TCBManajer.slotpath, "").replace(TCBManajer.slotprefix, "");
        }
        if (AndroidData.getFile(Utility.activ, var2 + ".pac").exists()) return Init2(var1, var2, var3, var4); 
        boolean var6 = false;
        this.NAME = var2;
        this.Dispose(var1);
        boolean var5 = var6;
        if (var2 != null) {
            var5 = var6;
            if (var2.length() > 0) {
                label40: {
                    boolean var10001;
                    try {
                        temporalFile.position(0);
                    } catch (Exception var12) {
                        var10001 = false;
                        break label40;
                    }

                    ext.a var7;
                    StringBuilder var8;
                    try {
                        var7 = touhouflowerstap.privData;
                        var8 = new StringBuilder();
                    } catch (Exception var11) {
                        var10001 = false;
                        break label40;
                    }

                    var5 = var6;

                    try {
                        if (!var7.readFile(var8.append(var2).append(".pac").toString())) {
                            return var5;
                        }
                    } catch (Exception var10) {
                        var10001 = false;
                        break label40;
                    }

                    try {
                        var5 = this.Init(var1, temporalFile, var3, var4);
                        return var5;
                    } catch (Exception var9) {
                        var10001 = false;
                    }
                }

                var5 = var6;
            }
        }

        return var5;
    }
}
