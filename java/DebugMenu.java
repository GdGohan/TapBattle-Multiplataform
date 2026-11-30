package com.gdgohan.tapbattle.apk;

import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.EditText;
import android.widget.Button;
import android.view.Gravity;
import android.view.View;
import android.text.InputType;
import android.view.ViewGroup;
import android.app.AlertDialog;
import android.view.WindowManager;
import android.view.Window;
import android.widget.SeekBar;
import android.widget.TextView;

public class DebugMenu {
    public static boolean isDialogVisible = false;
    public static AlertDialog debugDialog;

    public static void toggleDebugDialog() {
        if (isDialogVisible) {
            hideDebugDialog();
        } else {
            showDebugDialog();
        }
    }
    
    public static void showDebugDialog() {
        LinearLayout box = new LinearLayout(Utility.activ);
        box.setOrientation(LinearLayout.HORIZONTAL);
        box.setPadding(20, 20, 20, 20);
        box.setBackgroundColor(0xFF222222);
        LinearLayout.LayoutParams boxParams = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT
        );
        box.setLayoutParams(boxParams);
            
        final EditText input = new EditText(Utility.activ);
        input.setInputType(InputType.TYPE_CLASS_NUMBER);
        input.setHint("md");
    
        final EditText input2 = new EditText(Utility.activ);
        input2.setInputType(InputType.TYPE_CLASS_NUMBER);
        input2.setHint("lp: 0");
    
        Button close = new Button(Utility.activ);
        close.setText("Close");
        
        Button run = new Button(Utility.activ);
        run.setText("Run");
        
        Button pr = new Button(Utility.activ);
        pr.setText("Pause Rendering");
        
        final Button fc = new Button(Utility.activ);
        fc.setText("Camera lock: " + TCBManajer.iCameraLock);
        
        final Button cp = new Button(Utility.activ);
        cp.setText("Camera prio: " + TCBManajer._cameraPrio);
        
        final Button nd = new Button(Utility.activ);
        nd.setText("News Data: " + NewsData.draw);
        
        final EditText xml = new EditText(Utility.activ);
        xml.setHint("xmlAnim. Ex: path|0|1");
        
        nd.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                NewsData.draw = !NewsData.draw;
                nd.setText("News Data: " + NewsData.draw);
            }
        });
        
        nd.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                NewsData.draw = !NewsData.draw;
                nd.setText("News Data: " + NewsData.draw);
            }
        });

        fc.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                TCBManajer.iCameraLock = ((TCBManajer.iCameraLock + 2) % 8) -1;
                fc.setText("Camera lock: " + TCBManajer.iCameraLock);
            }
        });
        
        cp.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                TCBManajer._cameraPrio = ((TCBManajer._cameraPrio + 1) % 4);
                cp.setText("Camera prio: " + TCBManajer._cameraPrio);
            }
        });
        
        pr.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                AndroidGLRender.bDebugPause = !AndroidGLRender.bDebugPause;
                if (AndroidGLRender.bDebugPause) {
                    Utility.GetGlobalWork().bRenderStop = true;
                } else {
                    Utility.GetGlobalWork().bRenderStop = false;
                }
            }
        });
        
        close.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                hideDebugDialog();
            }
        });
    
        run.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                String txt = input.getText().toString();
                String txt2 = input2.getText().toString();
                String[] xmlIn = xml.getText().toString().split("\\|");
                
                if (xmlIn != null && xmlIn.length == 3) {
                    try {
                        XMLBattleAnimationEngine.play(Utility.activ, Utility.getFile("Config/xml/" + xmlIn[0]).getAbsolutePath(), Integer.parseInt(xmlIn[1]), Integer.parseInt(xmlIn[2]), true);
                        return;
                    } catch (Exception e) {
                        e.printStackTrace();
                        return;
                    }
                }
    
                if (txt != null && txt.length() > 0) {
                    try {
                        int value = Integer.parseInt(txt);
                        int value2 = 0;
    
                        if (txt2 != null && txt2.length() > 0)
                            value2 = Integer.parseInt(txt2);
    
                        GlobalWork gw = Utility.GetGlobalWork();
                        if (gw != null) {
                            gw.debugValue = value;
                            gw.debugValue2 = value2;
                        }
    
                    } catch (Exception e) {
                        e.printStackTrace();
                    }
                }
            }
        });
        
        LinearLayout.LayoutParams editParams = new LinearLayout.LayoutParams(
                0,
                LinearLayout.LayoutParams.WRAP_CONTENT,
                1.0f
        );
        
        input.setLayoutParams(editParams);
        input2.setLayoutParams(editParams);
        xml.setLayoutParams(editParams);
        
        LinearLayout.LayoutParams btnParams = new LinearLayout.LayoutParams(
                0,
                LinearLayout.LayoutParams.WRAP_CONTENT,
                1.0f
        );
        
        close.setLayoutParams(btnParams);
        run.setLayoutParams(btnParams);
        pr.setLayoutParams(btnParams);
        fc.setLayoutParams(btnParams);
        
        box.addView(input);
        box.addView(input2);
        box.addView(xml);
        box.addView(close);
        box.addView(run);
        box.addView(pr);
        box.addView(fc);
        box.addView(cp);
        box.addView(nd);

        debugDialog = new AlertDialog.Builder(Utility.activ)
                .setView(box)
                .setCancelable(false)
                .create();

        debugDialog.show();
    
        Window window = debugDialog.getWindow();
        if (window != null) {
            WindowManager.LayoutParams params = window.getAttributes();
            params.gravity = Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL;
            params.y = 20;
            window.setAttributes(params);
        }
    
        isDialogVisible = true;
    }
    
    public static void hideDebugDialog() {
        try {
            if (debugDialog != null && debugDialog.isShowing()) {
                debugDialog.dismiss();
            }
        } catch (Exception e) {
        }
        isDialogVisible = false;
    }
}