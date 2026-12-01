package com.gdgohan.tapbattle.apk;

import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.os.Handler;
import android.os.Looper;
import android.widget.Toast;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.io.PrintWriter;
import java.io.OutputStreamWriter;
import java.net.Socket;
import java.util.ArrayList;
import java.util.List;

public class OnlineLobbyClient {

    private static OnlineLobbyClient instance;
    public static String server = "server.dbtapz.com.br";
    public static int port = 5000;
    public static synchronized OnlineLobbyClient getInstance() {
        if (instance == null) instance = new OnlineLobbyClient();
        return instance;
    }

    private Context ctx;
    private Handler ui;

    private Socket lobbySocket;
    private BufferedReader reader;
    private OutputStream writer;

    private volatile boolean running = false;
    private Thread readThread;

    private String nickname;
    private final List<String> onlinePlayers = new ArrayList<String>();

    private Runnable onMatchStart = null;
    private Runnable onPlayerListUpdated = null;
    private Runnable onDisconnected = null; // 🔥 NOVO

    public void setOnDisconnected(Runnable r) {
        this.onDisconnected = r;
    }

    private volatile boolean waitingLogin = false;
    private Thread pingThread = null;

    public static final int RELAY_PORT = 7000;
    private static final String CHANNEL_ID = "online_lobby_channel";

    private OnlineLobbyClient() {
        ui = new Handler(Looper.getMainLooper());
    }
    
    private Runnable onLoginOk;

    public void setOnLoginOk(Runnable r) {
        onLoginOk = r;
    }

    public void setOnMatchStart(Runnable r) { this.onMatchStart = r; }
    public void setOnPlayerListUpdated(Runnable r) { this.onPlayerListUpdated = r; }

    public List<String> getPlayers() {
        synchronized (onlinePlayers) {
            return new ArrayList<String>(onlinePlayers);
        }
    }

    public boolean isConnected() {
        try {
            return running &&
                    lobbySocket != null &&
                    lobbySocket.isConnected() &&
                    !lobbySocket.isClosed();
        } catch (Exception e) { return false; }
    }


    // ============================================================
    // START
    // ============================================================
    public void start(Context c, String nick, final String host, final int port) {
        this.ctx = c;
        this.nickname = nick;

        Thread t = new Thread(new Runnable() {
            @Override public void run() {
                try {
                    lobbySocket = new Socket(host, port);
                    lobbySocket.setSoTimeout(0);

                    reader = new BufferedReader(new InputStreamReader(lobbySocket.getInputStream(), "UTF-8"));
                    writer = lobbySocket.getOutputStream();

                    running = true;
                    synchronized (onlinePlayers) { onlinePlayers.clear(); }

                    waitingLogin = true;
                    send("LOGIN " + nickname);

                    startReaderLoop();
                    startPingLoop();

                } catch (Exception e) {
                    closeLobby();
                }
            }
        });

        t.setDaemon(true);
        t.start();
    }

    // ============================================================
    // READER LOOP
    // ============================================================
    private void startReaderLoop() {
        readThread = new Thread(new Runnable() {
            @Override public void run() {
                while (running) {
                    try {
                        String line = reader.readLine();
                        if (line == null) break; // servidor fechou
                        handleMessage(line.trim());
                    } catch (Exception e) {
                        break;
                    }
                }
                closeLobby(); // 🔥 dispara evento de desconexão
            }
        });

        readThread.setDaemon(true);
        readThread.start();
    }

    // ============================================================
    // HANDLE MESSAGE
    // ============================================================
    private void handleMessage(String line) {
        if (line.equals("LOGIN_PENDING")) return;

        if (line.startsWith("LOGIN_OK")) {
    waitingLogin = false;

    // Notifica Activity que pode seguir
    if (onLoginOk != null) onLoginOk.run();

    // Mantém comportamento original (não vamos estragar nada)
    new Thread(new Runnable() {
        @Override public void run() {
            try { Thread.sleep(150); } catch (Exception ignored) {}
            requestList();
        }
    }).start();

    return;
}

        if (line.startsWith("LOGIN_FAIL")) {
            waitingLogin = false;
            stopPingLoop();
            ui.post(new Runnable() {
                @Override public void run() {
                    Toast.makeText(ctx, "Nickname não disponível.", Toast.LENGTH_LONG).show();
                }
            });
            closeLobby();
            return;
        }

        if (line.equals("BEGIN_LIST")) {
            synchronized (onlinePlayers) { onlinePlayers.clear(); }
            return;
        }

        if (line.startsWith("PLAYER ")) {
            final String name = line.substring(7).trim();
            if (name.length() > 0) {
                synchronized (onlinePlayers) {
                    if (!onlinePlayers.contains(name)) {
                        onlinePlayers.add(name);
                    }
                }
            }
            return;
        }

        if (line.equals("END_LIST")) {
            if (onPlayerListUpdated != null) ui.post(onPlayerListUpdated);
            return;
        }

        if (line.startsWith("INVITE_FROM")) {
    final String from = line.substring(12).trim();

    // Quem recebeu o convite é CLIENT
    OnlineManajer.getInstance().setOnlineRole(false);

    ui.post(new Runnable() {
        @Override
        public void run() {
            if (ctx instanceof OnlineSearch) {
                ((OnlineSearch) ctx).mostrarConvite(from);
            }
        }
    });
    return;
}

        if (line.startsWith("START")) {
            final String matchId = line.substring(5).trim();
            new Thread(new Runnable() {
                @Override public void run() { connectToRelayMatch(matchId); }
            }).start();
            return;
        }

        if (line.equals("PONG")) {
            requestList();
            return;
        }
    }

    // ============================================================
    // SEND
    // ============================================================
    public synchronized void send(String msg) {
        try {
            if (writer != null) {
                writer.write((msg + "\n").getBytes("UTF-8"));
                writer.flush();
            }
        } catch (Exception e) {
        }
    }
    
  // invite / accept / refuse
    public void invite(final String target) {
    // Marcar quem enviou o convite como SERVER
    OnlineManajer.getInstance().setOnlineRole(true);

    new Thread(new Runnable() {
        @Override
        public void run() {
            send("INVITE " + target);
        }
    }, "InviteSend").start();
}

public void accept(String from) {
    final String f = from;
    new Thread(new Runnable() {
        @Override public void run() {
        send("ACCEPT " + f);
        }
    }, "AcceptSend").start();
}

    public void refuse(String from) {
    final String f = from;
    new Thread(new Runnable() {
        @Override public void run() { send("REFUSE " + f); }
    }, "RefuseSend").start();
}


    // ============================================================
    // REQUEST LIST
    // ============================================================
    public void requestList() {
        new Thread(new Runnable() {
            @Override public void run() { send("LIST"); }
        }).start();
    }

    // ============================================================
    // PING LOOP
    // ============================================================
    private void startPingLoop() {
        if (pingThread != null && pingThread.isAlive()) return;

        pingThread = new Thread(new Runnable() {
            @Override public void run() {
                while (running) {
                    send("PING");
                    try { Thread.sleep(4000); } catch (Exception ignored) {}
                }
            }
        });

        pingThread.setDaemon(true);
        pingThread.start();
    }

    private void stopPingLoop() {
        try { pingThread.interrupt(); } catch (Exception ignored) {}
        pingThread = null;
    }

    // ============================================================
    // RELAY
    // ============================================================
    // OnlineLobbyClient.java

private void connectToRelayMatch(String matchId) {
    try {
        Socket relay = new Socket(server, RELAY_PORT);
        relay.setReceiveBufferSize(256*1024);
        relay.setTcpNoDelay(true);

        PrintWriter pw = new PrintWriter(
                new OutputStreamWriter(relay.getOutputStream(), "UTF-8"), true
        );
        pw.println("JOIN " + matchId);

        OnlineManajer bm = OnlineManajer.getInstance();

        // AQUI: usa o papel definido no invite/receive
        boolean role = bm.getOnlineRole();
        bm.setSocket2(relay, role);

        bm.start();

        GlobalWork gw = Utility.GetGlobalWork();
        if (gw != null) {
            gw.iBluetoothOK = 1;
        }

        if (onMatchStart != null) {
            ui.post(onMatchStart);
        }

    } catch (Exception e) {
    }
}

    // ============================================================
    // DISCONNECT
    // ============================================================
    public void disconnect() {
        stopPingLoop();
        closeLobby();
    }

    private void closeLobby() {
    boolean wasRunning = running;   // salva estado antes
    running = false;

    try { if (lobbySocket != null) lobbySocket.close(); } catch (Exception ignored) {}
    lobbySocket = null;
    reader = null;
    writer = null;
    waitingLogin = false;

    synchronized (onlinePlayers) { onlinePlayers.clear(); }

    if (wasRunning) {
        if (onDisconnected != null) ui.post(onDisconnected);
    }
}
}