package com.lotas.bluetoothchat;

import android.app.Activity;
import android.bluetooth.BluetoothAdapter;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.util.SparseBooleanArray;
import android.util.TypedValue;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.BaseAdapter;
import android.widget.Button;
import android.widget.CompoundButton;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.Spinner;
import android.widget.Switch;
import android.widget.TextView;
import android.widget.Toast;
import com.gdgohan.tapbattle.apk.BluetoothSearch;
import com.lotas.bluetoothchat.BluetoothConnect;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Random;
import java.util.Timer;
import java.util.TimerTask;

public class MainActivity extends Activity {
    /* access modifiers changed from: private */
    public BluetoothConnect Bluetooth;
    /* access modifiers changed from: private */
    public BluetoothConnect.BluetoothConnectionListener _Bluetooth_bluetooth_connection_listener;
    private Timer _timer = new Timer();
    /* access modifiers changed from: private */
    public ArrayList<HashMap<String, Object>> all_data = new ArrayList<>();
    /* access modifiers changed from: private */
    public ArrayList<String> bt_address = new ArrayList<>();
    /* access modifiers changed from: private */
    public ArrayList<String> bt_name = new ArrayList<>();
    private Button button21;
    /* access modifiers changed from: private */
    public ArrayList<HashMap<String, Object>> connected_bt = new ArrayList<>();
    /* access modifiers changed from: private */
    public EditText edittext2;
    /* access modifiers changed from: private */
    public Intent i = new Intent();
    private String imageName = "";
    private String imagePath = "";
    private ImageView imageview1;
    private double indicate = 0.0d;
    private LinearLayout linear1;
    private LinearLayout linear2;
    private LinearLayout linear3;
    /* access modifiers changed from: private */
    public ListView listview1;
    private ArrayList<String> listview_only = new ArrayList<>();
    /* access modifiers changed from: private */
    public ArrayList<HashMap<String, Object>> map_blue_mess = new ArrayList<>();
    private HashMap<String, Object> ne = new HashMap<>();
    /* access modifiers changed from: private */
    public Spinner spinner1;
    private Switch switch1;
    /* access modifiers changed from: private */
    public TextView textview1;
    private String time = "";
    /* access modifiers changed from: private */
    public TimerTask timer;
    /* access modifiers changed from: private */
    public double variable = 0.0d;

    /* access modifiers changed from: protected */
    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        setContentView(R.id.switch1);
        initialize(bundle);
        initializeLogic();
    }

    private void initialize(Bundle bundle) {
        this.linear1 = (LinearLayout) findViewById(getResources().getIdentifier("linear1", "id", getPackageName()));
        this.listview1 = (ListView) findViewById(getResources().getIdentifier("listview1", "id", getPackageName()));
        this.linear3 = (LinearLayout) findViewById(getResources().getIdentifier("linear3", "id", getPackageName()));
        this.switch1 = (Switch) findViewById(getResources().getIdentifier("switch1", "id", getPackageName()));
        this.linear2 = (LinearLayout) findViewById(getResources().getIdentifier("linear2", "id", getPackageName()));
        this.textview1 = (TextView) findViewById(getResources().getIdentifier("textview1", "id", getPackageName()));
        this.spinner1 = (Spinner) findViewById(getResources().getIdentifier("spinner1", "id", getPackageName()));
        this.button21 = (Button) findViewById(getResources().getIdentifier("button21", "id", getPackageName()));
        this.edittext2 = (EditText) findViewById(getResources().getIdentifier("edittext2", "id", getPackageName()));
        this.imageview1 = (ImageView) findViewById(getResources().getIdentifier("imageview1", "id", getPackageName()));
        this.Bluetooth = new BluetoothConnect(this);
        this.switch1.setOnCheckedChangeListener(new CompoundButton.OnCheckedChangeListener() {
            public void onCheckedChanged(CompoundButton compoundButton, boolean z) {
                if (z) {
                    MainActivity.this.Bluetooth.activateBluetooth();
                    MainActivity.this.Bluetooth.readyConnection(MainActivity.this._Bluetooth_bluetooth_connection_listener, "Bluetooth");
                    MainActivity.this._Get_paired_devices();
                    return;
                }
                BluetoothAdapter.getDefaultAdapter().disable();
                MainActivity.this.Bluetooth.readyConnection(MainActivity.this._Bluetooth_bluetooth_connection_listener, "Bluetooth");
            }
        });
        this.spinner1.setOnItemSelectedListener(new AdapterView.OnItemSelectedListener() {
            public void onItemSelected(AdapterView<?> adapterView, View view, int i, long j) {
                if (i > 0) {
                    MainActivity.this.Bluetooth.startConnection(MainActivity.this._Bluetooth_bluetooth_connection_listener, (String) MainActivity.this.bt_address.get(i), "Bluetooth");
                }
            }

            public void onNothingSelected(AdapterView<?> adapterView) {
            }
        });
        this.button21.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                MainActivity.this.i.setClass(MainActivity.this.getApplicationContext(), BluetoothSearch.class);
                MainActivity.this.startActivity(MainActivity.this.i);
            }
        });
        this.imageview1.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (MainActivity.this.edittext2.getText().toString().equals("")) {
                    SketchwareUtil.showMessage(MainActivity.this.getApplicationContext(), "enter message");
                    return;
                }
                MainActivity.this.Bluetooth.sendData(MainActivity.this._Bluetooth_bluetooth_connection_listener, MainActivity.this.edittext2.getText().toString(), "Bluetooth");
                MainActivity.this.edittext2.setText("");
            }
        });
        this._Bluetooth_bluetooth_connection_listener = new BluetoothConnect.BluetoothConnectionListener() {
            public void onConnected(String str, HashMap<String, Object> hashMap) {
                MainActivity.this.connected_bt.clear();
                MainActivity.this.connected_bt.add(hashMap);
                MainActivity.this.spinner1.setVisibility(8);
                MainActivity.this.textview1.setVisibility(0);
                MainActivity.this.textview1.setText(((HashMap) MainActivity.this.connected_bt.get(0)).get("name").toString());
            }

            public void onDataReceived(String str, byte[] bArr, int i) {
                String str2 = new String(bArr, 0, i);
                HashMap hashMap = new HashMap();
                hashMap.put("a", str2);
                MainActivity.this.map_blue_mess.add(hashMap);
                MainActivity.this.listview1.setAdapter(new Listview1Adapter(MainActivity.this.map_blue_mess));
                ((BaseAdapter) MainActivity.this.listview1.getAdapter()).notifyDataSetChanged();
            }

            public void onDataSent(String str, byte[] bArr) {
                String str2 = new String(bArr);
                HashMap hashMap = new HashMap();
                hashMap.put("a", str2);
                MainActivity.this.map_blue_mess.add(hashMap);
                MainActivity.this.listview1.setAdapter(new Listview1Adapter(MainActivity.this.map_blue_mess));
                ((BaseAdapter) MainActivity.this.listview1.getAdapter()).notifyDataSetChanged();
            }

            public void onConnectionError(String str, String str2, String str3) {
                SketchwareUtil.showMessage(MainActivity.this.getApplicationContext(), str3);
                MainActivity.this.spinner1.setVisibility(0);
                MainActivity.this.textview1.setVisibility(8);
            }

            public void onConnectionStopped(String str) {
                SketchwareUtil.showMessage(MainActivity.this.getApplicationContext(), str.concat(" stopped"));
                MainActivity.this.spinner1.setVisibility(0);
                MainActivity.this.textview1.setVisibility(8);
            }
        };
    }

    private void initializeLogic() {
        this.bt_name.add("choose device");
        this.spinner1.setAdapter(new ArrayAdapter(getBaseContext(), 17367049, this.bt_name));
        this.textview1.setVisibility(8);
        if (this.Bluetooth.isBluetoothActivated()) {
            this.Bluetooth.readyConnection(this._Bluetooth_bluetooth_connection_listener, "Bluetooth");
            this.switch1.setEnabled(true);
        }
        this.listview1.setTranscriptMode(2);
        this.listview1.setStackFromBottom(true);
        this.listview1.setDivider((Drawable) null);
        this.listview1.setDividerHeight(2);
        this.listview1.setSelector(17170445);
        _radius_4("#1565C0", "#FFFFFF", 0.0d, 50.0d, 50.0d, 50.0d, 50.0d, this.linear2);
        _radius_4("#ffffff", "#ffffff", 0.0d, 50.0d, 50.0d, 50.0d, 50.0d, this.switch1);
    }

    public void _Get_paired_devices() {
        this.all_data.clear();
        this.bt_name.clear();
        this.bt_address.clear();
        this.bt_name.add("choose device");
        this.bt_address.add(BluetoothController.STATE_NONE);
        this.timer = new TimerTask() {
            public void run() {
                MainActivity.this.runOnUiThread(new Runnable() {
                    public void run() {
                        if (MainActivity.this.Bluetooth.isBluetoothActivated()) {
                            MainActivity.this.Bluetooth.getPairedDevices(MainActivity.this.all_data);
                            MainActivity.this.variable = 0.0d;
                            int i = 0;
                            while (true) {
                                int i2 = i;
                                if (i2 < MainActivity.this.all_data.size()) {
                                    MainActivity.this.bt_name.add(((HashMap) MainActivity.this.all_data.get((int) MainActivity.this.variable)).get("name").toString());
                                    MainActivity.this.bt_address.add(((HashMap) MainActivity.this.all_data.get((int) MainActivity.this.variable)).get("address").toString());
                                    MainActivity access$0 = MainActivity.this;
                                    access$0.variable = access$0.variable + 1.0d;
                                    MainActivity.this.spinner1.setAdapter(new ArrayAdapter(MainActivity.this.getBaseContext(), 17367049, MainActivity.this.bt_name));
                                    ((ArrayAdapter) MainActivity.this.spinner1.getAdapter()).notifyDataSetChanged();
                                    MainActivity.this.timer.cancel();
                                    i = i2 + 1;
                                } else {
                                    return;
                                }
                            }
                        }
                    }
                });
            }
        };
        this._timer.scheduleAtFixedRate(this.timer, 0, 2000);
    }

    public void _radius_4(String str, String str2, double d, double d2, double d3, double d4, double d5, View view) {
        GradientDrawable gradientDrawable = new GradientDrawable();
        gradientDrawable.setColor(Color.parseColor(str));
        gradientDrawable.setStroke((int) d, Color.parseColor(str2));
        gradientDrawable.setCornerRadii(new float[]{(float) ((int) d2), (float) ((int) d2), (float) ((int) d3), (float) ((int) d3), (float) ((int) d4), (float) ((int) d4), (float) ((int) d5), (float) ((int) d5)});
        view.setBackground(gradientDrawable);
    }

    public class Listview1Adapter extends BaseAdapter {
        ArrayList<HashMap<String, Object>> _data;

        public Listview1Adapter(ArrayList<HashMap<String, Object>> arrayList) {
            this._data = arrayList;
        }

        public int getCount() {
            return this._data.size();
        }

        public HashMap<String, Object> getItem(int i) {
            return this._data.get(i);
        }

        public long getItemId(int i) {
            return (long) i;
        }

        public View getView(int i, View view, ViewGroup viewGroup) {
            LayoutInflater layoutInflater = MainActivity.this.getLayoutInflater();
            if (view == null) {
                view = layoutInflater.inflate(R.id.textview1, (ViewGroup) null);
            }
            ((TextView) view.findViewById(getResources().getIdentifier("textview2", "id", getPackageName()))).setText(((HashMap) MainActivity.this.map_blue_mess.get(i)).get("a").toString());
            ((LinearLayout) view.findViewById(getResources().getIdentifier("linear1", "id", getPackageName()))).setGravity(5);
            MainActivity.this._radius_4("#E0E0E0", "#1565C0", 8.0d, 25.0d, 25.0d, 0.0d, 25.0d, (LinearLayout) view.findViewById(getResources().getIdentifier("linear2", "id", getPackageName())));
            return view;
        }
    }

    @Deprecated
    public void showMessage(String str) {
        Toast.makeText(getApplicationContext(), str, 0).show();
    }

    @Deprecated
    public int getLocationX(View view) {
        int[] iArr = new int[2];
        view.getLocationInWindow(iArr);
        return iArr[0];
    }

    @Deprecated
    public int getLocationY(View view) {
        int[] iArr = new int[2];
        view.getLocationInWindow(iArr);
        return iArr[1];
    }

    @Deprecated
    public int getRandom(int i2, int i3) {
        return new Random().nextInt((i3 - i2) + 1) + i2;
    }

    @Deprecated
    public ArrayList<Double> getCheckedItemPositionsToArray(ListView listView) {
        ArrayList<Double> arrayList = new ArrayList<>();
        SparseBooleanArray checkedItemPositions = listView.getCheckedItemPositions();
        for (int i2 = 0; i2 < checkedItemPositions.size(); i2++) {
            if (checkedItemPositions.valueAt(i2)) {
                arrayList.add(Double.valueOf((double) checkedItemPositions.keyAt(i2)));
            }
        }
        return arrayList;
    }

    @Deprecated
    public float getDip(int i2) {
        return TypedValue.applyDimension(1, (float) i2, getResources().getDisplayMetrics());
    }

    @Deprecated
    public int getDisplayWidthPixels() {
        return getResources().getDisplayMetrics().widthPixels;
    }

    @Deprecated
    public int getDisplayHeightPixels() {
        return getResources().getDisplayMetrics().heightPixels;
    }
}
