/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.graphics.Bitmap
 *  android.graphics.BitmapFactory
 *  android.os.Bundle
 *  android.os.Handler
 *  android.os.Message
 *  android.util.Log
 *  android.widget.ImageView
 *  android.widget.TextView
 *  jp.co.bandainamcogames.Smap.util.HttpControl
 */
package jp.co.bandainamcogames.Smap.SmapSample;

import android.app.Activity;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.Bundle;
import android.os.Handler;
import android.os.Message;
import android.util.Log;
import android.widget.ImageView;
import android.widget.TextView;
import java.util.HashMap;
import jp.co.bandainamcogames.Smap.SmapSample.SmapaCommon;
import jp.co.bandainamcogames.Smap.util.AppInfoManager;
import jp.co.bandainamcogames.Smap.util.HttpControl;
import jp.co.bandainamcogames.Smap.util.JsonConvert;

public class SignatureActivity
extends Activity
implements Runnable {
    private final Handler handler = new Handler(this){
        final SignatureActivity this$0;
        {
            this.this$0 = signatureActivity;
        }

        public void handleMessage(Message message) {
            SmapaCommon.log_out(this.this$0.mLogTextView, (String)message.obj);
        }
    };
    private final Handler handler2 = new Handler(this){
        final SignatureActivity this$0;
        {
            this.this$0 = signatureActivity;
        }

        public void handleMessage(Message message) {
            this.this$0.mImageView.setImageBitmap((Bitmap)message.obj);
        }
    };
    private ImageView mImageView;
    private TextView mLogTextView;

    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        new Thread(this).start();
    }

    /*
     * Loose catch block
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    @Override
    public void run() {
        int n;
        int n2;
        String string2;
        Object object;
        Object object2;
        block23: {
            block26: {
                Object object3;
                block27: {
                    int n3;
                    String string3;
                    block21: {
                        String string4;
                        block25: {
                            block24: {
                                object2 = SmapaCommon.ReceiptData.itemInfo;
                                string4 = "list".equals(((SmapaCommon.ItemList)object2).type) ? "resource" : "rresource";
                                object = new HashMap<String, String>();
                                object.put("app_id", AppInfoManager._app_id);
                                object.put("product_id", ((SmapaCommon.ItemList)object2).product_id);
                                object.put("uuid", AppInfoManager._uniq_id);
                                object.put("resource_rev", ((SmapaCommon.ItemList)object2).item_rev);
                                object.put("signedData", SmapaCommon.ReceiptData.signedData);
                                object.put("signature", SmapaCommon.ReceiptData.signature);
                                object.put("ostype", AppInfoManager._ostype);
                                object2 = JsonConvert.makeRequestJsonString(string4, object);
                                SmapaCommon.log_input(this.handler, string4, "\u60c5\u5831\u53d6\u5f97", false);
                                object = SmapaCommon.smapAccess((String)object2);
                                if (object != null) break block24;
                                SmapaCommon.log_input(this.handler, string4, "\u30cd\u30c3\u30c8\u30ef\u30fc\u30af\u63a5\u7d9a\u306b\u5931\u6557", true);
                                object2 = null;
                                string2 = null;
                                string3 = null;
                                object = null;
                                n2 = 0;
                                n = 0;
                                break block21;
                            }
                            object2 = JsonConvert.getResultObj((String)object);
                            if (object2 != null) break block25;
                            SmapaCommon.log_input(this.handler, string4, "json \u30a8\u30e9\u30fc => " + (String)object, true);
                            object2 = null;
                            string2 = null;
                            string3 = null;
                            object = null;
                            n2 = 0;
                            n = 0;
                            break block21;
                        }
                        object3 = object2.getString("url");
                        string3 = object2.getString("sign");
                        {
                            catch (Exception exception) {
                                object = null;
                                string2 = null;
                                string3 = null;
                                n = 0;
                                break block22;
                            }
                        }
                        object2 = object2.getJSONObject("meta_data");
                        string2 = object2.getString("checksum");
                        {
                            catch (Exception exception) {
                                object = null;
                                string2 = null;
                                n = 0;
                                break block22;
                            }
                        }
                        object = object2.getString("uuid");
                        {
                            catch (Exception exception) {
                                object = null;
                                n = 0;
                                break block22;
                            }
                        }
                        n = object2.getInt("size");
                        object2 = new StringBuilder();
                        Log.i((String)"SmapSample", (String)((StringBuilder)object2).append("url = ").append((String)object3).toString());
                        object2 = new StringBuilder();
                        Log.i((String)"SmapSample", (String)((StringBuilder)object2).append("sign = ").append(string3).toString());
                        object2 = new StringBuilder();
                        Log.i((String)"SmapSample", (String)((StringBuilder)object2).append("meta_chksum = ").append(string2).toString());
                        object2 = new StringBuilder();
                        Log.i((String)"SmapSample", (String)((StringBuilder)object2).append("meta_uuid = ").append((String)object).toString());
                        object2 = new StringBuilder();
                        Log.i((String)"SmapSample", (String)((StringBuilder)object2).append("meta_size = ").append(n).toString());
                        object2 = object;
                        n3 = 1;
                        object = object3;
                        n2 = n;
                        n = n3;
                        break block21;
                        {
                            catch (Exception exception) {}
                        }
                        catch (Exception exception) {
                            block22: {
                                object = null;
                                string2 = null;
                                string3 = null;
                                object3 = null;
                                n = 0;
                                break block22;
                                catch (Exception exception2) {
                                    n = 0;
                                }
                            }
                            SmapaCommon.log_input(this.handler, string4, "json \u306e\u5c55\u958b\u306b\u5931\u6557" + object2, true);
                            object2 = object;
                            n3 = 0;
                            object = object3;
                            n2 = n;
                            n = n3;
                        }
                    }
                    if (n == 0) break block26;
                    long l = System.currentTimeMillis();
                    SmapaCommon.log_input(this.handler, "\u30d0\u30a4\u30ca\u30ea\u53d6\u5f97", "" + n2 + "bytes\u306e\u30c7\u30fc\u30bf\u3092\u53d6\u5f97\u958b\u59cb", false);
                    object3 = HttpControl.connectGetBinary((String)object);
                    if (object3 == null) break block27;
                    n3 = (int)(System.currentTimeMillis() - l);
                    object = String.format("%d.%d", n3 / 1000, n3 / 100 % 100);
                    SmapaCommon.log_input(this.handler, "\u30d0\u30a4\u30ca\u30ea\u53d6\u5f97", "\u30c0\u30a6\u30f3\u30ed\u30fc\u30c9\u5b8c\u4e86(\u7d4c\u904e\u6642\u9593" + (String)object + "\u79d2)", false);
                    if (((Object)object3).length < 0x300000) {
                        SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u30ce\u30fc\u30de\u30eb\u30c1\u30a7\u30c3\u30af\u4e2d", false);
                        if (SmapaCommon.dataSignatureCheckNormal(this, (byte[])object3, SmapaCommon.SMAPA_RESOUCEKEY, AppInfoManager._uniq_id, (String)object2, string2, string3)) {
                            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u30ce\u30fc\u30de\u30eb\u30c1\u30a7\u30c3\u30af\u5b8c\u4e86", false);
                            object2 = object3;
                            break block23;
                        } else {
                            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u30c7\u30fc\u30bf\u4e0d\u6b63", true);
                            n = 0;
                            object2 = object3;
                        }
                        break block23;
                    } else {
                        SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u7c21\u6613\u30c1\u30a7\u30c3\u30af\u4e2d", false);
                        if (SmapaCommon.dataSignatureCheckEasy(this, (byte[])object3, string2)) {
                            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u7c21\u6613\u30c1\u30a7\u30c3\u30af\u5b8c\u4e86", false);
                            object2 = object3;
                            break block23;
                        } else {
                            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u30c7\u30fc\u30bf\u4e0d\u6b63", true);
                            n = 0;
                            object2 = object3;
                        }
                    }
                    break block23;
                }
                SmapaCommon.log_input(this.handler, "\u30d0\u30a4\u30ca\u30ea\u53d6\u5f97", "DL\u5931\u6557:" + (String)object, true);
                n = 0;
                object2 = object3;
                break block23;
            }
            object2 = null;
        }
        if (n == 0) return;
        object = SmapaCommon.ReceiptData.itemInfo;
        if (!"type=image".equals(((SmapaCommon.ItemList)object).attribute)) {
            object2 = "-----\n\u30c7\u30fc\u30bf\u30b5\u30a4\u30ba = " + n2 + "\n" + "attribute    = " + ((SmapaCommon.ItemList)object).attribute;
            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u60c5\u5831", (String)object2, false);
            return;
        }
        try {
            object2 = BitmapFactory.decodeByteArray((byte[])object2, (int)0, (int)((Object)object2).length);
            string2 = this.handler;
            object = new StringBuilder();
            SmapaCommon.log_input((Handler)string2, "\u30c7\u30fc\u30bf\u60c5\u5831", ((StringBuilder)object).append("<").append(object2.getWidth()).append(",").append(object2.getHeight()).append(">").toString(), false);
            object = new Message();
            ((Message)object).obj = object2;
            this.handler2.sendMessage((Message)object);
            return;
        }
        catch (Exception exception) {
            SmapaCommon.log_input(this.handler, "\u30c7\u30fc\u30bf\u30c1\u30a7\u30c3\u30af", "\u30c7\u30fc\u30bf\u304cimage\u5f62\u5f0f\u3067\u306a\u3044\u305f\u3081\u3001\u8868\u793a\u3067\u304d\u307e\u305b\u3093", true);
            return;
        }
    }
}

