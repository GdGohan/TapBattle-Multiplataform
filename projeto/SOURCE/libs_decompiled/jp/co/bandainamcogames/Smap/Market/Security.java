/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.text.TextUtils
 *  android.util.Log
 *  org.json.JSONArray
 *  org.json.JSONException
 *  org.json.JSONObject
 */
package jp.co.bandainamcogames.Smap.Market;

import android.text.TextUtils;
import android.util.Log;
import java.security.InvalidKeyException;
import java.security.KeyFactory;
import java.security.NoSuchAlgorithmException;
import java.security.PublicKey;
import java.security.SecureRandom;
import java.security.Signature;
import java.security.SignatureException;
import java.security.spec.InvalidKeySpecException;
import java.security.spec.X509EncodedKeySpec;
import java.util.ArrayList;
import java.util.HashSet;
import jp.co.bandainamcogames.Smap.Market.Consts;
import jp.co.bandainamcogames.Smap.Market.util.Base64;
import jp.co.bandainamcogames.Smap.Market.util.Base64DecoderException;
import jp.co.bandainamcogames.Smap.SmapSample.SmapaCommon;
import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

public class Security {
    private static final String KEY_FACTORY_ALGORITHM = "RSA";
    private static final SecureRandom RANDOM = new SecureRandom();
    private static final String SIGNATURE_ALGORITHM = "SHA1withRSA";
    private static final String TAG = "Security";
    private static HashSet<Long> sKnownNonces = new HashSet();

    public static long generateNonce() {
        long l = RANDOM.nextLong();
        sKnownNonces.add(l);
        return l;
    }

    public static PublicKey generatePublicKey(String object) {
        try {
            byte[] byArray = Base64.decode((String)object);
            object = KeyFactory.getInstance(KEY_FACTORY_ALGORITHM);
            X509EncodedKeySpec x509EncodedKeySpec = new X509EncodedKeySpec(byArray);
            object = ((KeyFactory)object).generatePublic(x509EncodedKeySpec);
            return object;
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {
            throw new RuntimeException(noSuchAlgorithmException);
        }
        catch (InvalidKeySpecException invalidKeySpecException) {
            Log.e((String)TAG, (String)"Invalid key specification.");
            throw new IllegalArgumentException(invalidKeySpecException);
        }
        catch (Base64DecoderException base64DecoderException) {
            Log.e((String)TAG, (String)"Base64 decoding failed.");
            throw new IllegalArgumentException(base64DecoderException);
        }
    }

    public static boolean isNonceKnown(long l) {
        return sKnownNonces.contains(l);
    }

    public static void removeNonce(long l) {
        sKnownNonces.remove(l);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public static boolean verify(PublicKey publicKey, String string2, String string3) {
        boolean bl = false;
        try {
            Signature signature = Signature.getInstance(SIGNATURE_ALGORITHM);
            signature.initVerify(publicKey);
            signature.update(string2.getBytes());
            if (signature.verify(Base64.decode(string3))) return true;
            Log.e((String)TAG, (String)"Signature verification failed.");
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {
            Log.e((String)TAG, (String)"NoSuchAlgorithmException.");
            return bl;
        }
        catch (InvalidKeyException invalidKeyException) {
            Log.e((String)TAG, (String)"Invalid key specification.");
            return bl;
        }
        catch (SignatureException signatureException) {
            Log.e((String)TAG, (String)"Signature exception.");
            return bl;
        }
        catch (Base64DecoderException base64DecoderException) {
            Log.e((String)TAG, (String)"Base64 decoding failed.");
            return bl;
        }
        return bl;
    }

    /*
     * Loose catch block
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    public static ArrayList<VerifiedPurchase> verifyPurchase(String object, String object2) {
        JSONArray jSONArray;
        long l;
        int n;
        if (object == null) {
            Log.e((String)TAG, (String)"data is null");
            return null;
        }
        boolean bl = false;
        if (!TextUtils.isEmpty((CharSequence)object2)) {
            boolean bl2;
            byte[] byArray = SmapaCommon.mpkb();
            byte[] byArray2 = new byte[byArray.length];
            for (n = 0; n < byArray.length; ++n) {
                byArray2[n] = (byte)(byArray[n] & 0xFF ^ 0xFF);
            }
            bl = bl2 = Security.verify(Security.generatePublicKey(new String(byArray2)), (String)object, (String)object2);
            if (!bl2) {
                Log.w((String)TAG, (String)"signature does not match data.");
                return null;
            }
        }
        SmapaCommon.ReceiptData.signedData = object;
        SmapaCommon.ReceiptData.signature = object2;
        try {
            object2 = new JSONObject((String)object);
            l = object2.optLong("nonce");
            jSONArray = object2.optJSONArray("orders");
            n = jSONArray != null ? jSONArray.length() : 0;
        }
        catch (JSONException jSONException) {
            return null;
        }
        if (!Security.isNonceKnown(l)) {
            Log.w((String)TAG, (String)("Nonce not found: " + l));
            return null;
        }
        object2 = new ArrayList();
        int n2 = 0;
        while (true) {
            if (n2 >= n) {
                Security.removeNonce(l);
                return object2;
            }
            JSONObject jSONObject = jSONArray.getJSONObject(n2);
            Consts.PurchaseState purchaseState = Consts.PurchaseState.valueOf(jSONObject.getInt("purchaseState"));
            String string2 = jSONObject.getString("productId");
            long l2 = jSONObject.getLong("purchaseTime");
            String string3 = jSONObject.optString("orderId", "");
            object = null;
            if (jSONObject.has("notificationId")) {
                object = jSONObject.getString("notificationId");
            }
            String string4 = jSONObject.optString("developerPayload", null);
            if (purchaseState != Consts.PurchaseState.PURCHASED || bl) {
                VerifiedPurchase verifiedPurchase = new VerifiedPurchase(purchaseState, (String)object, string2, string3, l2, string4);
                ((ArrayList)object2).add(verifiedPurchase);
            }
            ++n2;
            continue;
            break;
        }
        catch (JSONException jSONException) {
            Log.e((String)TAG, (String)"JSON exception: ", (Throwable)jSONException);
            return null;
        }
    }

    public static class VerifiedPurchase {
        public String developerPayload;
        public String notificationId;
        public String orderId;
        public String productId;
        public Consts.PurchaseState purchaseState;
        public long purchaseTime;

        public VerifiedPurchase(Consts.PurchaseState purchaseState, String string2, String string3, String string4, long l, String string5) {
            this.purchaseState = purchaseState;
            this.notificationId = string2;
            this.productId = string3;
            this.orderId = string4;
            this.purchaseTime = l;
            this.developerPayload = string5;
        }
    }
}

