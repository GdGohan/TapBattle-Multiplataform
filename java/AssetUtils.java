package com.gdgohan.tapbattle.apk;

import android.content.Context;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;

public class AssetUtils {
    public static String loadFirstLineFromAsset(Context context, String filename) {
        String firstLine = null;
        try {
            BufferedReader reader = new BufferedReader(new InputStreamReader(context.getAssets().open(filename)));
            firstLine = reader.readLine();
            reader.close();
        } catch (IOException ex) {
            ex.printStackTrace();
        }
        return firstLine;
    }

    public static String getUpdateUrl(Context context) {
        String firstLine = loadFirstLineFromAsset(context, "update.json");
        return firstLine;
    }
}