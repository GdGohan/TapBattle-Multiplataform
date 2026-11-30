/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.PendingIntent
 *  android.app.Service
 *  android.content.ComponentName
 *  android.content.Context
 *  android.content.Intent
 *  android.content.ServiceConnection
 *  android.os.Bundle
 *  android.os.IBinder
 *  android.os.RemoteException
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.Market;

import android.app.PendingIntent;
import android.app.Service;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.os.Bundle;
import android.os.IBinder;
import android.os.RemoteException;
import android.util.Log;
import com.android.vending.billing.IMarketBillingService;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedList;
import jp.co.bandainamcogames.Smap.Market.Consts;
import jp.co.bandainamcogames.Smap.Market.ResponseHandler;
import jp.co.bandainamcogames.Smap.Market.Security;

public class BillingService
extends Service
implements ServiceConnection {
    private static final String TAG = "BillingService";
    private static LinkedList<BillingRequest> mPendingRequests = new LinkedList();
    private static HashMap<Long, BillingRequest> mSentRequests = new HashMap();
    private static IMarketBillingService mService;

    static /* synthetic */ IMarketBillingService access$202(IMarketBillingService iMarketBillingService) {
        mService = iMarketBillingService;
        return iMarketBillingService;
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private boolean bindToMarketBillingService() {
        block4: {
            boolean bl = true;
            try {
                Log.i((String)TAG, (String)"binding to Market billing service");
                Intent intent = new Intent("com.android.vending.billing.MarketBillingService.BIND");
                if (!this.bindService(intent, this, 1)) break block4;
            }
            catch (SecurityException securityException) {
                Log.e((String)TAG, (String)("Security exception: " + securityException));
                return false;
            }
            return bl;
        }
        Log.e((String)TAG, (String)"Could not bind to service.");
        return false;
    }

    private void checkResponseCode(long l, Consts.ResponseCode responseCode) {
        BillingRequest billingRequest = mSentRequests.get(l);
        if (billingRequest != null) {
            Log.d((String)TAG, (String)(billingRequest.getClass().getSimpleName() + ": " + (Object)((Object)responseCode)));
            billingRequest.responseCodeReceived(responseCode);
        }
        mSentRequests.remove(l);
    }

    private boolean confirmNotifications(int n, String[] stringArray) {
        return new ConfirmNotifications(this, n, stringArray).runRequest();
    }

    private boolean getPurchaseInformation(int n, String[] stringArray) {
        return new GetPurchaseInformation(this, n, stringArray).runRequest();
    }

    /*
     * Enabled aggressive block sorting
     */
    private void purchaseStateChanged(int n, String arrayList, String iterator) {
        if ((iterator = Security.verifyPurchase(arrayList, iterator)) == null) {
            return;
        }
        arrayList = new ArrayList();
        iterator = ((ArrayList)((Object)iterator)).iterator();
        while (true) {
            if (!iterator.hasNext()) {
                if (arrayList.isEmpty()) return;
                this.confirmNotifications(n, arrayList.toArray(new String[arrayList.size()]));
                return;
            }
            Security.VerifiedPurchase verifiedPurchase = (Security.VerifiedPurchase)iterator.next();
            if (verifiedPurchase.notificationId != null) {
                arrayList.add(verifiedPurchase.notificationId);
            }
            ResponseHandler.purchaseResponse((Context)this, verifiedPurchase.purchaseState, verifiedPurchase.productId, verifiedPurchase.orderId, verifiedPurchase.purchaseTime, verifiedPurchase.developerPayload);
        }
    }

    /*
     * Enabled aggressive block sorting
     */
    private void runPendingRequests() {
        int n = -1;
        while (true) {
            BillingRequest billingRequest;
            if ((billingRequest = mPendingRequests.peek()) == null) {
                if (n < 0) return;
                Log.i((String)TAG, (String)("stopping service, startId: " + n));
                this.stopSelf(n);
                return;
            }
            if (!billingRequest.runIfConnected()) {
                this.bindToMarketBillingService();
                return;
            }
            mPendingRequests.remove();
            if (n >= billingRequest.getStartId()) continue;
            n = billingRequest.getStartId();
        }
    }

    public boolean checkBillingSupported() {
        return new CheckBillingSupported(this).runRequest();
    }

    /*
     * Enabled aggressive block sorting
     */
    public void handleCommand(Intent intent, int n) {
        String string2 = intent.getAction();
        Log.i((String)TAG, (String)("handleCommand() action: " + string2));
        if ("com.example.dungeons.CONFIRM_NOTIFICATION".equals(string2)) {
            this.confirmNotifications(n, intent.getStringArrayExtra("notification_id"));
            return;
        }
        if ("com.example.dungeons.GET_PURCHASE_INFORMATION".equals(string2)) {
            this.getPurchaseInformation(n, new String[]{intent.getStringExtra("notification_id")});
            return;
        }
        if ("com.android.vending.billing.PURCHASE_STATE_CHANGED".equals(string2)) {
            this.purchaseStateChanged(n, intent.getStringExtra("inapp_signed_data"), intent.getStringExtra("inapp_signature"));
            return;
        }
        if (!"com.android.vending.billing.RESPONSE_CODE".equals(string2)) return;
        this.checkResponseCode(intent.getLongExtra("request_id", -1L), Consts.ResponseCode.valueOf(intent.getIntExtra("response_code", Consts.ResponseCode.RESULT_ERROR.ordinal())));
    }

    public IBinder onBind(Intent intent) {
        return null;
    }

    public void onServiceConnected(ComponentName componentName, IBinder iBinder) {
        Log.d((String)TAG, (String)"Billing service connected");
        mService = IMarketBillingService.Stub.asInterface(iBinder);
        this.runPendingRequests();
    }

    public void onServiceDisconnected(ComponentName componentName) {
        Log.w((String)TAG, (String)"Billing service disconnected");
        mService = null;
    }

    public void onStart(Intent intent, int n) {
        this.handleCommand(intent, n);
    }

    public boolean requestPurchase(String string2, String string3) {
        return new RequestPurchase(this, string2, string3).runRequest();
    }

    public boolean restoreTransactions() {
        return new RestoreTransactions(this).runRequest();
    }

    public void setContext(Context context) {
        this.attachBaseContext(context);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public void unbind() {
        try {
            this.unbindService(this);
            return;
        }
        catch (IllegalArgumentException illegalArgumentException) {
            return;
        }
    }

    abstract class BillingRequest {
        protected long mRequestId;
        private final int mStartId;
        final BillingService this$0;

        public BillingRequest(BillingService billingService, int n) {
            this.this$0 = billingService;
            this.mStartId = n;
        }

        public int getStartId() {
            return this.mStartId;
        }

        protected void logResponseCode(String string2, Bundle object) {
            object = Consts.ResponseCode.valueOf(object.getInt("RESPONSE_CODE"));
            Log.e((String)BillingService.TAG, (String)(string2 + " received " + ((Enum)object).toString()));
        }

        protected Bundle makeRequestBundle(String string2) {
            Bundle bundle = new Bundle();
            bundle.putString("BILLING_REQUEST", string2);
            bundle.putInt("API_VERSION", 1);
            bundle.putString("PACKAGE_NAME", this.this$0.getPackageName());
            return bundle;
        }

        protected void onRemoteException(RemoteException remoteException) {
            Log.w((String)BillingService.TAG, (String)"remote billing service crashed");
            BillingService.access$202(null);
        }

        protected void responseCodeReceived(Consts.ResponseCode responseCode) {
        }

        protected abstract long run() throws RemoteException;

        /*
         * Enabled force condition propagation
         * Lifted jumps to return sites
         */
        public boolean runIfConnected() {
            Log.d((String)BillingService.TAG, (String)this.getClass().getSimpleName());
            if (mService == null) return false;
            try {
                this.mRequestId = this.run();
                StringBuilder stringBuilder = new StringBuilder();
                Log.d((String)BillingService.TAG, (String)stringBuilder.append("request id: ").append(this.mRequestId).toString());
                if (this.mRequestId < 0L) return true;
                mSentRequests.put(this.mRequestId, this);
                return true;
            }
            catch (RemoteException remoteException) {
                this.onRemoteException(remoteException);
            }
            return false;
        }

        /*
         * Enabled force condition propagation
         * Lifted jumps to return sites
         */
        public boolean runRequest() {
            boolean bl = true;
            if (this.runIfConnected()) {
                return bl;
            }
            if (!this.this$0.bindToMarketBillingService()) return false;
            mPendingRequests.add(this);
            return bl;
        }
    }

    class CheckBillingSupported
    extends BillingRequest {
        final BillingService this$0;

        public CheckBillingSupported(BillingService billingService) {
            this.this$0 = billingService;
            super(billingService, -1);
        }

        /*
         * Enabled aggressive block sorting
         */
        @Override
        protected long run() throws RemoteException {
            Bundle bundle = this.makeRequestBundle("CHECK_BILLING_SUPPORTED");
            int n = mService.sendBillingRequest(bundle).getInt("RESPONSE_CODE");
            Log.i((String)BillingService.TAG, (String)("CheckBillingSupported response code: " + (Object)((Object)Consts.ResponseCode.valueOf(n))));
            boolean bl = n == Consts.ResponseCode.RESULT_OK.ordinal();
            ResponseHandler.checkBillingSupportedResponse(bl);
            return Consts.BILLING_RESPONSE_INVALID_REQUEST_ID;
        }
    }

    class ConfirmNotifications
    extends BillingRequest {
        final String[] mNotifyIds;
        final BillingService this$0;

        public ConfirmNotifications(BillingService billingService, int n, String[] stringArray) {
            this.this$0 = billingService;
            super(billingService, n);
            this.mNotifyIds = stringArray;
        }

        @Override
        protected long run() throws RemoteException {
            Bundle bundle = this.makeRequestBundle("CONFIRM_NOTIFICATIONS");
            bundle.putStringArray("NOTIFY_IDS", this.mNotifyIds);
            bundle = mService.sendBillingRequest(bundle);
            this.logResponseCode("confirmNotifications", bundle);
            return bundle.getLong("REQUEST_ID", Consts.BILLING_RESPONSE_INVALID_REQUEST_ID);
        }
    }

    class GetPurchaseInformation
    extends BillingRequest {
        long mNonce;
        final String[] mNotifyIds;
        final BillingService this$0;

        public GetPurchaseInformation(BillingService billingService, int n, String[] stringArray) {
            this.this$0 = billingService;
            super(billingService, n);
            this.mNotifyIds = stringArray;
        }

        @Override
        protected void onRemoteException(RemoteException remoteException) {
            super.onRemoteException(remoteException);
            Security.removeNonce(this.mNonce);
        }

        @Override
        protected long run() throws RemoteException {
            this.mNonce = Security.generateNonce();
            Bundle bundle = this.makeRequestBundle("GET_PURCHASE_INFORMATION");
            bundle.putLong("NONCE", this.mNonce);
            bundle.putStringArray("NOTIFY_IDS", this.mNotifyIds);
            bundle = mService.sendBillingRequest(bundle);
            this.logResponseCode("getPurchaseInformation", bundle);
            return bundle.getLong("REQUEST_ID", Consts.BILLING_RESPONSE_INVALID_REQUEST_ID);
        }
    }

    public class RequestPurchase
    extends BillingRequest {
        public final String mDeveloperPayload;
        public final String mProductId;
        final BillingService this$0;

        public RequestPurchase(BillingService billingService, String string2) {
            this(billingService, string2, null);
        }

        public RequestPurchase(BillingService billingService, String string2, String string3) {
            this.this$0 = billingService;
            super(billingService, -1);
            this.mProductId = string2;
            this.mDeveloperPayload = string3;
        }

        @Override
        protected void responseCodeReceived(Consts.ResponseCode responseCode) {
            ResponseHandler.responseCodeReceived((Context)this.this$0, this, responseCode);
        }

        /*
         * Enabled force condition propagation
         * Lifted jumps to return sites
         */
        @Override
        protected long run() throws RemoteException {
            PendingIntent pendingIntent;
            Bundle bundle = this.makeRequestBundle("REQUEST_PURCHASE");
            bundle.putString("ITEM_ID", this.mProductId);
            if (this.mDeveloperPayload != null) {
                bundle.putString("DEVELOPER_PAYLOAD", this.mDeveloperPayload);
            }
            if ((pendingIntent = (PendingIntent)(bundle = mService.sendBillingRequest(bundle)).getParcelable("PURCHASE_INTENT")) == null) {
                Log.e((String)BillingService.TAG, (String)"Error with requestPurchase");
                return Consts.BILLING_RESPONSE_INVALID_REQUEST_ID;
            }
            ResponseHandler.buyPageIntentResponse(pendingIntent, new Intent());
            return bundle.getLong("REQUEST_ID", Consts.BILLING_RESPONSE_INVALID_REQUEST_ID);
        }
    }

    public class RestoreTransactions
    extends BillingRequest {
        long mNonce;
        final BillingService this$0;

        public RestoreTransactions(BillingService billingService) {
            this.this$0 = billingService;
            super(billingService, -1);
        }

        @Override
        protected void onRemoteException(RemoteException remoteException) {
            super.onRemoteException(remoteException);
            Security.removeNonce(this.mNonce);
        }

        @Override
        protected void responseCodeReceived(Consts.ResponseCode responseCode) {
            ResponseHandler.responseCodeReceived((Context)this.this$0, this, responseCode);
        }

        @Override
        protected long run() throws RemoteException {
            this.mNonce = Security.generateNonce();
            Bundle bundle = this.makeRequestBundle("RESTORE_TRANSACTIONS");
            bundle.putLong("NONCE", this.mNonce);
            bundle = mService.sendBillingRequest(bundle);
            this.logResponseCode("restoreTransactions", bundle);
            return bundle.getLong("REQUEST_ID", Consts.BILLING_RESPONSE_INVALID_REQUEST_ID);
        }
    }
}

