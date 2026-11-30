/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.content.ContentValues
 *  android.content.Context
 *  android.database.Cursor
 *  android.database.sqlite.SQLiteDatabase
 *  android.database.sqlite.SQLiteOpenHelper
 *  android.util.Log
 */
package jp.co.bandainamcogames.Smap.Market;

import android.content.ContentValues;
import android.content.Context;
import android.database.Cursor;
import android.database.sqlite.SQLiteDatabase;
import android.database.sqlite.SQLiteOpenHelper;
import android.util.Log;
import jp.co.bandainamcogames.Smap.Market.Consts;

public class PurchaseDatabase {
    private static final String DATABASE_NAME = "purchase.db";
    private static final int DATABASE_VERSION = 1;
    private static final String[] HISTORY_COLUMNS = new String[]{"_id", "productId", "state", "purchaseTime", "developerPayload"};
    static final String HISTORY_DEVELOPER_PAYLOAD_COL = "developerPayload";
    static final String HISTORY_ORDER_ID_COL = "_id";
    static final String HISTORY_PRODUCT_ID_COL = "productId";
    static final String HISTORY_PURCHASE_TIME_COL = "purchaseTime";
    static final String HISTORY_STATE_COL = "state";
    private static final String[] PURCHASED_COLUMNS = new String[]{"_id", "quantity"};
    private static final String PURCHASED_ITEMS_TABLE_NAME = "purchased";
    static final String PURCHASED_PRODUCT_ID_COL = "_id";
    static final String PURCHASED_QUANTITY_COL = "quantity";
    private static final String PURCHASE_HISTORY_TABLE_NAME = "history";
    private static final String TAG = "PurchaseDatabase";
    private DatabaseHelper mDatabaseHelper;
    private SQLiteDatabase mDb;

    public PurchaseDatabase(Context context) {
        this.mDatabaseHelper = new DatabaseHelper(this, context);
        this.mDb = this.mDatabaseHelper.getWritableDatabase();
    }

    private void insertOrder(String string2, String string3, Consts.PurchaseState purchaseState, long l, String string4) {
        ContentValues contentValues = new ContentValues();
        contentValues.put("_id", string2);
        contentValues.put(HISTORY_PRODUCT_ID_COL, string3);
        contentValues.put(HISTORY_STATE_COL, Integer.valueOf(purchaseState.ordinal()));
        contentValues.put(HISTORY_PURCHASE_TIME_COL, Long.valueOf(l));
        contentValues.put(HISTORY_DEVELOPER_PAYLOAD_COL, string4);
        this.mDb.replace(PURCHASE_HISTORY_TABLE_NAME, null, contentValues);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private void updatePurchasedItem(String string2, int n) {
        if (n == 0) {
            this.mDb.delete(PURCHASED_ITEMS_TABLE_NAME, "_id=?", new String[]{string2});
            return;
        }
        ContentValues contentValues = new ContentValues();
        contentValues.put("_id", string2);
        contentValues.put(PURCHASED_QUANTITY_COL, Integer.valueOf(n));
        this.mDb.replace(PURCHASED_ITEMS_TABLE_NAME, null, contentValues);
    }

    public void close() {
        this.mDatabaseHelper.close();
    }

    public Cursor queryAllPurchasedItems() {
        return this.mDb.query(PURCHASED_ITEMS_TABLE_NAME, PURCHASED_COLUMNS, null, null, null, null, null);
    }

    /*
     * WARNING - Removed back jump from a try to a catch block - possible behaviour change.
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    public int updatePurchase(String string2, String string3, Consts.PurchaseState purchaseState, long l, String string4) {
        synchronized (this) {
            this.insertOrder(string2, string3, purchaseState, l, string4);
            string2 = this.mDb.query(PURCHASE_HISTORY_TABLE_NAME, HISTORY_COLUMNS, "productId=?", new String[]{string3}, null, null, null, null);
            if (string2 == null) {
                return 0;
            }
            int n = 0;
            try {
                while (string2.moveToNext()) {
                    purchaseState = Consts.PurchaseState.valueOf(string2.getInt(2));
                    if (purchaseState != Consts.PurchaseState.PURCHASED && purchaseState != Consts.PurchaseState.REFUNDED) continue;
                    ++n;
                }
            }
            catch (Throwable throwable) {
                if (string2 == null) throw throwable;
                string2.close();
                throw throwable;
            }
            {
                this.updatePurchasedItem(string3, n);
                int n2 = n;
                if (string2 == null) return n2;
            }
            string2.close();
            return n;
        }
    }

    private class DatabaseHelper
    extends SQLiteOpenHelper {
        final PurchaseDatabase this$0;

        public DatabaseHelper(PurchaseDatabase purchaseDatabase, Context context) {
            this.this$0 = purchaseDatabase;
            super(context, PurchaseDatabase.DATABASE_NAME, null, 1);
        }

        private void createPurchaseTable(SQLiteDatabase sQLiteDatabase) {
            sQLiteDatabase.execSQL("CREATE TABLE history(_id TEXT PRIMARY KEY, state INTEGER, productId TEXT, developerPayload TEXT, purchaseTime INTEGER)");
            sQLiteDatabase.execSQL("CREATE TABLE purchased(_id TEXT PRIMARY KEY, quantity INTEGER)");
        }

        public void onCreate(SQLiteDatabase sQLiteDatabase) {
            this.createPurchaseTable(sQLiteDatabase);
        }

        public void onUpgrade(SQLiteDatabase sQLiteDatabase, int n, int n2) {
            if (n2 != 1) {
                Log.w((String)PurchaseDatabase.TAG, (String)("Database upgrade from old: " + n + " to: " + n2));
                sQLiteDatabase.execSQL("DROP TABLE IF EXISTS history");
                sQLiteDatabase.execSQL("DROP TABLE IF EXISTS purchased");
                this.createPurchaseTable(sQLiteDatabase);
            }
        }
    }
}

