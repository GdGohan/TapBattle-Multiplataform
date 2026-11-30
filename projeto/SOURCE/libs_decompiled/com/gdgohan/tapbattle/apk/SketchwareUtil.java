/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.content.ActivityNotFoundException
 *  android.content.Context
 *  android.content.Intent
 *  android.graphics.drawable.Drawable
 *  android.graphics.drawable.GradientDrawable
 *  android.net.ConnectivityManager
 *  android.net.Uri
 *  android.util.DisplayMetrics
 *  android.util.TypedValue
 *  android.view.View
 *  android.view.inputmethod.InputMethodManager
 *  android.widget.ListView
 *  android.widget.TextView
 *  android.widget.Toast
 */
package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.ActivityNotFoundException;
import android.content.Context;
import android.content.Intent;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.net.ConnectivityManager;
import android.net.Uri;
import android.util.DisplayMetrics;
import android.util.TypedValue;
import android.view.View;
import android.view.inputmethod.InputMethodManager;
import android.widget.ListView;
import android.widget.TextView;
import android.widget.Toast;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;
import java.util.Random;

public class SketchwareUtil {
    public static int BOTTOM;
    public static int CENTER;
    public static int TOP;

    static {
        TOP = 1;
        CENTER = 2;
        BOTTOM = 3;
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static void CropImage(Activity activity, String string2, int n) {
        try {
            Intent intent = new Intent("com.android.camera.action.CROP");
            File file = new File(string2);
            intent.setDataAndType(Uri.fromFile((File)file), "image/*");
            intent.putExtra("crop", "true");
            intent.putExtra("aspectX", 1);
            intent.putExtra("aspectY", 1);
            intent.putExtra("outputX", 280);
            intent.putExtra("outputY", 280);
            intent.putExtra("return-data", false);
            activity.startActivityForResult(intent, n);
            return;
        }
        catch (ActivityNotFoundException activityNotFoundException) {
            Toast.makeText((Context)activity, (CharSequence)"Your device doesn't support the crop action!", (int)0).show();
            return;
        }
    }

    /*
     * Enabled aggressive block sorting
     */
    public static void CustomToast(Context context, String string2, int n, int n2, int n3, int n4, int n5) {
        context = Toast.makeText((Context)context, (CharSequence)string2, (int)0);
        string2 = context.getView();
        TextView textView = (TextView)string2.findViewById(16908299);
        textView.setTextSize((float)n2);
        textView.setTextColor(n);
        textView.setGravity(17);
        textView = new GradientDrawable();
        textView.setColor(n3);
        textView.setCornerRadius((float)n4);
        string2.setBackgroundDrawable((Drawable)textView);
        string2.setPadding(15, 10, 15, 10);
        string2.setElevation(10.0f);
        switch (n5) {
            case 1: {
                context.setGravity(48, 0, 150);
                break;
            }
            case 2: {
                context.setGravity(17, 0, 0);
                break;
            }
            case 3: {
                context.setGravity(80, 0, 150);
                break;
            }
        }
        context.show();
    }

    /*
     * Enabled aggressive block sorting
     */
    public static void CustomToastWithIcon(Context context, String string2, int n, int n2, int n3, int n4, int n5, int n6) {
        context = Toast.makeText((Context)context, (CharSequence)string2, (int)0);
        string2 = context.getView();
        TextView textView = (TextView)string2.findViewById(16908299);
        textView.setTextSize((float)n2);
        textView.setTextColor(n);
        textView.setCompoundDrawablesWithIntrinsicBounds(n6, 0, 0, 0);
        textView.setGravity(17);
        textView.setCompoundDrawablePadding(10);
        textView = new GradientDrawable();
        textView.setColor(n3);
        textView.setCornerRadius((float)n4);
        string2.setBackgroundDrawable((Drawable)textView);
        string2.setPadding(10, 10, 10, 10);
        string2.setElevation(10.0f);
        switch (n5) {
            case 1: {
                context.setGravity(48, 0, 150);
                break;
            }
            case 2: {
                context.setGravity(17, 0, 0);
                break;
            }
            case 3: {
                context.setGravity(80, 0, 150);
                break;
            }
        }
        context.show();
    }

    /*
     * WARNING - Removed back jump from a try to a catch block - possible behaviour change.
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    public static String copyFromInputStream(InputStream inputStream) {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        byte[] byArray = new byte[1024];
        while (true) {
            int n;
            try {
                n = inputStream.read(byArray);
                if (n == -1) {
                    byteArrayOutputStream.close();
                    inputStream.close();
                    return byteArrayOutputStream.toString();
                }
            }
            catch (IOException iOException) {
                return byteArrayOutputStream.toString();
            }
            {
                byteArrayOutputStream.write(byArray, 0, n);
                continue;
            }
            break;
        }
    }

    /*
     * Enabled aggressive block sorting
     */
    public static void getAllKeysFromMap(Map<String, Object> iterator, ArrayList<String> arrayList) {
        if (arrayList != null) {
            arrayList.clear();
            if (iterator != null && iterator.size() >= 1) {
                iterator = iterator.entrySet().iterator();
                while (iterator.hasNext()) {
                    arrayList.add((String)iterator.next().getKey());
                }
            }
        }
    }

    public static ArrayList<Double> getCheckedItemPositionsToArray(ListView listView) {
        ArrayList<Double> arrayList = new ArrayList<Double>();
        listView = listView.getCheckedItemPositions();
        int n = 0;
        while (n < listView.size()) {
            if (listView.valueAt(n)) {
                arrayList.add(Double.valueOf(listView.keyAt(n)));
            }
            ++n;
        }
        return arrayList;
    }

    public static float getDip(Context context, int n) {
        return TypedValue.applyDimension((int)1, (float)n, (DisplayMetrics)context.getResources().getDisplayMetrics());
    }

    public static int getDisplayHeightPixels(Context context) {
        return context.getResources().getDisplayMetrics().heightPixels;
    }

    public static int getDisplayWidthPixels(Context context) {
        return context.getResources().getDisplayMetrics().widthPixels;
    }

    public static int getLocationX(View view) {
        int[] nArray = new int[2];
        view.getLocationInWindow(nArray);
        return nArray[0];
    }

    public static int getLocationY(View view) {
        int[] nArray = new int[2];
        view.getLocationInWindow(nArray);
        return nArray[1];
    }

    public static int getRandom(int n, int n2) {
        return new Random().nextInt(n2 - n + 1) + n;
    }

    public static void hideKeyboard(Context context) {
        ((InputMethodManager)context.getSystemService("input_method")).toggleSoftInput(1, 0);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static boolean isConnected(Context context) {
        if ((context = ((ConnectivityManager)context.getSystemService("connectivity")).getActiveNetworkInfo()) == null) return false;
        if (!context.isConnected()) return false;
        return true;
    }

    public static void showKeyboard(Context context) {
        ((InputMethodManager)context.getSystemService("input_method")).toggleSoftInput(2, 0);
    }

    public static void showMessage(Context context, String string2) {
        Toast.makeText((Context)context, (CharSequence)string2, (int)0).show();
    }

    public static void sortListMap(ArrayList<HashMap<String, Object>> arrayList, String string2, boolean bl, boolean bl2) {
        Collections.sort(arrayList, new Comparator<HashMap<String, Object>>(bl, string2, bl2){
            private final boolean val$ascending;
            private final boolean val$isNumber;
            private final String val$key;
            {
                this.val$isNumber = bl;
                this.val$key = string2;
                this.val$ascending = bl2;
            }

            /*
             * Enabled force condition propagation
             * Lifted jumps to return sites
             */
            @Override
            public int compare(HashMap<String, Object> hashMap, HashMap<String, Object> hashMap2) {
                int n = -1;
                if (this.val$isNumber) {
                    int n2 = Integer.valueOf(hashMap.get(this.val$key).toString());
                    int n3 = Integer.valueOf(hashMap2.get(this.val$key).toString());
                    if (this.val$ascending) {
                        if (n2 < n3) {
                            return n;
                        }
                        if (n2 >= n3) return 0;
                        return 1;
                    }
                    if (n2 > n3) return n;
                    if (n2 <= n3) return 0;
                    return 1;
                }
                if (!this.val$ascending) return hashMap2.get(this.val$key).toString().compareTo(hashMap.get(this.val$key).toString());
                return hashMap.get(this.val$key).toString().compareTo(hashMap2.get(this.val$key).toString());
            }
        });
    }
}

