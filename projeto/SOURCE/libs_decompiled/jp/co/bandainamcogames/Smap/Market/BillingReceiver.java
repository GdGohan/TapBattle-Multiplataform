/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.content.BroadcastReceiver
 *  android.content.Context
 *  android.content.Intent
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.Market;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.util.Log;
import jp.co.bandainamcogames.Smap.Market.BillingService;
import jp.co.bandainamcogames.Smap.Market.Consts;

public class BillingReceiver
extends BroadcastReceiver {
    private static final String TAG = "BillingReceiver";

    private void checkResponseCode(Context context, long l, int n) {
        Intent intent = new Intent("com.android.vending.billing.RESPONSE_CODE");
        intent.setClass(context, BillingService.class);
        intent.putExtra("request_id", l);
        intent.putExtra("response_code", n);
        context.startService(intent);
    }

    private void notify(Context context, String string2) {
        Intent intent = new Intent("com.example.dungeons.GET_PURCHASE_INFORMATION");
        intent.setClass(context, BillingService.class);
        intent.putExtra("notification_id", string2);
        context.startService(intent);
    }

    private void purchaseStateChanged(Context context, String string2, String string3) {
        Intent intent = new Intent("com.android.vending.billing.PURCHASE_STATE_CHANGED");
        intent.setClass(context, BillingService.class);
        intent.putExtra("inapp_signed_data", string2);
        intent.putExtra("inapp_signature", string3);
        context.startService(intent);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public void onReceive(Context context, Intent object) {
        String string2 = object.getAction();
        if ("com.android.vending.billing.PURCHASE_STATE_CHANGED".equals(string2)) {
            this.purchaseStateChanged(context, object.getStringExtra("inapp_signed_data"), object.getStringExtra("inapp_signature"));
            return;
        }
        if ("com.android.vending.billing.IN_APP_NOTIFY".equals(string2)) {
            String string3 = object.getStringExtra("notification_id");
            Log.i((String)TAG, (String)("notifyId: " + string3));
            this.notify(context, string3);
            return;
        }
        if ("com.android.vending.billing.RESPONSE_CODE".equals(string2)) {
            this.checkResponseCode(context, object.getLongExtra("request_id", -1L), object.getIntExtra("response_code", Consts.ResponseCode.RESULT_ERROR.ordinal()));
            return;
        }
        Log.w((String)TAG, (String)("unexpected action: " + string2));
    }
}

