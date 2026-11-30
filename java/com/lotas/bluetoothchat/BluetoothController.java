package com.lotas.bluetoothchat;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothServerSocket;
import android.bluetooth.BluetoothSocket;
import com.lotas.bluetoothchat.BluetoothConnect;
import fi.iki.elonen.NanoHTTPD;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.HashMap;
import java.util.UUID;

public class BluetoothController {
    public static final String STATE_CONNECTED = "connected";
    public static final String STATE_CONNECTING = "connecting";
    public static final String STATE_LISTEN = "listen";
    public static final String STATE_NONE = "none";
    private static BluetoothController instance;
    private AcceptThread acceptThread;
    /* access modifiers changed from: private */
    public ConnectThread connectThread;
    private ConnectedThread connectedThread;
    /* access modifiers changed from: private */
    public String state = STATE_NONE;

    public static synchronized BluetoothController getInstance() {
        BluetoothController bluetoothController;
        synchronized (BluetoothController.class) {
            if (instance == null) {
                instance = new BluetoothController();
            }
            bluetoothController = instance;
        }
        return bluetoothController;
    }

    public synchronized void start(BluetoothConnect bluetoothConnect, BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, String str, UUID uuid, BluetoothAdapter bluetoothAdapter) {
        if (this.connectThread != null) {
            this.connectThread.cancel();
            this.connectThread = null;
        }
        if (this.connectedThread != null) {
            this.connectedThread.cancel();
            this.connectedThread = null;
        }
        if (this.acceptThread != null) {
            this.acceptThread.cancel();
            this.acceptThread = null;
        }
        this.acceptThread = new AcceptThread(bluetoothConnect, bluetoothConnectionListener, str, uuid, bluetoothAdapter);
        this.acceptThread.start();
    }

    public synchronized void connect(BluetoothDevice bluetoothDevice, BluetoothConnect bluetoothConnect, BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, String str, UUID uuid, BluetoothAdapter bluetoothAdapter) {
        if (this.state.equals(STATE_CONNECTING) && this.connectThread != null) {
            this.connectThread.cancel();
            this.connectThread = null;
        }
        if (this.connectedThread != null) {
            this.connectedThread.cancel();
            this.connectedThread = null;
        }
        this.connectThread = new ConnectThread(bluetoothDevice, bluetoothConnect, bluetoothConnectionListener, str, uuid, bluetoothAdapter);
        this.connectThread.start();
    }

    public synchronized void connected(BluetoothSocket bluetoothSocket, final BluetoothDevice bluetoothDevice, BluetoothConnect bluetoothConnect, final BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, final String str) {
        if (this.connectThread != null) {
            this.connectThread.cancel();
            this.connectThread = null;
        }
        if (this.connectedThread != null) {
            this.connectedThread.cancel();
            this.connectedThread = null;
        }
        if (this.acceptThread != null) {
            this.acceptThread.cancel();
            this.acceptThread = null;
        }
        this.connectedThread = new ConnectedThread(bluetoothSocket, bluetoothConnect, bluetoothConnectionListener, str);
        this.connectedThread.start();
        bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
            public void run() {
                HashMap hashMap = new HashMap();
                hashMap.put("name", bluetoothDevice.getName());
                hashMap.put("address", bluetoothDevice.getAddress());
                bluetoothConnectionListener.onConnected(str, hashMap);
            }
        });
    }

    public synchronized void stop(BluetoothConnect bluetoothConnect, final BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, final String str) {
        if (this.connectThread != null) {
            this.connectThread.cancel();
            this.connectThread = null;
        }
        if (this.connectedThread != null) {
            this.connectedThread.cancel();
            this.connectedThread = null;
        }
        if (this.acceptThread != null) {
            this.acceptThread.cancel();
            this.acceptThread = null;
        }
        this.state = STATE_NONE;
        bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
            public void run() {
                bluetoothConnectionListener.onConnectionStopped(str);
            }
        });
    }

    public void write(byte[] bArr) {
        synchronized (this) {
            if (this.state.equals(STATE_CONNECTED)) {
                ConnectedThread connectedThread2 = this.connectedThread;
                connectedThread2.write(bArr);
            }
        }
    }

    public void connectionFailed(BluetoothConnect bluetoothConnect, final BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, final String str, final String str2) {
        this.state = STATE_NONE;
        bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
            public void run() {
                bluetoothConnectionListener.onConnectionError(str, BluetoothController.this.state, str2);
            }
        });
    }

    public void connectionLost(BluetoothConnect bluetoothConnect, final BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, final String str) {
        this.state = STATE_NONE;
        bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
            public void run() {
                bluetoothConnectionListener.onConnectionError(str, BluetoothController.this.state, "Bluetooth connection is disconnected");
            }
        });
    }

    public String getState() {
        return this.state;
    }

    private class AcceptThread extends Thread {
        private BluetoothConnect bluetoothConnect;
        private BluetoothConnect.BluetoothConnectionListener listener;
        private BluetoothServerSocket serverSocket;
        private String tag;

        public AcceptThread(BluetoothConnect bluetoothConnect2, BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, String str, UUID uuid, BluetoothAdapter bluetoothAdapter) {
            this.bluetoothConnect = bluetoothConnect2;
            this.listener = bluetoothConnectionListener;
            this.tag = str;
            try {
                this.serverSocket = bluetoothAdapter.listenUsingRfcommWithServiceRecord(str, uuid);
            } catch (Exception e) {
                e.printStackTrace();
            }
            BluetoothController.this.state = BluetoothController.STATE_LISTEN;
        }

        /* JADX WARNING: Can't fix incorrect switch cases order */
        /* JADX WARNING: Code restructure failed: missing block: B:20:0x0037, code lost:
            if (r0.equals(com.lotas.bluetoothchat.BluetoothController.STATE_LISTEN) != false) goto L_0x0039;
         */
        /* JADX WARNING: Code restructure failed: missing block: B:26:0x0058, code lost:
            if (r0.equals(com.lotas.bluetoothchat.BluetoothController.STATE_CONNECTED) != false) goto L_0x005a;
         */
        /* JADX WARNING: Code restructure failed: missing block: B:28:?, code lost:
            r1.close();
         */
        /* JADX WARNING: Code restructure failed: missing block: B:29:0x005e, code lost:
            r0 = move-exception;
         */
        /* JADX WARNING: Code restructure failed: missing block: B:31:?, code lost:
            r0.printStackTrace();
         */
        /* JADX WARNING: Code restructure failed: missing block: B:33:0x0069, code lost:
            if (r0.equals(com.lotas.bluetoothchat.BluetoothController.STATE_NONE) == false) goto L_0x0027;
         */
        /* Code decompiled incorrectly, please refer to instructions dump. */
        public void run() {
            /*
                r7 = this;
            L_0x0000:
                com.lotas.bluetoothchat.BluetoothController r0 = com.lotas.bluetoothchat.BluetoothController.this
                java.lang.String r0 = r0.state
                java.lang.String r1 = "connected"
                boolean r0 = r0.equals(r1)
                if (r0 == 0) goto L_0x000f
            L_0x000e:
                return
            L_0x000f:
                android.bluetooth.BluetoothServerSocket r0 = r7.serverSocket     // Catch:{ Exception -> 0x002c }
                android.bluetooth.BluetoothSocket r1 = r0.accept()     // Catch:{ Exception -> 0x002c }
                if (r1 == 0) goto L_0x0000
                com.lotas.bluetoothchat.BluetoothController r6 = com.lotas.bluetoothchat.BluetoothController.this
                monitor-enter(r6)
                com.lotas.bluetoothchat.BluetoothController r0 = com.lotas.bluetoothchat.BluetoothController.this     // Catch:{ all -> 0x0029 }
                java.lang.String r0 = r0.state     // Catch:{ all -> 0x0029 }
                int r2 = r0.hashCode()     // Catch:{ all -> 0x0029 }
                switch(r2) {
                    case -1102508601: goto L_0x0031;
                    case -775651656: goto L_0x0049;
                    case -579210487: goto L_0x0052;
                    case 3387192: goto L_0x0063;
                    default: goto L_0x0027;
                }     // Catch:{ all -> 0x0029 }
            L_0x0027:
                monitor-exit(r6)     // Catch:{ all -> 0x0029 }
                goto L_0x0000
            L_0x0029:
                r0 = move-exception
                monitor-exit(r6)     // Catch:{ all -> 0x0029 }
                throw r0
            L_0x002c:
                r0 = move-exception
                r0.printStackTrace()
                goto L_0x000e
            L_0x0031:
                java.lang.String r2 = "listen"
                boolean r0 = r0.equals(r2)     // Catch:{ all -> 0x0029 }
                if (r0 == 0) goto L_0x0027
            L_0x0039:
                com.lotas.bluetoothchat.BluetoothController r0 = com.lotas.bluetoothchat.BluetoothController.this     // Catch:{ all -> 0x0029 }
                android.bluetooth.BluetoothDevice r2 = r1.getRemoteDevice()     // Catch:{ all -> 0x0029 }
                com.lotas.bluetoothchat.BluetoothConnect r3 = r7.bluetoothConnect     // Catch:{ all -> 0x0029 }
                com.lotas.bluetoothchat.BluetoothConnect$BluetoothConnectionListener r4 = r7.listener     // Catch:{ all -> 0x0029 }
                java.lang.String r5 = r7.tag     // Catch:{ all -> 0x0029 }
                r0.connected(r1, r2, r3, r4, r5)     // Catch:{ all -> 0x0029 }
                goto L_0x0027
            L_0x0049:
                java.lang.String r2 = "connecting"
                boolean r0 = r0.equals(r2)     // Catch:{ all -> 0x0029 }
                if (r0 != 0) goto L_0x0039
                goto L_0x0027
            L_0x0052:
                java.lang.String r2 = "connected"
                boolean r0 = r0.equals(r2)     // Catch:{ all -> 0x0029 }
                if (r0 == 0) goto L_0x0027
            L_0x005a:
                r1.close()     // Catch:{ Exception -> 0x005e }
                goto L_0x0027
            L_0x005e:
                r0 = move-exception
                r0.printStackTrace()     // Catch:{ all -> 0x0029 }
                goto L_0x0027
            L_0x0063:
                java.lang.String r2 = "none"
                boolean r0 = r0.equals(r2)     // Catch:{ all -> 0x0029 }
                if (r0 != 0) goto L_0x005a
                goto L_0x0027
            */
            throw new UnsupportedOperationException("Method not decompiled: com.lotas.bluetoothchat.BluetoothController.AcceptThread.run():void");
        }

        public void cancel() {
            try {
                this.serverSocket.close();
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }

    private class ConnectThread extends Thread {
        private BluetoothAdapter bluetoothAdapter;
        private BluetoothConnect bluetoothConnect;
        private BluetoothDevice device;
        private BluetoothConnect.BluetoothConnectionListener listener;
        private BluetoothSocket socket;
        private String tag;

        public ConnectThread(BluetoothDevice bluetoothDevice, BluetoothConnect bluetoothConnect2, BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, String str, UUID uuid, BluetoothAdapter bluetoothAdapter2) {
            this.device = bluetoothDevice;
            this.bluetoothConnect = bluetoothConnect2;
            this.listener = bluetoothConnectionListener;
            this.tag = str;
            this.bluetoothAdapter = bluetoothAdapter2;
            try {
                this.socket = bluetoothDevice.createRfcommSocketToServiceRecord(uuid);
            } catch (Exception e) {
                e.printStackTrace();
            }
            BluetoothController.this.state = BluetoothController.STATE_CONNECTING;
        }

        public void run() {
            this.bluetoothAdapter.cancelDiscovery();
            try {
                this.socket.connect();
                synchronized (BluetoothController.this) {
                    BluetoothController.this.connectThread = null;
                }
                BluetoothController.this.connected(this.socket, this.device, this.bluetoothConnect, this.listener, this.tag);
            } catch (Exception e) {
                try {
                    this.socket.close();
                } catch (Exception e2) {
                    e2.printStackTrace();
                }
                BluetoothController.this.connectionFailed(this.bluetoothConnect, this.listener, this.tag, e.getMessage());
            }
        }

        public void cancel() {
            try {
                this.socket.close();
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }

    private class ConnectedThread extends Thread {
        private BluetoothConnect bluetoothConnect;
        private InputStream inputStream;
        /* access modifiers changed from: private */
        public BluetoothConnect.BluetoothConnectionListener listener;
        private OutputStream outputStream;
        private BluetoothSocket socket;
        /* access modifiers changed from: private */
        public String tag;

        public ConnectedThread(BluetoothSocket bluetoothSocket, BluetoothConnect bluetoothConnect2, BluetoothConnect.BluetoothConnectionListener bluetoothConnectionListener, String str) {
            this.bluetoothConnect = bluetoothConnect2;
            this.listener = bluetoothConnectionListener;
            this.tag = str;
            this.socket = bluetoothSocket;
            try {
                this.inputStream = bluetoothSocket.getInputStream();
                this.outputStream = bluetoothSocket.getOutputStream();
            } catch (Exception e) {
                e.printStackTrace();
            }
            BluetoothController.this.state = BluetoothController.STATE_CONNECTED;
        }

        public void run() {
            while (BluetoothController.this.state.equals(BluetoothController.STATE_CONNECTED)) {
                try {
                    final byte[] bArr = new byte[1024];
                    final int read = this.inputStream.read(bArr);
                    this.bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
                        public void run() {
                            ConnectedThread.this.listener.onDataReceived(ConnectedThread.this.tag, bArr, read);
                        }
                    });
                } catch (Exception e) {
                    e.printStackTrace();
                    BluetoothController.this.connectionLost(this.bluetoothConnect, this.listener, this.tag);
                    return;
                }
            }
        }

        public void write(final byte[] bArr) {
            try {
                this.outputStream.write(bArr);
                this.bluetoothConnect.getActivity().runOnUiThread(new Runnable() {
                    public void run() {
                        ConnectedThread.this.listener.onDataSent(ConnectedThread.this.tag, bArr);
                    }
                });
            } catch (Exception e) {
                e.printStackTrace();
            }
        }

        public void cancel() {
            try {
                this.socket.close();
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }
}
