/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.graphics.Bitmap
 *  android.os.Handler
 *  android.os.Message
 *  android.text.SpannableStringBuilder
 *  android.widget.TextView
 *  jp.co.bandainamcogames.Smap.util.HttpControl
 *  org.json.JSONObject
 */
package jp.co.bandainamcogames.Smap.SmapSample;

import android.app.Activity;
import android.graphics.Bitmap;
import android.os.Handler;
import android.os.Message;
import android.text.SpannableStringBuilder;
import android.widget.TextView;
import java.security.KeyFactory;
import java.security.MessageDigest;
import java.security.PublicKey;
import java.security.Signature;
import java.security.spec.KeySpec;
import java.security.spec.X509EncodedKeySpec;
import java.util.ArrayList;
import java.util.List;
import jp.co.bandainamcogames.Smap.Market.util.Base64;
import jp.co.bandainamcogames.Smap.util.HttpControl;
import org.json.JSONObject;

public class SmapaCommon {
    public static final String APP_ID = "com.gdgohan.tapbattle";
    public static final String APP_NAME = "touhouflowerstap";
    public static String SMAPA_RESOUCEKEY = "";
    public static final String SMAPA_URL = "https://smap-a.channel.or.jp/purchase";
    public static byte[] a = null;
    public static List<ItemList> mItemList = new ArrayList<ItemList>();

    public static void clearStatic() {
        mItemList.clear();
        ReceiptData.setInfo(null);
        ReceiptData.setReceipt(null, null);
    }

    /*
     * WARNING - void declaration
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static String data2checksum(byte[] object) {
        void var0_3;
        Object object2;
        try {
            object2 = MessageDigest.getInstance("SHA1");
            ((MessageDigest)object2).update((byte[])object);
            byte[] byArray = ((MessageDigest)object2).digest();
            object2 = new StringBuffer();
            for (int i = 0; byArray.length > i; ++i) {
                ((StringBuffer)object2).append(String.format("%x", byArray[i]));
            }
        }
        catch (Exception exception) {
            return var0_3;
        }
        String string2 = ((StringBuffer)object2).toString();
        return var0_3;
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static boolean dataSignatureCheckEasy(Activity activity, byte[] byArray, String string2) {
        if (SmapaCommon.data2checksum(byArray).equals(string2)) return true;
        return false;
    }

    /*
     * WARNING - void declaration
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static boolean dataSignatureCheckNormal(Activity object, byte[] object2, String object3, String object4, String string2, String string3, String string4) {
        void var6_8;
        void var5_7;
        String string5;
        Object object5;
        void var4_6;
        boolean bl = false;
        if (!var4_6.equals(object5)) {
            return bl;
        }
        boolean bl2 = bl;
        if (!SmapaCommon.dataSignatureCheckEasy(object, (byte[])string5, (String)var5_7)) return bl2;
        String string6 = var6_8.replace("\n", "");
        string5 = (String)var5_7 + ((void)string5).length + (String)var4_6;
        try {
            Object object6;
            object6 = Base64.decode(((String)object6).getBytes());
            object5 = new X509EncodedKeySpec((byte[])object6);
            object5 = KeyFactory.getInstance("RSA").generatePublic((KeySpec)object5);
            object6 = Signature.getInstance("SHA1withRSA");
            ((Signature)object6).initVerify((PublicKey)object5);
            ((Signature)object6).update(string5.getBytes());
            boolean bl3 = ((Signature)object6).verify(Base64.decode(string6));
            bl2 = bl;
            if (!bl3) return bl2;
            return true;
        }
        catch (Exception exception) {
            return bl;
        }
    }

    public static void log_input(Handler handler, String string2, String string3, boolean bl) {
        string3 = string2 + ":" + string3;
        string2 = new Message();
        ((Message)string2).obj = string3;
        if (bl) {
            // empty if block
        }
        handler.sendMessage((Message)string2);
    }

    public static void log_out(TextView textView, String string2) {
        SpannableStringBuilder spannableStringBuilder = new SpannableStringBuilder(textView.getText());
        spannableStringBuilder.append('\n');
        spannableStringBuilder.append((CharSequence)string2);
        textView.setText((CharSequence)spannableStringBuilder);
    }

    public static byte[] mpkb() {
        return a;
    }

    public static void set(String string2) {
        SMAPA_RESOUCEKEY = string2;
    }

    public static void set(byte[] byArray) {
        a = byArray;
    }

    public static String smapAccess(String string2) {
        return HttpControl.connectPost((String)SMAPA_URL, (String)string2);
    }

    public static class ItemList {
        public int attr_datano = -1;
        public String attribute = null;
        public int[] data = null;
        public int dataType = 0;
        public Bitmap icon_bmp = null;
        public boolean icon_flg = false;
        public String item_id = null;
        public String item_name = "";
        public String item_rev = null;
        public String product_id = null;
        public String type = null;

        /*
         * Enabled force condition propagation
         * Lifted jumps to return sites
         */
        public ItemList(String string2, JSONObject jSONObject) {
            try {
                this.type = string2;
                this.product_id = jSONObject.getString("product_id");
                this.item_id = jSONObject.getString("resource_id");
                this.item_rev = jSONObject.getString("resource_rev");
                this.attribute = jSONObject.getString("attribute");
                this.icon_flg = jSONObject.getBoolean("icon");
                return;
            }
            catch (Exception exception) {
                this.product_id = null;
                return;
            }
        }

        /*
         * Enabled force condition propagation
         * Lifted jumps to return sites
         */
        public int getDataNo() {
            try {
                return Integer.parseInt(this.attribute.substring(this.attribute.length() - 2));
            }
            catch (Exception exception) {
                return -1;
            }
        }

        public void setIconBitmap(Bitmap bitmap) {
            this.icon_bmp = bitmap;
        }
    }

    public static class ReceiptData {
        public static ItemList itemInfo;
        public static String signature;
        public static String signedData;

        public static void setInfo(ItemList itemList) {
            itemInfo = itemList;
        }

        public static void setReceipt(String string2, String string3) {
            signedData = string2;
            signature = string3;
        }
    }
}

