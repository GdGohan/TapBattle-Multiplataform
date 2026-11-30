package com.gdgohan.tapbattle.apk;

public class KeyData {
    public static final int BUF_MAX = 10;
    int[] BaseX = new int[10];
    int[] BaseY = new int[10];
    int[] BeginTouch = new int[10];
    int[] ID = new int[10];
    int[] MoveX = new int[10];
    int[] MoveY = new int[10];
    int[] OldX = new int[10];
    int[] OldY = new int[10];
    int[] Space = new int[10];
    int[] SpeedX = new int[10];
    int[] SpeedY = new int[10];
    int[] X = new int[10];
    int[] Y = new int[10];
    int[] tapCount = new int[KeyData.BUF_MAX];
    long[] firstTapTime = new long[KeyData.BUF_MAX];

    public KeyData() {
        Init();
    }

    /* access modifiers changed from: package-private */
    public void Clear(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex >= 0) {
            this.BaseX[GetIndex] = 0;
            this.BaseY[GetIndex] = 0;
            this.X[GetIndex] = 0;
            this.Y[GetIndex] = 0;
            this.Space[GetIndex] = 0;
            this.BeginTouch[GetIndex] = 0;
            this.ID[GetIndex] = -1;
        }
    }

    /* access modifiers changed from: package-private */
    public void ClearBegin() {
        for (int i = 0; i < 10; i++) {
            this.BeginTouch[i] = 0;
        }
    }

    /* access modifiers changed from: package-private */
    public int GetIndex(int i) {
        for (int i2 = 0; i2 < 10; i2++) {
            if (i == this.ID[i2]) {
                return i2;
            }
        }
        return -1;
    }

    /* access modifiers changed from: package-private */
    public int GetSpace() {
        for (int i = 0; i < 10; i++) {
            if (this.ID[i] == -1) {
                return i;
            }
        }
        return -1;
    }

    /* access modifiers changed from: package-private */
    public void Init() {
        for (int i = 0; i < 10; i++) {
            this.X[i] = 0;
            this.Y[i] = 0;
            this.Space[i] = 0;
            this.BeginTouch[i] = 0;
            this.ID[i] = -1;
        }
    }

    /* access modifiers changed from: package-private */
    public void Set(int i, int i2, int i3, int i4) {
        int GetIndex = GetIndex(i4);
        if (Utility.ShowTouchPos()) Utility.showToast("X: " + i + " Y: " + i2 + " BeginT: " + i3 + " GetIndex: " + GetIndex + " ID: " + i4);
        if (GetIndex >= 0 || (GetIndex = GetSpace()) >= 0) {
            if (i3 != 0) {
                this.BaseX[GetIndex] = i;
                this.BaseY[GetIndex] = i2;
                this.OldX[GetIndex] = this.BaseX[GetIndex];
                this.OldY[GetIndex] = this.BaseY[GetIndex];
            } else {
                this.OldX[GetIndex] = this.X[GetIndex];
                this.OldY[GetIndex] = this.Y[GetIndex];
            }
            this.X[GetIndex] = i;
            this.Y[GetIndex] = i2;
            this.SpeedX[GetIndex] = this.X[GetIndex] - this.OldX[GetIndex];
            this.SpeedY[GetIndex] = this.Y[GetIndex] - this.OldY[GetIndex];
            this.MoveX[GetIndex] = this.X[GetIndex] - this.BaseX[GetIndex];
            this.MoveY[GetIndex] = this.Y[GetIndex] - this.BaseY[GetIndex];
            this.Space[GetIndex] = 1;
            this.ID[GetIndex] = i4;
            this.BeginTouch[GetIndex] = i3;
            
            if (i3 != 0) if (Utility.DebugMode2() && checkTap(i4, i, i2, 2)) AndroidGLRender.bDebugPause = !AndroidGLRender.bDebugPause;
        }
    }

    /* access modifiers changed from: package-private */
    public int getMoveX(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.MoveX[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public int getMoveY(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.MoveY[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public int getSpeedX(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.SpeedX[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public int getSpeedY(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.SpeedY[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public int getX(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.X[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public int getY(int i) {
        int GetIndex = GetIndex(i);
        if (GetIndex < 0) {
            return 0;
        }
        return this.Y[GetIndex];
    }

    /* access modifiers changed from: package-private */
    public boolean isBeginTouch(int i) {
        int GetIndex = GetIndex(i);
        return GetIndex >= 0 && this.BeginTouch[GetIndex] != 0;
    }
    
    long[] lastDownTime = new long[KeyData.BUF_MAX];
    int[] lastDownX = new int[KeyData.BUF_MAX];
    int[] lastDownY = new int[KeyData.BUF_MAX];

    boolean checkDoubleTap(int id, int x, int y) {
        int idx = GetIndex(id);
        if (idx < 0) return false;
    
        long now = System.currentTimeMillis();
        long delta = now - lastDownTime[idx];

        if (delta > 0 && delta < 250) {
            int dx = Math.abs(x - lastDownX[idx]);
            int dy = Math.abs(y - lastDownY[idx]);
            if (dx < 40 && dy < 40) {
                lastDownTime[idx] = 0;
                return true;
            }
        }

        lastDownTime[idx] = now;
        lastDownX[idx] = x;
        lastDownY[idx] = y;
        return false;
    }
    
    boolean checkTap(int id, int x, int y, int i) {
        if (x > 25 || y > 100) return false;
    
        int idx = GetIndex(id);
        if (idx < 0) return false;
    
        long now = System.currentTimeMillis();
    
        if (tapCount[idx] == 0) {
            tapCount[idx] = 1;
            firstTapTime[idx] = now;
            lastDownX[idx] = x;
            lastDownY[idx] = y;
            return false;
        }
    
        if (now - firstTapTime[idx] > 500) {
            tapCount[idx] = 1;
            firstTapTime[idx] = now;
            lastDownX[idx] = x;
            lastDownY[idx] = y;
            return false;
        }
    
        if (Math.abs(x - lastDownX[idx]) > 40 || Math.abs(y - lastDownY[idx]) > 40) {
            tapCount[idx] = 1;
            firstTapTime[idx] = now;
            lastDownX[idx] = x;
            lastDownY[idx] = y;
            return false;
        }
    
        tapCount[idx]++;
    
        if (tapCount[idx] == i) {
            tapCount[idx] = 0;
            firstTapTime[idx] = 0;
            return true;
        }
    
        return false;
    }
}
