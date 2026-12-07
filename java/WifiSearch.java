package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.ProgressDialog;
import android.content.Context;
import android.content.Intent;
import android.net.ConnectivityManager;
import android.net.NetworkInfo;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.view.KeyEvent;
import android.view.View;
import android.widget.LinearLayout;
import android.text.InputType;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.EditText;
import android.widget.Toast;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.net.InetAddress;
import java.net.NetworkInterface;
import java.net.SocketException;
import java.util.ArrayList;
import java.util.List;
import java.util.Enumeration;
import java.net.Socket;
import java.net.ServerSocket;
import android.content.DialogInterface;
import java.net.InetAddress;  // Para trabalhar com endereços IP (InetAddress)
import java.net.NetworkInterface;  // Para acessar as interfaces de rede do dispositivo
import java.net.SocketException;  // Para tratar exceções relacionadas a redes
import java.net.Inet4Address;  // Para verificar se o endereço é IPv4
import java.util.Enumeration;  // Para trabalhar com Enumeration das interfaces de rede
import android.os.AsyncTask;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.io.BufferedReader;
import java.io.InputStreamReader;

public class WifiSearch extends Activity implements View.OnClickListener {
    private static final int REQUEST_DISCOVERABLE = 2;
    private static final int REQUEST_ENABLE_NETWORK = 1;
    private ArrayList<InetAddress> aDeviceList;
    private AlertDialog.Builder ab;
    private ArrayAdapter<String> nonPairedDeviceAdapter;
    private Object objLock = new Object();
    private boolean bRegisterReceiver = false;
    private Context mContext = null;
    private Button cancelBtn = null;
    private Button retryBtn = null;
    public ProgressDialog loadingDialog = null;
    private NetworkServerThread server = null;
    private NetworkClientThread client = null;
    private boolean bClientwait = false;
    private boolean bDeviceSearch = false;
    private boolean bSearchEnd = false;
    private InetAddress foundDevice = null;
    public InetAddress myip;
    public int port = 5000;
    public static String ServerOnline = "server.dbtapz.com.br";
    public static int portInt = 5000;
    public static int cancelInt = 2131099649;
    public static int retryInt = 2131099650;

    public void ClientStart(Context context, InetAddress ipAddress, int port) {
        this.client = null;
        this.client = new NetworkClientThread(context, ipAddress, port);
        //this.client.start();
        //NetworkClientThread clientTask = new NetworkClientTask("192.168.1.1", 12345);
        client.execute();  // Inicia a tarefa assíncrona
    }

    public void ServerStart(Context context, int port) {
        this.server = null;
        this.server = new NetworkServerThread(context, port);
        //this.server.start();
        //NetworkServerThread serverTask = new NetworkServerTask(12345);
        server.execute();  // Inicia a tarefa assíncrona
    }

    public void checkBluetooth() {
        if (!isNetworkAvailable()) {
            killBluetooth();
        } else {
            reqDiscoverable();
        }
    }

    private boolean isNetworkAvailable() {
        ConnectivityManager cm = (ConnectivityManager) getSystemService(Context.CONNECTIVITY_SERVICE);
        NetworkInfo activeNetwork = cm.getActiveNetworkInfo();
        return activeNetwork != null && activeNetwork.isConnectedOrConnecting();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent keyEvent) {
        if (keyEvent.getAction() != REQUEST_ENABLE_NETWORK || keyEvent.getKeyCode() != 4) {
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
            releaseNetwork();
            setResult(255, new Intent());
            finish();
        } catch (Exception e) {
        }
    }

    public void killBluetooth(int i) {
        try {
            this.bSearchEnd = true;
            releaseNetwork();
            setResult(i, new Intent());
            finish();
        } catch (Exception e) {
        }
    }

    @Override
    protected void onActivityResult(int i, int i2, Intent intent) {
        switch (i) {
            case REQUEST_ENABLE_NETWORK:
                if (i2 != -1) {
                    //ConnectionManajer.getInstance().start();
                    killBluetooth();
                    break;
                } else {
                    ConnectionManajer.getInstance().dispose();
                    ConnectionManajer.clearInstance();
                    reqDiscoverable();
                    break;
                }
            case REQUEST_DISCOVERABLE:
                //this.gw.iBluetoothOK = 1;
                searchNetwork();
                break;
        }
    }

    @Override
    public void onClick(View view) {
        if (view.getId() == cancelInt) {
            killBluetooth();
        } else if (view.getId() == retryInt) {
            releaseNetwork();
            checkBluetooth();
        }
    }

    @Override
    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        int i = 0;
        int i2 = 0;
        try {
            String[] split = Build.VERSION.RELEASE.split("\\.");
            i = Integer.parseInt(split[0]);
            i2 = Integer.parseInt(split[REQUEST_ENABLE_NETWORK]);
        } catch (Exception e) {
        }
        if (i > REQUEST_DISCOVERABLE || (i == REQUEST_DISCOVERABLE && i2 >= 3)) {
            setRequestedOrientation(6);
        } else {
            setRequestedOrientation(0);
        }
        getWindow().addFlags(128);
        requestWindowFeature(REQUEST_ENABLE_NETWORK);
        setContentView(getResources().getIdentifier("btsearch", "layout", getPackageName()));
        cancelInt = getResources().getIdentifier("bt_cancel", "id", getPackageName());
        this.cancelBtn = (Button) findViewById(cancelInt);
        this.cancelBtn.setOnClickListener(this);
        retryInt = getResources().getIdentifier("bt_retry", "id", getPackageName());
        this.retryBtn = (Button) findViewById(retryInt);
        this.retryBtn.setOnClickListener(this);
        this.mContext = this;
        checkBluetooth();
    }

    @Override
    public void onDestroy() {
        getWindow().clearFlags(128);
        if (!this.bSearchEnd) {
            releaseNetwork();
        }
        super.onDestroy();
    }

    @Override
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

    public void releaseNetwork() {
        releaseSocket();
        if (this.nonPairedDeviceAdapter != null) {
            this.nonPairedDeviceAdapter.clear();
            this.nonPairedDeviceAdapter = null;
        }
        if (this.aDeviceList != null) {
            this.aDeviceList.clear();
        }
    }

    public void releaseSocket() {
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

    public void reqDiscoverable2() {
        try {
            //InetAddress localAddress = getLocalIpAddress();
            getLocalIpAddress(new WifiSearch.OnIPSelectedListener() {
        @Override
        public void onIPSelected(InetAddress selectedIP) {
            if (selectedIP != null) {
               InetAddress localAddress = selectedIP; // Define o valor de localAddress
               String ipMessage = "Your device IP: " + localAddress.getHostAddress();
               showIpOnScreen(ipMessage); // Método para mostrar o IP na UI
               searchNetwork();
            }
        }
    });
            /*if (localAddress != null) {
                String ipMessage = "Your device IP: " + localAddress.getHostAddress();
                showIpOnScreen(ipMessage); // Método para mostrar o IP na UI
                searchNetwork();
    }*/
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    // Interface de callback para retornar o IP selecionado
    public interface OnIPSelectedListener {
        void onIPSelected(InetAddress selectedIP);
    }

    public boolean isPrivateIP(InetAddress inetAddress) {
    String ip = inetAddress.getHostAddress();
    return ip.startsWith("10.") || ip.startsWith("172.") || ip.startsWith("192.168");
}

    // Método para obter os IPs e exibir o AlertDialog
    public void getLocalIpAddress(final OnIPSelectedListener listener) {
        final List<InetAddress> validIPs = new ArrayList<>();

        try {
            // Varrendo todas as interfaces de rede
            for (Enumeration<NetworkInterface> en = NetworkInterface.getNetworkInterfaces(); en.hasMoreElements();) {
                NetworkInterface intf = en.nextElement();
                    for (Enumeration<InetAddress> enumIpAddr = intf.getInetAddresses(); enumIpAddr.hasMoreElements();) {
                        InetAddress inetAddress = enumIpAddr.nextElement();
                            if (isPrivateIP(inetAddress)) {
    validIPs.add(inetAddress);
}
                    }
            }
        } catch (SocketException ex) {
            ex.printStackTrace();
        }

        // Se não houver IPs válidos, invoca o callback com null
        if (validIPs.isEmpty()) {
            listener.onIPSelected(null);
            return;
        }

        // Converte lista de InetAddress para uma lista de String para exibição
        List<String> ipStrings = new ArrayList<>();
        for (InetAddress addr : validIPs) {
            ipStrings.add(addr.getHostAddress());
        }

        // Adapter para o AlertDialog
        ArrayAdapter<String> adapter = new ArrayAdapter<>(this, android.R.layout.simple_list_item_1, ipStrings);

        // Cria o AlertDialog com a lista de IPs e exibe
        new AlertDialog.Builder(this)
            .setTitle("Select IP")
            .setAdapter(adapter, new DialogInterface.OnClickListener() {
                @Override
                public void onClick(DialogInterface dialog, int which) {
                    // Retorna o IP selecionado ao callback
                    listener.onIPSelected(validIPs.get(which));
                }
            })
            .setNegativeButton("Cancel", new DialogInterface.OnClickListener() {
        @Override
        public void onClick(DialogInterface dialog, int which) { 
        listener.onIPSelected(null);
        }
        })
            .show();
    }

private void showDeviceList(final ArrayList<String> devices) {
    //this.loadingDialog.dismiss();
    if (devices.isEmpty()) {
        Toast.makeText(this, "No devices found", Toast.LENGTH_SHORT).show();
        this.cancelBtn.setEnabled(true);
        this.retryBtn.setEnabled(true);
        return;
    }

    AlertDialog.Builder builder = new AlertDialog.Builder(this);
    builder.setTitle("Select a device");

    ArrayAdapter<String> adapter = new ArrayAdapter<>(this, android.R.layout.simple_list_item_1, devices);
    builder.setAdapter(adapter, new DialogInterface.OnClickListener() {
        @Override
        public void onClick(DialogInterface dialog, int which) {
            String selectedIp = devices.get(which);
            connectToDevice(selectedIp);
        }
    });

    builder.setNegativeButton("Cancel", null);
    builder.setCancelable(false);
    builder.show();
}

public void scanNetworkDevices() {
    if (loadingDialog == null) {
        loadingDialog = new ProgressDialog(mContext);
        loadingDialog.setProgressStyle(ProgressDialog.STYLE_SPINNER);
        loadingDialog.setTitle("Scanning network...");
        loadingDialog.setMessage("Please wait...");
        loadingDialog.setCancelable(false);
    }
    loadingDialog.show();

    getLocalIpAddress(new OnIPSelectedListener() {
        @Override
        public void onIPSelected(InetAddress inetAddress) {
            if (inetAddress == null) {
                if (loadingDialog.isShowing()) loadingDialog.dismiss();
                Toast.makeText(WifiSearch.this, "No IP selected", Toast.LENGTH_SHORT).show();
                return;
            }

            myip = inetAddress;
            final String subnet = myip.getHostAddress().substring(0, myip.getHostAddress().lastIndexOf('.'));
            final ArrayList<String> devices = new ArrayList<String>();

            Thread scanThread = new Thread(new Runnable() {
                @Override
                public void run() {
                    for (int i = 1; i <= 254; i++) {
                        String ip = subnet + "." + i;
                        try {
                            InetAddress addr = InetAddress.getByName(ip);
                            if (!addr.equals(myip) && addr.isReachable(500)) {
                                devices.add(ip);
                            }
                        } catch (Exception e) {
                        }
                    }

                    runOnUiThread(new Runnable() {
                        @Override
                        public void run() {
                            if (loadingDialog != null && loadingDialog.isShowing()) {
                                loadingDialog.dismiss();
                                loadingDialog = null;
                            }
                            showDeviceList(devices);
                            cancelBtn.setEnabled(true);
                            retryBtn.setEnabled(true);
                        }
                    });
                }
            });

            scanThread.start();
        }
    });
}

    public void reqDiscoverable() {
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Select Role");
    
        builder.setPositiveButton("LAN", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                // Inicia o dispositivo como servidor
                Utility.cm = new ConnectionManajer();
                reqDiscoverable2();
                dialog.dismiss();
            }
        });
        
        builder.setNeutralButton("Online", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                Utility.cm = new OnlineManajer();
                setServer();
                dialog.dismiss();
            }
        });
    
        builder.setCancelable(false);
        builder.show();
    }

    public void searchNetwork() {
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Select Role");
    
        builder.setPositiveButton("Server (Player 1)", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                // Inicia o dispositivo como servidor
                ServerStart(mContext, port);
                dialog.dismiss();
            }
        });
    
        builder.setNegativeButton("Client (Player 2)", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                // Inicia o dispositivo como cliente
                server();
                dialog.dismiss();
            }
        });
    
        builder.setCancelable(false);
        builder.show();
        this.bDeviceSearch = true;
    }

    public void setServer() {
        loadingD();
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Enter Server IP");
        // teclado proprio (OnScreenKeyboard): o do sistema some ao fechar e nao volta, e no PSP nao abria
        String[] kbHints = new String[2];
        kbHints[0] = ServerOnline == null ? "IP / host" : ServerOnline;
        kbHints[1] = String.valueOf(portInt);
        boolean[] kbNum = new boolean[2];
        kbNum[1] = true;
        final OnScreenKeyboard kb = new OnScreenKeyboard(this, kbHints, null, kbNum);
        builder.setView(kb.view());
        builder.setPositiveButton("OK", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                String text = kb.getText(0);
                String port = kb.getText(1);
                final String ip = text == null || text.isEmpty() ? ServerOnline : text.trim();
                portInt = port == null || port.isEmpty() || !port.matches("\\d+") ? portInt : Integer.parseInt(port);
                if (ip == null || ip.isEmpty()) {
                    bDeviceSearch = false;  
                    cancelBtn.setEnabled(true);
                    retryBtn.setEnabled(true);
                } else {
                    OnlineLobbyClient.server = ip.contains("://") ? ip.substring(ip.indexOf("://") + 3) : ip;
                    OnlineLobbyClient.port = portInt;
                    Intent bluetoothIntent = new Intent(WifiSearch.this, OnlineSearch.class);
                    startActivity(bluetoothIntent);
                }
                dialog.dismiss();
            }
        });
    
        builder.setNegativeButton("Cancel", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                dialog.cancel();
                bDeviceSearch = false;  
                cancelBtn.setEnabled(true);
                retryBtn.setEnabled(true);
            }
        });
        builder.setCancelable(false);
        builder.show();
    }
    
    public void showToast(final String str) {
        runOnUiThread(new Runnable() {
        @Override
            public void run() {
                showIpOnScreen(str);
            }
        });
    }

    public void loadingD() {
        this.cancelBtn.setEnabled(false);
        this.retryBtn.setEnabled(false);
        this.loadingDialog = new ProgressDialog(this.mContext);
        this.loadingDialog.setProgressStyle(ProgressDialog.STYLE_SPINNER);
        this.loadingDialog.setTitle("Searching for devices...");
        this.loadingDialog.setMessage("Please wait...");
        this.loadingDialog.setCancelable(true);
        this.loadingDialog.setOnCancelListener(new DialogInterface.OnCancelListener() {
            @Override
            public void onCancel(DialogInterface dialog) {
                bDeviceSearch = false;  
                cancelBtn.setEnabled(true);
                retryBtn.setEnabled(true);
            }
        });
    }

    public void server() {
        loadingD();
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Automatic or Manual");
    
        builder.setPositiveButton("Automatic", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                scanNetworkDevices();
                dialog.dismiss();
            }
        });
        
        builder.setNegativeButton("Manual", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                showIpInputDialog();
                dialog.dismiss();
            }
        });
        builder.setCancelable(false);
        builder.show();
        this.bDeviceSearch = true;
    }

    private void showIpInputDialog() {
        //ServerStart(this.mContext, port);
        AlertDialog.Builder builder = new AlertDialog.Builder(this);
        builder.setTitle("Enter Device IP");

        String[] kbHints = new String[1];
        kbHints[0] = "IP";
        final OnScreenKeyboard kb = new OnScreenKeyboard(this, kbHints, null, null);
        builder.setView(kb.view());

        builder.setPositiveButton("OK", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                String ip = kb.getText(0);
                connectToDevice(ip);
            }
        });
        
        builder.setNegativeButton("Cancel", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                dialog.cancel();
                bDeviceSearch = false;  
                cancelBtn.setEnabled(true);
                retryBtn.setEnabled(true);
            }
        });
        builder.setCancelable(false);
        builder.show();
    }

    private void showIpOnScreen(String ipMessage) {
        Toast.makeText(WifiSearch.this, ipMessage, Toast.LENGTH_LONG).show();
    }

    private void connectToDevice(String ip) {
        try {
            InetAddress ipAddress = InetAddress.getByName(ip);
            ClientStart(this.mContext, ipAddress, port);
        } catch (Exception e) {
            showIpOnScreen(e.getMessage());
        }
    }
    
    
    public class NetworkClientThread extends AsyncTask<Void, Void, String> {
    //private static final UUID TECHBOOSTER_BTSAMPLE_UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
    private boolean bCanceled = false;
    private boolean bServerChange = false;
    private final Context mContext;
    private final InetAddress serverAddress;
    private final int port;
    private Socket socket;
    private DataOutputStream out;
    private DataInputStream in;
    private ProgressDialog progressDialog;
    public String error = "";
    
    public NetworkClientThread(Context context, InetAddress serverAddress, int port /*,BluetoothAdapter bluetoothAdapter*/) {
        this.mContext = context;
        this.serverAddress = serverAddress;
        this.port = port;
        progressDialog = new ProgressDialog(mContext);
        progressDialog.setProgressStyle(ProgressDialog.STYLE_SPINNER);
        progressDialog.setTitle(0x7f05000b/*"Connecting..."*/);
        progressDialog.setMessage(mContext.getString(0x7f05000c)/*"Please wait while connecting..."*/);
        progressDialog.show();
        //this.myClientAdapter = bluetoothAdapter;
    }

    @Override
    protected void onPreExecute() {
        super.onPreExecute();
    }

    @Override
protected String doInBackground(Void... voidArr) {
    int attempts = 5;  // Número de tentativas de conexão
    int retryDelay = 5000;  // Tempo de espera entre tentativas (2 segundos)

    for (int i = 0; i < attempts; i++) {
        try {
            socket = new Socket();
            InetSocketAddress address = new InetSocketAddress(serverAddress, port);
            //Utility.GetGlobalWork().iBluetoothOK = 1;
            //Utility.GetGlobalWork().bBluetoothEnebled = true;
            socket.connect(address);
            ConnectionManajer.getInstance().setSocket2(socket, false);
            //ConnectionManajer.getInstance().start();
            //Utility.GetGlobalWork().bluetoothIntent = null;
            //Utility.GetGlobalWork().bRenderStop = false;
            /*try {
                System.gc();
                Thread.sleep(20L);
            } catch (InterruptedException e) {
            }*/
            return "Wi-Fi Connected";
        } catch (IOException e) {
            error = e.getMessage();
            System.out.println("Attempt " + (i + 1) + " failed: " + error);

            try {
                Thread.sleep(retryDelay);  // Espera antes de tentar novamente
            } catch (InterruptedException ie) {
                Thread.currentThread().interrupt();
                return "Conexão cancelada";
            }
        }
    }
    return "Wi-Fi Connection Failed";
}


    @Override
    protected void onPostExecute(String result) {
        super.onPostExecute(result);
        progressDialog.dismiss();

        if (result.equals("Wi-Fi Connected")) {
            // Conexão bem-sucedida, agora envie/receba dados.
            killBluetooth(-1);
            Toast.makeText(mContext, result, Toast.LENGTH_SHORT).show();
            //new WifiSearch().ServerStart(this.mContext, this.port);
        } else {
            // Falha na conexão
            // Pode reiniciar ou informar o usuário
            killBluetooth(-1);
            showError(result + ": " + error);
        }
    }

    private void showError(String message) {
        // Exibir erro (pode ser um Toast ou outro tipo de mensagem)
        System.out.println("Connection error: " + message);
        Toast.makeText(mContext, message, Toast.LENGTH_SHORT).show();
    }

    private boolean isWiFiConnection() {
        // Verifica se a conexão Wi-Fi está ativa
        // Aqui você pode verificar a conectividade Wi-Fi de forma mais detalhada
        return serverAddress != null && port != 0; // Exemplo simples
    }
}

    public class NetworkServerThread extends AsyncTask<Void, Void, String> {
    private Context mContext;
    private int port;
    private ServerSocket serverSocket;
    private DataOutputStream out;
    private DataInputStream in;
    private ProgressDialog progressDialog;
    
    public NetworkServerThread(Context context, int port) {
        this.mContext = context;
        this.port = port;
    }

    @Override
    protected void onPreExecute() {
        super.onPreExecute();
        // Exibe o ProgressDialog informando que o servidor está sendo iniciado
        progressDialog = new ProgressDialog(mContext);
        progressDialog.setProgressStyle(ProgressDialog.STYLE_SPINNER);
        progressDialog.setTitle("Starting Server...");
        progressDialog.setMessage("Waiting for client connection...");
        progressDialog.show();
    }

    @Override
    protected String doInBackground(Void... voidArr) {
        String result = "ok";
        if (isCancelled()) {
            return "cancel";
        }

        try {
            // Inicializa o ServerSocket na porta especificada
            serverSocket = new ServerSocket(port);
            serverSocket.setSoTimeout(25000);  // Tempo limite de 15 segundos para esperar por conexão
            System.out.println("Server started on port " + port);

            // Aguarda a conexão de um cliente
            System.out.println("Client connected!");
            serverSocket.setReceiveBufferSize(256*1024); //iReceiveBufferSize = 1024*256
            //publishProgress();
            //Utility.GetGlobalWork().iBluetoothOK = 1;
            //Utility.GetGlobalWork().bBluetoothEnebled = true;
            
            ConnectionManajer.getInstance().setSocket2(this.serverSocket.accept(), true);
            serverSocket.setSoTimeout(1000);
            //ConnectionManajer.getInstance().start();
            //Utility.GetGlobalWork().bluetoothIntent = null;
            //Utility.GetGlobalWork().bRenderStop = false;
            /*try {
                System.gc();
                Thread.sleep(20L);
            } catch (InterruptedException e) {
            }*/
            //ConnectionManajer.getInstance().start();
            /*new Thread(new Runnable() {
                @Override
                public void run() {
                    ConnectionManajer.getInstance().start();  // Chama o start() na instância
                }
            }).start();*/
            // Envia uma mensagem inicial para o cliente
            //out.writeUTF("Hello from server!");

            // Lê continuamente as mensagens do cliente
            String message;
            /*while ((message = in.readUTF()) != null) {
                System.out.println("Received from client: " + message);
            }*/

        } catch (IOException e) {
            e.printStackTrace();
            result = "error";
        } /*finally {
            // Fecha a conexão no final
            closeConnection();
        }*/
        try {
            this.serverSocket.close();
        } catch (IOException e2) {
        }

        return result;
    }

    @Override
    protected void onPostExecute(String result) {
        super.onPostExecute(result);
        progressDialog.dismiss(); // Fecha o ProgressDialog

        if ("ok".equals(result)) {
            // A comunicação foi bem-sucedida
            //new WifiSearch().killBluetooth(-1);
            killBluetooth(-1);
            System.out.println("Server communication completed successfully.");
        } else {
            // Houve um erro ao tentar estabelecer a conexão
            //new WifiSearch().killBluetooth();
            killBluetooth();
            System.out.println("Error in server communication.");
        }
        Toast.makeText(mContext, result, Toast.LENGTH_SHORT).show();
    }

    @Override
    protected void onCancelled() {
        super.onCancelled();
        // Cancela o servidor e fecha a conexão quando a tarefa for cancelada
        //closeConnection();
        try {
        this.serverSocket.close();
        //Utility.GetGlobalWork().iBluetoothOK = -1;
        } catch (IOException e) {
        }
    }
}
}