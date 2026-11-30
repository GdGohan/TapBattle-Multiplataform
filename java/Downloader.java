package com.gdgohan.tapbattle.apk;

public final class Downloader {
    private static Downloader instance = null;

    public static Downloader getInstance() {
        if (instance == null) {
            instance = new Downloader();
        }
        return instance;
    }

    public void Clear() {
    }

    public byte[] GetData() {
        return new byte[0];
    }

    public int GetSize() {
        return 0;
    }

    public void SetAPI(int i) {
    }

    public boolean SetURL(String str) {
        return false;
    }

    public boolean isDownload() {
        return true;
    }
}
