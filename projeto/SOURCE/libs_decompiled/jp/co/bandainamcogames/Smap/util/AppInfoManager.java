/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.os.Build
 *  android.os.Build$VERSION
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.util;

import android.app.Activity;
import android.os.Build;
import android.util.Log;
import java.util.UUID;

public class AppInfoManager {
    public static String _app_id = null;
    public static String _app_name = null;
    public static String _app_rev;
    public static String _app_ver;
    public static String _ostype;
    public static String _uniq_id;

    static {
        _app_ver = null;
        _app_rev = null;
        _ostype = null;
        _uniq_id = null;
    }

    /*
     * Loose catch block
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    public static boolean init(Activity object, String string2, int n) {
        _app_id = object.getPackageName();
        {
            catch (Exception exception) {
                Log.e((String)"AppInfoManager", (String)("init error:" + exception));
                return false;
            }
        }
        try {
            String[] stringArray = _app_id.split("\\.");
            _app_name = stringArray[stringArray.length - 1];
        }
        catch (Exception exception) {}
        try {
            _app_ver = object.getPackageManager().getPackageInfo((String)AppInfoManager._app_id, (int)128).versionName;
        }
        catch (Exception exception) {}
        object = new StringBuilder();
        _app_rev = ((StringBuilder)object).append("").append(n).toString();
        object = new StringBuilder();
        _ostype = ((StringBuilder)object).append(Build.MODEL).append("/").append("Android ").append(Build.VERSION.RELEASE).toString();
        try {
            _uniq_id = UUID.nameUUIDFromBytes(string2.getBytes()).toString();
            return true;
        }
        catch (Exception exception) {
            _uniq_id = null;
            return true;
        }
    }
}

