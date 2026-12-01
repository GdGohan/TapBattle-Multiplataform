package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.ProgressDialog;
import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothServerSocket;
import android.bluetooth.BluetoothSocket;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.IntentFilter;
import android.os.AsyncTask;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Message;
import android.view.KeyEvent;
import android.view.View;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.ListView;
import com.lotas.bluetoothchat.R;
import java.io.IOException;
import java.util.ArrayList;
import java.util.UUID;
import org.apache.http.HttpStatus;
import android.content.pm.PackageManager;

public class BluetoothSearch extends Activity implements View.OnClickListener {
    private static final int REQUEST_DISCOVERABLE = 2;
    private static final int REQUEST_ENABLE_BLUETOOTH = 1;
    public static int retryInt = 2131099650;
    public static int cancelInt = 2131099649;
    /* access modifiers changed from: private */
    public BluetoothAdapter BtAdapter;
    /* access modifiers changed from: private */
    public final BroadcastReceiver DevieFoundReceiver = new BroadcastReceiver() {
        public void onReceive(Context context, Intent intent) {
            String action = intent.getAction();
            if ("android.bluetooth.adapter.action.DISCOVERY_STARTED".equals(action)) {
                boolean unused = BluetoothSearch.this.bDeviceSearch = true;
            }
            if ("android.bluetooth.device.action.FOUND".equals(action)) {
                boolean z = false;
                BluetoothDevice bluetoothDevice = (BluetoothDevice) intent.getParcelableExtra("android.bluetooth.device.extra.DEVICE");
                if (bluetoothDevice.getName() != null) {
                    int i = 0;
                    while (true) {
                        if (i >= BluetoothSearch.this.aDeviceList.size()) {
                            break;
                        } else if (((BluetoothDevice) BluetoothSearch.this.aDeviceList.get(i)).getAddress().equals(bluetoothDevice.getAddress())) {
                            z = true;
                            break;
                        } else {
                            i++;
                        }
                    }
                    if (!z) {
                        BluetoothSearch.this.aDeviceList.add(bluetoothDevice);
                    }
                }
            }
            if ("android.bluetooth.device.action.NAME_CHANGED".equals(action)) {
                BluetoothDevice bluetoothDevice2 = (BluetoothDevice) intent.getParcelableExtra("android.bluetooth.device.extra.DEVICE");
                boolean z2 = false;
                int i2 = 0;
                while (true) {
                    if (i2 >= BluetoothSearch.this.aDeviceList.size()) {
                        break;
                    } else if (((BluetoothDevice) BluetoothSearch.this.aDeviceList.get(i2)).getAddress().equals(bluetoothDevice2.getAddress())) {
                        z2 = true;
                        break;
                    } else {
                        i2++;
                    }
                }
                if (!z2) {
                    BluetoothSearch.this.aDeviceList.add(bluetoothDevice2);
                }
            }
            if ("android.bluetooth.adapter.action.DISCOVERY_FINISHED".equals(action)) {
                BluetoothSearch.this.searchHandler.sendMessage(new Message());
            }
        }
    };
    /* access modifiers changed from: private */
    public ArrayList<BluetoothDevice> aDeviceList;
    private AlertDialog.Builder ab;
    /* access modifiers changed from: private */
    public boolean bClientwaiot = false;
    /* access modifiers changed from: private */
    public boolean bDeviceSearch = false;
    /* access modifiers changed from: private */
    public boolean bRegisterReceiver = false;
    private boolean bSearchEnd = false;
    Intent btOn = null;
    /* access modifiers changed from: private */
    public Button cancelBtn = null;
    private BluetoothClientThread client = null;
    Intent discoverableOn = null;
    BluetoothDevice foundDevice = null;
    /* access modifiers changed from: private */
    public ProgressDialog loadingDialog = null;
    /* access modifiers changed from: private */
    public Context mContext = null;
    /* access modifiers changed from: private */
    public ArrayAdapter<String> nonPairedDeviceAdapter;
    private Object objLock = new Object();
    /* access modifiers changed from: private */
    public Button retryBtn = null;
    /* access modifiers changed from: private */
    public final Handler searchHandler = new Handler() {
        public void handleMessage(Message message) {
            for (int i = 0; i < BluetoothSearch.this.aDeviceList.size(); i++) {
                BluetoothSearch.this.nonPairedDeviceAdapter.add(((BluetoothDevice) BluetoothSearch.this.aDeviceList.get(i)).getName());
            }
            if (BluetoothSearch.this.bRegisterReceiver) {
                try {
                    BluetoothSearch.this.unregisterReceiver(BluetoothSearch.this.DevieFoundReceiver);
                } catch (Exception e) {
                }
                boolean unused = BluetoothSearch.this.bRegisterReceiver = false;
            }
            BluetoothSearch.this.loadingDialog.dismiss();
            BluetoothSearch.this.cancelBtn.setEnabled(true);
            BluetoothSearch.this.retryBtn.setEnabled(true);
            ListView listView = (ListView) BluetoothSearch.this.findViewById(getResources().getIdentifier("nonPairedDeviceList", "id", getPackageName()));
            listView.setOnItemClickListener(new ClickEvent());
            listView.setAdapter(BluetoothSearch.this.nonPairedDeviceAdapter);
            BluetoothSearch.this.ServerStart(BluetoothSearch.this.mContext, BluetoothSearch.this.BtAdapter);
        }
    };
    /* access modifiers changed from: private */
    public BluetoothServerThread server = null;

    public class BluetoothClientThread extends AsyncTask<Void, Void, String> {
        public final UUID TECHBOOSTER_BTSAMPLE_UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
        private boolean bCanceled = false;
        private boolean bServerChange = false;
        private final BluetoothSocket clientSocket;
        private Context mContext;
        private final BluetoothDevice mDevice;
        public BluetoothAdapter myClientAdapter;

        public BluetoothClientThread(Context context, BluetoothDevice bluetoothDevice, BluetoothAdapter bluetoothAdapter) {
            this.mContext = context;
            BluetoothSocket bluetoothSocket = null;
            this.mDevice = bluetoothDevice;
            this.myClientAdapter = bluetoothAdapter;
            try {
                bluetoothSocket = bluetoothDevice.createRfcommSocketToServiceRecord(this.TECHBOOSTER_BTSAMPLE_UUID);
            } catch (IOException e) {
                e.printStackTrace();
            }
            this.clientSocket = bluetoothSocket;
            ProgressDialog unused = BluetoothSearch.this.loadingDialog = new ProgressDialog(this.mContext);
            BluetoothSearch.this.loadingDialog.setProgressStyle(0);
            BluetoothSearch.this.loadingDialog.setTitle(getResources().getIdentifier("bt_text04", "string", getPackageName()));
            BluetoothSearch.this.loadingDialog.setMessage(BluetoothSearch.this.getString(getResources().getIdentifier("bt_text05", "string", getPackageName())));
            BluetoothSearch.this.loadingDialog.show();
        }

        /* access modifiers changed from: protected */
        public String doInBackground(Void... voidArr) {
            if (this.myClientAdapter.isDiscovering()) {
                this.myClientAdapter.cancelDiscovery();
            }
            if (isCancelled()) {
                return "cancel";
            }
            try {
                this.clientSocket.connect();
                ConnectionManajer.getInstance().setSocket(this.clientSocket, false);
                return "ok";
            } catch (IOException e) {
                IOException iOException = e;
                try {
                    this.clientSocket.close();
                } catch (IOException e2) {
                    IOException iOException2 = e2;
                    iOException.printStackTrace();
                }
                return "err";
            }
        }

        /* access modifiers changed from: protected */
        public void onCancelled() {
            super.onCancelled();
            BluetoothSearch.this.loadingDialog.dismiss();
            try {
                if (this.clientSocket != null) {
                    this.clientSocket.close();
                }
            } catch (IOException e) {
                e.printStackTrace();
            }
            boolean unused = BluetoothSearch.this.bClientwaiot = false;
            BluetoothSearch.this.ServerStart(this.mContext, BluetoothSearch.this.BtAdapter);
        }

        /* access modifiers changed from: protected */
        public void onPostExecute(String str) {
            super.onPostExecute(str);
            BluetoothSearch.this.loadingDialog.dismiss();
            if (str.equals("ok")) {
                BluetoothSearch.this.killBluetooth(-1);
            } else if (str.equals("cancel")) {
                BluetoothSearch.this.killBluetooth(-1);
            } else {
                boolean unused = BluetoothSearch.this.bClientwaiot = false;
                try {
                    if (this.clientSocket != null) {
                        this.clientSocket.close();
                    }
                } catch (IOException e) {
                }
                boolean unused2 = BluetoothSearch.this.bClientwaiot = false;
                BluetoothSearch.this.ServerStart(this.mContext, BluetoothSearch.this.BtAdapter);
            }
        }

        /* access modifiers changed from: protected */
        public void onPreExecute() {
            super.onPreExecute();
        }
    }

    public class BluetoothServerThread extends AsyncTask<Void, Void, String> {
        public final UUID TECHBOOSTER_BTSAMPLE_UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
        private boolean bCanceled = false;
        private boolean bClientChange = false;
        private Context mContext;
        public String myNumber;
        private BluetoothAdapter myServerAdapter;
        private final BluetoothServerSocket servSock;

        public BluetoothServerThread(Context context, BluetoothAdapter bluetoothAdapter) {
            this.mContext = context;
            BluetoothServerSocket bluetoothServerSocket = null;
            this.myServerAdapter = bluetoothAdapter;
            try {
                bluetoothServerSocket = this.myServerAdapter.listenUsingRfcommWithServiceRecord("TouhouflowersTap", this.TECHBOOSTER_BTSAMPLE_UUID);
            } catch (IOException e) {
                e.printStackTrace();
            }
            this.servSock = bluetoothServerSocket;
        }

        public void clear() {
            try {
                this.servSock.close();
            } catch (IOException e) {
            }
        }

        /* access modifiers changed from: protected */
        public String doInBackground(Void... voidArr) {
            String str = "ok";
            if (isCancelled()) {
                return "cancel";
            }
            try {
                ConnectionManajer.getInstance().setSocket(this.servSock.accept(), true);
            } catch (IOException e) {
                IOException iOException = e;
                str = "";
            }
            try {
                this.servSock.close();
            } catch (IOException e2) {
            }
            return str;
        }

        /* access modifiers changed from: protected */
        public void onCancelled() {
            super.onCancelled();
            try {
                this.servSock.close();
            } catch (IOException e) {
            }
        }

        /* access modifiers changed from: protected */
        public void onPostExecute(String str) {
            super.onPostExecute(str);
            if (str.equals("ok")) {
                BluetoothSearch.this.killBluetooth(-1);
            } else if (str.equals("cancel")) {
                BluetoothSearch.this.killBluetooth();
            }
        }

        /* access modifiers changed from: protected */
        public void onPreExecute() {
            super.onPreExecute();
        }
    }

    class ClickEvent implements AdapterView.OnItemClickListener {
        ClickEvent() {
        }

        public void onItemClick(AdapterView<?> adapterView, View view, int i, long j) {
            ListView listView = (ListView) adapterView;
            BluetoothSearch.this.foundDevice = (BluetoothDevice) BluetoothSearch.this.aDeviceList.get(i);
            if (BluetoothSearch.this.foundDevice != null && !BluetoothSearch.this.bClientwaiot) {
                if (BluetoothSearch.this.server != null) {
                    try {
                        BluetoothSearch.this.server.clear();
                        Thread.sleep(20);
                    } catch (Exception e) {
                    }
                    BluetoothServerThread unused = BluetoothSearch.this.server = null;
                }
                boolean unused2 = BluetoothSearch.this.bClientwaiot = true;
                BluetoothSearch.this.ClientStart(BluetoothSearch.this.mContext, BluetoothSearch.this.foundDevice, BluetoothSearch.this.BtAdapter);
            }
        }
    }

    class OkAdapter2 implements DialogInterface.OnClickListener {
        OkAdapter2() {
        }

        public void onClick(DialogInterface dialogInterface, int i) {
            if (-1 == i) {
                BluetoothSearch.this.killBluetooth();
            }
        }
    }

    public void ClientStart(Context context, BluetoothDevice bluetoothDevice, BluetoothAdapter bluetoothAdapter) {
        this.client = null;
        this.client = new BluetoothClientThread(context, bluetoothDevice, bluetoothAdapter);
        this.client.execute(new Void[0]);
    }

    public void ServerStart(Context context, BluetoothAdapter bluetoothAdapter) {
        this.server = null;
        this.server = new BluetoothServerThread(context, bluetoothAdapter);
        this.server.execute(new Void[0]);
    }

    public void checkBluetooth() {
        if (this.BtAdapter == null) {
            killBluetooth();
        } else if (!this.BtAdapter.isEnabled()) {
            this.btOn = new Intent("android.bluetooth.adapter.action.REQUEST_ENABLE");
            startActivityForResult(this.btOn, REQUEST_ENABLE_BLUETOOTH);
        } else {
            reqDiscoverable();
        }
    }

    public boolean dispatchKeyEvent(KeyEvent keyEvent) {
        if (keyEvent.getAction() != 1 || keyEvent.getKeyCode() != 4) {
            return super.dispatchKeyEvent(keyEvent);
        }
        if (!this.bSearchEnd) {
            killBluetooth(255);
        }
        return true;
    }

    public void killBluetooth() {
        try {
            this.bSearchEnd = true;
            releaseBluetooth();
            setResult(255, new Intent());
            finish();
        } catch (Exception e) {
        }
    }

    public void killBluetooth(int i) {
        try {
            this.bSearchEnd = true;
            releaseBluetooth();
            setResult(i, new Intent());
            finish();
        } catch (Exception e) {
        }
    }
    
    @Override
    public void onRequestPermissionsResult(int requestCode,
                                           String[] permissions,
                                           int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == 101) {
            if (grantResults.length > 0 &&
                    grantResults[0] == PackageManager.PERMISSION_GRANTED) {
                initUI();
            } else {
                finish();
            }
        }
    }

    /* access modifiers changed from: protected */
    public void onActivityResult(int i, int i2, Intent intent) {
        this.btOn = null;
        this.discoverableOn = null;
        switch (i) {
            case REQUEST_ENABLE_BLUETOOTH:
                if (i2 != -1) {
                    killBluetooth();
                    break;
                } else {
                    reqDiscoverable();
                    break;
                }
            case REQUEST_DISCOVERABLE:
                if (i2 != 0) {
                    searchBluetooth();
                    break;
                } else {
                    killBluetooth();
                    break;
                }
        }
        try {
            System.gc();
            Thread.sleep(20);
        } catch (InterruptedException e) {
        }
    }

    public void onClick(View view) {
        if (view.getId() == cancelInt) {
            killBluetooth();
        } else if (view.getId() == retryInt) {
            releaseBluetooth();
            releaseSoket();
            checkBluetooth();
        }
    }

    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        if (android.os.Build.VERSION.SDK_INT >= 31) {
            if (checkSelfPermission(android.Manifest.permission.BLUETOOTH_CONNECT)
                    != PackageManager.PERMISSION_GRANTED) {
                requestPermissions(
                    new String[]{android.Manifest.permission.BLUETOOTH_CONNECT},
                    101
                );
                return;
            }
        } else {
            initUI();
        }
    } 
    
    public void initUI() {
        int i = 0;
        int i2 = 0;
        try {
            String[] split = Build.VERSION.RELEASE.split("\\.");
            i = Integer.parseInt(split[0]);
            i2 = Integer.parseInt(split[1]);
        } catch (Exception e) {
        }
        if (i > 2 || (i == 2 && i2 >= 3)) {
            setRequestedOrientation(6);
        } else {
            setRequestedOrientation(0);
        }
        getWindow().addFlags(128);
        requestWindowFeature(1);
        setContentView(getResources().getIdentifier("btsearch", "layout", getPackageName()));
        cancelInt = getResources().getIdentifier("bt_cancel", "id", getPackageName());
        this.cancelBtn = (Button) findViewById(cancelInt);
        this.cancelBtn.setOnClickListener(this);
        retryInt = getResources().getIdentifier("bt_retry", "id", getPackageName());
        this.retryBtn = (Button) findViewById(retryInt);
        this.retryBtn.setOnClickListener(this);
        this.BtAdapter = BluetoothAdapter.getDefaultAdapter();
        this.mContext = this;
        checkBluetooth();
    }

    public void onDestroy() {
        getWindow().clearFlags(128);
        if (!this.bSearchEnd) {
            releaseBluetooth();
        }
        super.onDestroy();
    }

    public boolean onKeyDown(int i, KeyEvent keyEvent) {
        if (i != 4 && i != 82) {
            return super.onKeyDown(i, keyEvent);
        }
        if (!this.bSearchEnd) {
            getWindow().clearFlags(128);
            killBluetooth(255);
        }
        return true;
    }

    public void onPause() {
        super.onPause();
    }

    public void onResume() {
        super.onResume();
    }

    public void releaseBluetooth() {
        try {
            if (this.BtAdapter != null) {
                if (this.BtAdapter.isDiscovering()) {
                    this.BtAdapter.cancelDiscovery();
                }
                if (this.bRegisterReceiver) {
                    try {
                        unregisterReceiver(this.DevieFoundReceiver);
                    } catch (Exception e) {
                    }
                    this.bRegisterReceiver = false;
                }
            }
        } catch (Exception e2) {
        }
        releaseSoket();
        try {
            if (this.nonPairedDeviceAdapter != null) {
                this.nonPairedDeviceAdapter.clear();
                this.nonPairedDeviceAdapter = null;
            }
        } catch (Exception e3) {
        }
        if (this.aDeviceList != null) {
            for (int i = 0; i < this.aDeviceList.size(); i++) {
                BluetoothDevice bluetoothDevice = this.aDeviceList.get(i);
            }
            this.aDeviceList.clear();
        }
    }

    public void releaseSoket() {
        if (this.server != null) {
            try {
                this.server.cancel(true);
            } catch (Exception e) {
            }
            this.server = null;
        }
        if (this.client != null) {
            try {
                this.client.cancel(true);
            } catch (Exception e2) {
            }
            this.client = null;
        }
    }

    public void reqDiscoverable() {
        this.discoverableOn = new Intent("android.bluetooth.adapter.action.REQUEST_DISCOVERABLE");
        this.discoverableOn.putExtra("android.bluetooth.adapter.extra.DISCOVERABLE_DURATION", HttpStatus.SC_MULTIPLE_CHOICES);
        startActivityForResult(this.discoverableOn, 2);
    }

    public void searchBluetooth() {
        IntentFilter intentFilter = new IntentFilter();
        intentFilter.addAction("android.bluetooth.adapter.action.DISCOVERY_STARTED");
        intentFilter.addAction("android.bluetooth.device.action.FOUND");
        intentFilter.addAction("android.bluetooth.device.action.NAME_CHANGED");
        intentFilter.addAction("android.bluetooth.adapter.action.DISCOVERY_FINISHED");
        if (this.bRegisterReceiver) {
            try {
                unregisterReceiver(this.DevieFoundReceiver);
            } catch (Exception e) {
            }
        }
        registerReceiver(this.DevieFoundReceiver, intentFilter);
        this.bRegisterReceiver = true;
        if (this.nonPairedDeviceAdapter != null) {
            this.nonPairedDeviceAdapter = null;
        }
        this.nonPairedDeviceAdapter = new ArrayAdapter<>(this, getResources().getIdentifier("rowdata", "layout", getPackageName()));
        if (this.BtAdapter.isDiscovering()) {
            this.BtAdapter.cancelDiscovery();
        }
        if (this.aDeviceList == null) {
            this.aDeviceList = new ArrayList<>();
        }
        this.aDeviceList.clear();
        this.cancelBtn.setEnabled(false);
        this.retryBtn.setEnabled(false);
        this.loadingDialog = new ProgressDialog(this.mContext);
        this.loadingDialog.setProgressStyle(0);
        this.loadingDialog.setTitle(getResources().getIdentifier("bt_text00", "string", getPackageName()));
        this.loadingDialog.setMessage(getString(getResources().getIdentifier("bt_text01", "string", getPackageName())));
        this.loadingDialog.show();
        this.bDeviceSearch = false;
        this.BtAdapter.startDiscovery();
    }
}
