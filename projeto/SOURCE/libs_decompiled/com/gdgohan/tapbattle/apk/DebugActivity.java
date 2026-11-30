/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.Activity
 *  android.app.AlertDialog$Builder
 *  android.content.Context
 *  android.content.DialogInterface
 *  android.content.DialogInterface$OnClickListener
 *  android.os.Bundle
 *  android.util.Log
 *  android.widget.TextView
 */
package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.os.Bundle;
import android.util.Log;
import android.widget.TextView;

public class DebugActivity
extends Activity {
    private String[] exceptionMessages;
    private String[] exceptionTypes = new String[]{"StringIndexOutOfBoundsException", "IndexOutOfBoundsException", "ArithmeticException", "NumberFormatException", "ActivityNotFoundException"};

    public DebugActivity() {
        this.exceptionMessages = new String[]{"Invalid string operation\n", "Invalid list operation\n", "Invalid arithmetical operation\n", "Invalid toNumber block operation\n", "Invalid intent operation"};
    }

    /*
     * Unable to fully structure code
     * Could not resolve type clashes
     */
    protected void onCreate(Bundle var1_1) {
        var2_2 = 0;
        super.onCreate(var1_1 /* !! */ );
        var6_3 = this.getIntent();
        var5_4 = "";
        var1_1 /* !! */  = var5_4;
        if (var6_3 == null) ** GOTO lbl20
        var6_3 = var6_3.getStringExtra("error");
        var7_6 = var6_3.split("\n");
        while (true) lbl-1000:
        // 2 sources

        {
            block16: {
                var1_1 /* !! */  = var5_4;
                if (var2_2 < this.exceptionTypes.length) break block16;
lbl13:
                // 2 sources

                while (true) {
                    block17: {
                        var1_1 /* !! */  = var5_4;
                        var4_7 = var5_4.isEmpty();
                        var1_1 /* !! */  = var5_4;
                        if (!var4_7) break block17;
                        var1_1 /* !! */  = var6_3;
                    }
lbl21:
                    // 2 sources

                    while (true) {
                        var1_1 /* !! */  = new AlertDialog.Builder((Context)this).setTitle((CharSequence)"An error occurred").setMessage((CharSequence)var1_1 /* !! */ ).setPositiveButton((CharSequence)"End Application", new DialogInterface.OnClickListener(this){
                            final DebugActivity this$0;
                            {
                                this.this$0 = debugActivity;
                            }

                            public void onClick(DialogInterface dialogInterface, int n) {
                                this.this$0.finish();
                            }
                        }).create();
                        var1_1 /* !! */ .show();
                        ((TextView)var1_1 /* !! */ .findViewById(16908299)).setTextIsSelectable(true);
                        return;
                    }
                    break;
                }
            }
            var1_1 /* !! */  = var5_4;
            if (!var7_6[0].contains(this.exceptionTypes[var2_2])) break block18;
            var1_1 /* !! */  = var5_4;
            break;
        }
        catch (Exception var5_5) {
            var1_1 /* !! */  = String.valueOf(var1_1 /* !! */ ) + "\n\nError while getting error: " + Log.getStackTraceString((Throwable)var5_5);
            ** continue;
        }
        {
            block18: {
                var5_4 = this.exceptionMessages[var2_2];
                var1_1 /* !! */  = var5_4;
                var3_8 = var7_6[0].indexOf(this.exceptionTypes[var2_2]);
                var1_1 /* !! */  = var5_4;
                var2_2 = this.exceptionTypes[var2_2].length();
                var1_1 /* !! */  = var5_4;
                var1_1 /* !! */  = var5_4;
                var8_9 = new StringBuilder(String.valueOf(var5_4));
                var1_1 /* !! */  = var5_4;
                var5_4 = var8_9.append(var7_6[0].substring(var2_2 + var3_8, var7_6[0].length())).toString();
                var1_1 /* !! */  = var5_4;
                var1_1 /* !! */  = var5_4;
                var7_6 = new StringBuilder(String.valueOf(var5_4));
                var1_1 /* !! */  = var5_4;
                var5_4 = var7_6.append("\n\nDetailed error message:\n").append((String)var6_3).toString();
                ** continue;
            }
            ++var2_2;
            ** while (true)
        }
    }
}

