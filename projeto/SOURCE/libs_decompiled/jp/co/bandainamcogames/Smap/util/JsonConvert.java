/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.util.Log
 *  org.json.JSONArray
 *  org.json.JSONException
 *  org.json.JSONObject
 */
package jp.co.bandainamcogames.Smap.util;

import android.util.Log;
import java.util.Map;
import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

public class JsonConvert {
    private static final String REQKEY_METHOD = "method";
    private static final String REQKEY_PARAMS = "params";
    private static final String RESKEY_ERROR = "error";
    private static final String RESKEY_RESULT = "result";

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private static JSONObject checkJson(String charSequence) {
        JSONObject jSONObject;
        block4: {
            int n;
            Object var3_2 = null;
            try {
                jSONObject = new JSONObject((String)charSequence);
                if (jSONObject.isNull(RESKEY_ERROR) || (n = jSONObject.getInt(RESKEY_ERROR)) == 0) break block4;
            }
            catch (Exception exception) {
                Log.e((String)"JsonConvert", (String)("Json convert error:" + exception));
                return var3_2;
            }
            charSequence = new StringBuilder();
            Log.e((String)"JsonConvert", (String)((StringBuilder)charSequence).append("Json error no:").append(n).toString());
            return var3_2;
        }
        boolean bl = jSONObject.isNull(RESKEY_RESULT);
        if (bl) return null;
        return jSONObject;
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static JSONArray getResultArray(String string2) {
        Object var1_2 = null;
        if ((string2 = JsonConvert.checkJson(string2)) == null) {
            return var1_2;
        }
        try {
            return string2.getJSONArray(RESKEY_RESULT);
        }
        catch (JSONException jSONException) {
            Log.e((String)"JsonConvert", (String)("getResultArray error:" + (Object)((Object)jSONException)));
            return var1_2;
        }
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static JSONObject getResultObj(String string2) {
        Object var1_2 = null;
        if ((string2 = JsonConvert.checkJson(string2)) == null) {
            return var1_2;
        }
        try {
            return string2.getJSONObject(RESKEY_RESULT);
        }
        catch (JSONException jSONException) {
            Log.e((String)"JsonConvert", (String)("getResultObj error:" + (Object)((Object)jSONException)));
            return var1_2;
        }
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static String makeRequestJsonString(String string2, Map<String, String> jSONArray) {
        try {
            JSONObject jSONObject = new JSONObject((Map)jSONArray);
            jSONArray = new JSONArray();
            jSONArray.put((Object)jSONObject);
            jSONObject = new JSONObject();
            jSONObject.put(REQKEY_METHOD, (Object)string2);
            jSONObject.put(REQKEY_PARAMS, (Object)jSONArray);
            return jSONObject.toString();
        }
        catch (Exception exception) {
            Log.e((String)"JsonConvert", (String)("Json string error:" + exception));
            return null;
        }
    }
}

