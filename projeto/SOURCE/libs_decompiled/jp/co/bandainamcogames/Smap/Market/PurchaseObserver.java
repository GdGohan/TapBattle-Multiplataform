/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.app.PendingIntent
 *  android.app.PendingIntent$CanceledException
 *  android.content.Context
 *  android.content.Intent
 *  android.content.IntentSender
 *  android.os.Handler
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.Market;

import android.app.Activity;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.content.IntentSender;
import android.os.Handler;
import android.util.Log;
import java.lang.reflect.Method;
import jp.co.bandainamcogames.Smap.Market.BillingService;
import jp.co.bandainamcogames.Smap.Market.Consts;

public abstract class PurchaseObserver {
    private static final Class[] START_INTENT_SENDER_SIG = new Class[]{IntentSender.class, Intent.class, Integer.TYPE, Integer.TYPE, Integer.TYPE};
    private static final String TAG = "PurchaseObserver";
    private final Activity mActivity;
    private final Handler mHandler;
    private Method mStartIntentSender;
    private Object[] mStartIntentSenderArgs = new Object[5];

    public PurchaseObserver(Activity activity, Handler handler) {
        this.mActivity = activity;
        this.mHandler = handler;
        this.initCompatibilityLayer();
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private void initCompatibilityLayer() {
        try {
            this.mStartIntentSender = this.mActivity.getClass().getMethod("startIntentSender", START_INTENT_SENDER_SIG);
            return;
        }
        catch (SecurityException securityException) {
            this.mStartIntentSender = null;
            return;
        }
        catch (NoSuchMethodException noSuchMethodException) {
            this.mStartIntentSender = null;
            return;
        }
    }

    public abstract void onBillingSupported(boolean var1);

    public abstract void onPurchaseStateChange(Consts.PurchaseState var1, String var2, int var3, long var4, String var6);

    public abstract void onRequestPurchaseResponse(BillingService.RequestPurchase var1, Consts.ResponseCode var2);

    public abstract void onRestoreTransactionsResponse(BillingService.RestoreTransactions var1, Consts.ResponseCode var2);

    void postPurchaseStateChange(Consts.PurchaseState purchaseState, String string2, int n, long l, String string3) {
        this.mHandler.post(new Runnable(this, purchaseState, string2, n, l, string3){
            final PurchaseObserver this$0;
            final String val$developerPayload;
            final String val$itemId;
            final Consts.PurchaseState val$purchaseState;
            final long val$purchaseTime;
            final int val$quantity;
            {
                this.this$0 = purchaseObserver;
                this.val$purchaseState = purchaseState;
                this.val$itemId = string2;
                this.val$quantity = n;
                this.val$purchaseTime = l;
                this.val$developerPayload = string3;
            }

            @Override
            public void run() {
                this.this$0.onPurchaseStateChange(this.val$purchaseState, this.val$itemId, this.val$quantity, this.val$purchaseTime, this.val$developerPayload);
            }
        });
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    void startBuyPageActivity(PendingIntent pendingIntent, Intent intent) {
        if (this.mStartIntentSender != null) {
            try {
                this.mStartIntentSenderArgs[0] = pendingIntent.getIntentSender();
                this.mStartIntentSenderArgs[1] = intent;
                this.mStartIntentSenderArgs[2] = 0;
                this.mStartIntentSenderArgs[3] = 0;
                this.mStartIntentSenderArgs[4] = 0;
                this.mStartIntentSender.invoke((Object)this.mActivity, this.mStartIntentSenderArgs);
                return;
            }
            catch (Exception exception) {
                Log.e((String)TAG, (String)"error starting activity", (Throwable)exception);
                return;
            }
        }
        try {
            pendingIntent.send((Context)this.mActivity, 0, intent);
            return;
        }
        catch (PendingIntent.CanceledException canceledException) {
            Log.e((String)TAG, (String)"error starting activity", (Throwable)canceledException);
            return;
        }
    }
}

