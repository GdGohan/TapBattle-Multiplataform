/*
 * Decompiled with CFR 0.152.
 */
package jp.co.bandainamcogames.Smap.Market.util;

import jp.co.bandainamcogames.Smap.Market.util.Base64DecoderException;

public class Base64 {
    static final boolean $assertionsDisabled;
    private static final byte[] ALPHABET;
    private static final byte[] DECODABET;
    public static final boolean DECODE = false;
    public static final boolean ENCODE = true;
    private static final byte EQUALS_SIGN = 61;
    private static final byte EQUALS_SIGN_ENC = -1;
    private static final byte NEW_LINE = 10;
    private static final byte[] WEBSAFE_ALPHABET;
    private static final byte[] WEBSAFE_DECODABET;
    private static final byte WHITE_SPACE_ENC = -5;

    /*
     * Enabled aggressive block sorting
     */
    static {
        boolean bl = !Base64.class.desiredAssertionStatus();
        $assertionsDisabled = bl;
        ALPHABET = new byte[]{65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 43, 47};
        WEBSAFE_ALPHABET = new byte[]{65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 45, 95};
        DECODABET = new byte[]{-9, -9, -9, -9, -9, -9, -9, -9, -9, -5, -5, -9, -9, -5, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -5, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, 62, -9, -9, -9, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -9, -9, -9, -1, -9, -9, -9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -9, -9, -9, -9, -9, -9, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -9, -9, -9, -9, -9};
        WEBSAFE_DECODABET = new byte[]{-9, -9, -9, -9, -9, -9, -9, -9, -9, -5, -5, -9, -9, -5, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -5, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, 62, -9, -9, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -9, -9, -9, -1, -9, -9, -9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -9, -9, -9, -9, 63, -9, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -9, -9, -9, -9, -9};
    }

    private Base64() {
    }

    public static byte[] decode(String object) throws Base64DecoderException {
        object = ((String)object).getBytes();
        return Base64.decode((byte[])object, 0, ((Object)object).length);
    }

    public static byte[] decode(byte[] byArray) throws Base64DecoderException {
        return Base64.decode(byArray, 0, byArray.length);
    }

    public static byte[] decode(byte[] byArray, int n, int n2) throws Base64DecoderException {
        return Base64.decode(byArray, n, n2, DECODABET);
    }

    /*
     * Enabled aggressive block sorting
     */
    public static byte[] decode(byte[] byArray, int n, int n2, byte[] byArray2) throws Base64DecoderException {
        byte[] byArray3 = new byte[n2 * 3 / 4 + 2];
        byte[] byArray4 = new byte[4];
        int n3 = 0;
        int n4 = 0;
        for (int i = 0; i < n2; ++i) {
            byte by = (byte)(byArray[i + n] & 0x7F);
            int n5 = byArray2[by];
            if (n5 < -5) {
                throw new Base64DecoderException("Bad Base64 input character at " + i + ": " + byArray[i + n] + "(decimal)");
            }
            if (n5 >= -1) {
                if (by == 61) {
                    n5 = n2 - i;
                    n = (byte)(byArray[n2 - 1 + n] & 0x7F);
                    if (n4 == 0 || n4 == 1) {
                        throw new Base64DecoderException("invalid padding byte '=' at byte offset " + i);
                    }
                    if (n4 == 3 && n5 > 2 || n4 == 4 && n5 > 1) {
                        throw new Base64DecoderException("padding byte '=' falsely signals end of encoded value at offset " + i);
                    }
                    if (n == 61 || n == 10) break;
                    throw new Base64DecoderException("encoded value has invalid trailing byte");
                }
                int n6 = n4 + 1;
                byArray4[n4] = by;
                n5 = n3;
                n4 = n6;
                if (n6 == 4) {
                    n5 = n3 + Base64.decode4to3(byArray4, 0, byArray3, n3, byArray2);
                    n4 = 0;
                }
            } else {
                n5 = n3;
            }
            n3 = n5;
        }
        n = n3;
        if (n4 != 0) {
            if (n4 == 1) {
                throw new Base64DecoderException("single trailing character at offset " + (n2 - 1));
            }
            byArray4[n4] = 61;
            n = n3 + Base64.decode4to3(byArray4, 0, byArray3, n3, byArray2);
        }
        byArray = new byte[n];
        System.arraycopy(byArray3, 0, byArray, 0, n);
        return byArray;
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private static int decode4to3(byte[] byArray, int n, byte[] byArray2, int n2, byte[] byArray3) {
        if (byArray[n + 2] == 61) {
            byArray2[n2] = (byte)((byArray3[byArray[n]] << 24 >>> 6 | byArray3[byArray[n + 1]] << 24 >>> 12) >>> 16);
            return 1;
        }
        if (byArray[n + 3] == 61) {
            n = byArray3[byArray[n]] << 24 >>> 6 | byArray3[byArray[n + 1]] << 24 >>> 12 | byArray3[byArray[n + 2]] << 24 >>> 18;
            byArray2[n2] = (byte)(n >>> 16);
            byArray2[n2 + 1] = (byte)(n >>> 8);
            return 2;
        }
        n = byArray3[byArray[n]] << 24 >>> 6 | byArray3[byArray[n + 1]] << 24 >>> 12 | byArray3[byArray[n + 2]] << 24 >>> 18 | byArray3[byArray[n + 3]] << 24 >>> 24;
        byArray2[n2] = (byte)(n >> 16);
        byArray2[n2 + 1] = (byte)(n >> 8);
        byArray2[n2 + 2] = (byte)n;
        return 3;
    }

    public static byte[] decodeWebSafe(String object) throws Base64DecoderException {
        object = ((String)object).getBytes();
        return Base64.decodeWebSafe((byte[])object, 0, ((Object)object).length);
    }

    public static byte[] decodeWebSafe(byte[] byArray) throws Base64DecoderException {
        return Base64.decodeWebSafe(byArray, 0, byArray.length);
    }

    public static byte[] decodeWebSafe(byte[] byArray, int n, int n2) throws Base64DecoderException {
        return Base64.decode(byArray, n, n2, WEBSAFE_DECODABET);
    }

    public static String encode(byte[] byArray) {
        return Base64.encode(byArray, 0, byArray.length, ALPHABET, true);
    }

    public static String encode(byte[] byArray, int n, int n2, byte[] byArray2, boolean bl) {
        byArray = Base64.encode(byArray, n, n2, byArray2, Integer.MAX_VALUE);
        n = byArray.length;
        while (!bl && n > 0 && byArray[n - 1] == 61) {
            --n;
        }
        return new String(byArray, 0, n);
    }

    public static byte[] encode(byte[] byArray, int n, int n2, byte[] byArray2, int n3) {
        int n4;
        int n5;
        int n6 = (n2 + 2) / 3 * 4;
        byte[] byArray3 = new byte[n6 + n6 / n3];
        int n7 = 0;
        n6 = 0;
        for (n5 = 0; n5 < n2 - 2; n5 += 3) {
            int n8;
            n4 = byArray[n5 + n] << 24 >>> 8 | byArray[n5 + 1 + n] << 24 >>> 16 | byArray[n5 + 2 + n] << 24 >>> 24;
            byArray3[n6] = byArray2[n4 >>> 18];
            byArray3[n6 + 1] = byArray2[n4 >>> 12 & 0x3F];
            byArray3[n6 + 2] = byArray2[n4 >>> 6 & 0x3F];
            byArray3[n6 + 3] = byArray2[n4 & 0x3F];
            n7 = n8 = n7 + 4;
            n4 = n6;
            if (n8 == n3) {
                byArray3[n6 + 4] = 10;
                n4 = n6 + 1;
                n7 = 0;
            }
            n6 = n4 + 4;
        }
        n4 = n6;
        if (n5 < n2) {
            Base64.encode3to4(byArray, n5 + n, n2 - n5, byArray3, n6, byArray2);
            n = n6;
            if (n7 + 4 == n3) {
                byArray3[n6 + 4] = 10;
                n = n6 + 1;
            }
            n4 = n + 4;
        }
        if (!$assertionsDisabled && n4 != byArray3.length) {
            throw new AssertionError();
        }
        return byArray3;
    }

    /*
     * Enabled aggressive block sorting
     */
    private static byte[] encode3to4(byte[] byArray, int n, int n2, byte[] byArray2, int n3, byte[] byArray3) {
        int n4 = 0;
        int n5 = n2 > 0 ? byArray[n] << 24 >>> 8 : 0;
        int n6 = n2 > 1 ? byArray[n + 1] << 24 >>> 16 : 0;
        if (n2 > 2) {
            n4 = byArray[n + 2] << 24 >>> 24;
        }
        n = n4 | (n6 | n5);
        switch (n2) {
            case 3: {
                byArray2[n3] = byArray3[n >>> 18];
                byArray2[n3 + 1] = byArray3[n >>> 12 & 0x3F];
                byArray2[n3 + 2] = byArray3[n >>> 6 & 0x3F];
                byArray2[n3 + 3] = byArray3[n & 0x3F];
                return byArray2;
            }
            case 2: {
                byArray2[n3] = byArray3[n >>> 18];
                byArray2[n3 + 1] = byArray3[n >>> 12 & 0x3F];
                byArray2[n3 + 2] = byArray3[n >>> 6 & 0x3F];
                byArray2[n3 + 3] = 61;
                return byArray2;
            }
            case 1: {
                byArray2[n3] = byArray3[n >>> 18];
                byArray2[n3 + 1] = byArray3[n >>> 12 & 0x3F];
                byArray2[n3 + 2] = 61;
                byArray2[n3 + 3] = 61;
                return byArray2;
            }
        }
        return byArray2;
    }

    public static String encodeWebSafe(byte[] byArray, boolean bl) {
        return Base64.encode(byArray, 0, byArray.length, WEBSAFE_ALPHABET, bl);
    }
}

