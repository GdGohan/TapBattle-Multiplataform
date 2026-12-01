//
// Decompiled by Jadx - 2356ms
//
package ext;

import android.content.res.AssetManager;
import java.nio.ByteBuffer;

public class a {
    public final long p;

    private static native int d(long j);

    private static native int l(long j, int i, int i2, int i3, int i4, int i5, boolean z);

    private static native long n(int i, Object obj, int i2, Object obj2);

    private static native boolean o(long j, String str);

    private static native void w(long j, int i, int i2, byte[] bArr);

    private static native boolean z(long j, byte[] bArr, int i, int i2, int i3, int i4);

    static {
        System.loadLibrary("abc");
    }

    public a(int i, ByteBuffer byteBuffer, int i2, AssetManager assetManager) {
        this.p = n(i, byteBuffer, i2, assetManager);
    }

    public final boolean readFile(String str) {
        return o(this.p, str);
    }

    public final void loadSound(int i, int i2, byte[] bArr) {
        w(this.p, i, i2, bArr);
    }

    public final int loadTexture(int i, int i2, int i3, int i4, int i5, boolean z) {
        return l(this.p, i, i2, i3, i4, i5, z);
    }

    public final boolean decompress(byte[] bArr, int i, int i2, int i3, int i4) {
        return z(this.p, bArr, i, i2, i3, i4);
    }

    protected void finalize() throws Throwable {
        d(this.p);
        super.finalize();
    }
}
