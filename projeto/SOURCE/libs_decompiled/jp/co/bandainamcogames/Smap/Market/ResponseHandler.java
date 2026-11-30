/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.PendingIntent
 *  android.content.Context
 *  android.content.Intent
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.Market;

import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.util.Log;
import jp.co.bandainamcogames.Smap.Market.BillingService;
import jp.co.bandainamcogames.Smap.Market.Consts;
import jp.co.bandainamcogames.Smap.Market.PurchaseDatabase;
import jp.co.bandainamcogames.Smap.Market.PurchaseObserver;

public class ResponseHandler {
    private static final String TAG = "ResponseHandler";
    private static PurchaseObserver sPurchaseObserver;

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static void buyPageIntentResponse(PendingIntent pendingIntent, Intent intent) {
        if (sPurchaseObserver == null) {
            Log.d((String)TAG, (String)"UI is not running");
            return;
        }
        sPurchaseObserver.startBuyPageActivity(pendingIntent, intent);
    }

    public static void checkBillingSupportedResponse(boolean bl) {
        if (sPurchaseObserver != null) {
            sPurchaseObserver.onBillingSupported(bl);
        }
    }

    public static void purchaseResponse(Context context, Consts.PurchaseState purchaseState, String string2, String string3, long l, String string4) {
        new Thread(new Runnable(context, string3, string2, purchaseState, l, string4){
            final Context val$context;
            final String val$developerPayload;
            final String val$orderId;
            final String val$productId;
            final Consts.PurchaseState val$purchaseState;
            final long val$purchaseTime;
            {
                this.val$context = context;
                this.val$orderId = string2;
                this.val$productId = string3;
                this.val$purchaseState = purchaseState;
                this.val$purchaseTime = l;
                this.val$developerPayload = string4;
            }

            /*
             * Enabled aggressive block sorting
             * Enabled unnecessary exception pruning
             * Enabled aggressive exception aggregation
             */
            @Override
            public void run() {
                PurchaseDatabase purchaseDatabase = new PurchaseDatabase(this.val$context);
                int n = purchaseDatabase.updatePurchase(this.val$orderId, this.val$productId, this.val$purchaseState, this.val$purchaseTime, this.val$developerPayload);
                purchaseDatabase.close();
                synchronized (ResponseHandler.class) {
                    if (sPurchaseObserver != null) {
                        sPurchaseObserver.postPurchaseStateChange(this.val$purchaseState, this.val$productId, n, this.val$purchaseTime, this.val$developerPayload);
                    }
                    return;
                }
            }
        }).start();
    }

    public static void register(PurchaseObserver purchaseObserver) {
        synchronized (ResponseHandler.class) {
            sPurchaseObserver = purchaseObserver;
            return;
        }
    }

    public static void responseCodeReceived(Context context, BillingService.RequestPurchase requestPurchase, Consts.ResponseCode responseCode) {
        if (sPurchaseObserver != null) {
            sPurchaseObserver.onRequestPurchaseResponse(requestPurchase, responseCode);
        }
    }

    public static void responseCodeReceived(Context context, BillingService.RestoreTransactions restoreTransactions, Consts.ResponseCode responseCode) {
        if (sPurchaseObserver != null) {
            sPurchaseObserver.onRestoreTransactionsResponse(restoreTransactions, responseCode);
        }
    }

    public static void unregister(PurchaseObserver purchaseObserver) {
        synchronized (ResponseHandler.class) {
            sPurchaseObserver = null;
            return;
        }
    }
}

