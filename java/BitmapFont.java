package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;

public class BitmapFont {

    public Bitmap bitmap;
    public String charMap;
    public int charWidth;
    public int charHeight;
    public int columns;

    public BitmapFont(Bitmap bitmap,
                      String charMap,
                      int charWidth,
                      int charHeight,
                      int columns) {

        this.bitmap = bitmap;
        this.charMap = charMap;
        this.charWidth = charWidth;
        this.charHeight = charHeight;
        this.columns = columns;
    }

    public int getCharIndex(char c) {
        return charMap.indexOf(c);
    }
}