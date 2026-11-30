package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.graphics.Color;
import android.os.Bundle;
import android.os.Environment;
import android.util.DisplayMetrics;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.View.OnTouchListener;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.TextView;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;

public class Config extends Activity {

    public static int Joy = 90, Joy2 = Joy;
    public static int Buttons = 430;
    public static int Button = -50;
    public static String filename = "Config.sav";
    public static File file;

    public View viewJoy, viewButtons, viewButton;
    public float dX, dY;
    public float scaleFactor = 1f;

    public static void initFile() {
        File dir = Utility.getFolder("");
        file = new File(dir, filename);
    }

    public static int getJoy() {
        initFile();
        loadPositions();
        return Joy;
    }

    public static int getButtons() {
        initFile();
        loadPositions();
        return Buttons;
    }

    public static int getButton() {
        initFile();
        loadPositions();
        return Button;
    }

    public static int getJoy2() {
        initFile();
        loadPositions();
        return Utility.GetXAR(Joy2);
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        
        FrameLayout layout = new FrameLayout(this);
        layout.setBackgroundColor(Color.BLACK);

        initFile();
        loadPositions();

        viewJoy = createDraggableBox(Joy * 2, 550, "Joy");
        viewButtons = createDraggableBox(Buttons + 1088, 550, "Buttons");
        viewButton = createDraggableBox(Button + 1868, 550, "Button");

        layout.addView(viewJoy);
        layout.addView(viewButtons);
        layout.addView(viewButton);

        // Botão Reset
        Button resetButton = new Button(this);
        resetButton.setText("Reset");
        FrameLayout.LayoutParams resetParams = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT
        );
        resetParams.gravity = Gravity.BOTTOM | Gravity.START;
        resetParams.setMargins(100, 0, 0, 50);
        resetButton.setLayoutParams(resetParams);
        resetButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                resetPositions();
            }
        });
        layout.addView(resetButton);

        // Botão Save
        Button saveButton = new Button(this);
        saveButton.setText("Save");
        FrameLayout.LayoutParams saveParams = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.WRAP_CONTENT,
                FrameLayout.LayoutParams.WRAP_CONTENT
        );
        saveParams.gravity = Gravity.BOTTOM | Gravity.END;
        saveParams.setMargins(0, 0, 100, 50);
        saveButton.setLayoutParams(saveParams);
        saveButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                savePositions();
            }
        });
        layout.addView(saveButton);

        setContentView(layout);
    }

    public View createDraggableBox(int x, int y, String label) {
        final TextView box = new TextView(this);
        box.setBackgroundColor(Color.WHITE);
        box.setText(label);
        box.setTextColor(Color.BLACK);
        box.setGravity(Gravity.CENTER);

        final FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(150, 150);
        params.leftMargin = x;
        params.topMargin = y;
        box.setLayoutParams(params);

        box.setOnTouchListener(new OnTouchListener() {
            @Override
            public boolean onTouch(View v, MotionEvent event) {
                switch (event.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        dX = event.getRawX() - params.leftMargin;
                        dY = event.getRawY() - params.topMargin;
                        return true;
                    case MotionEvent.ACTION_MOVE:
                        params.leftMargin = (int) (event.getRawX() - dX);
                        params.topMargin = (int) (event.getRawY() - dY);
                        v.setLayoutParams(params);
                        return true;
                }
                return false;
            }
        });

        return box;
    }

    public void resetPositions() {
        updateBoxPosition(viewJoy, (int) (Joy * 2), 550);
        updateBoxPosition(viewButtons, (int) (Buttons + 1088), 550);
        updateBoxPosition(viewButton, (int) (Button + 1868), 550);
    }

    public void savePositions() {
        try {
            int x1 = (int) ((FrameLayout.LayoutParams) viewJoy.getLayoutParams()).leftMargin - Joy * 2;
            int x2 = (int) ((FrameLayout.LayoutParams) viewButtons.getLayoutParams()).leftMargin - Buttons + 1088;
            int x3 = (int) ((FrameLayout.LayoutParams) viewButton.getLayoutParams()).leftMargin - Button + 1668;

            FileWriter writer = new FileWriter(file);
            writer.write(x1 + "\n" + x2 + "\n" + x3);
            writer.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    public static void loadPositions() {
        if (file.exists()) {
            try {
                BufferedReader reader = new BufferedReader(new FileReader(file));
                Joy = Integer.parseInt(reader.readLine());
                Buttons = Integer.parseInt(reader.readLine());
                Button = Integer.parseInt(reader.readLine());
                Joy2 = Joy;
                reader.close();
            } catch (Exception e) {
                e.printStackTrace();
                Joy = 90;
                Joy2 = 90;
                Buttons = 430;
                Button = -50;
            }
        }
    }

    public void updateBoxPosition(View box, int x, int y) {
        FrameLayout.LayoutParams params = (FrameLayout.LayoutParams) box.getLayoutParams();
        params.leftMargin = x;
        params.topMargin = y;
        box.setLayoutParams(params);
    }
}