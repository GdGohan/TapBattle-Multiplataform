package com.gdgohan.tapbattle.apk;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.net.InetAddress;
import java.net.Socket;
import java.util.ArrayList;
import java.util.List;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.*;
import java.util.*;
import java.util.concurrent.*;
import android.bluetooth.BluetoothSocket;
import android.widget.Toast;
import android.os.Environment;
import java.io.*;

public class ConnectionManajer extends Thread {
    private static ConnectionManajer instance = null;
    public BluetoothSocket btSocket = null;
    private InputStream in = null;
    private OutputStream out = null;
    private boolean bWrite = false;
    private byte[] bWriteBuf = null;
    private byte[] bWriteData = null;
    private byte[] bReadData = new byte[4096];
    private int iBufferPos = 0;
    private boolean bServer = false;
    private boolean bCanceled = false;
    private boolean bSendOK = false;
    private boolean bReadOK = false;
    private int iBusyCount = 0;
    private boolean bConnect = true;
    private boolean bResdStop = false;
    private ByteArrayOutputStream bout = null;
    public Socket btSocket2 = null;

    public static void clearInstance() {
        if (instance != null) {
            instance.bCanceled = true;
            try {
                instance.join();
            } catch (Exception e) {
            }
            if (instance.btSocket != null) {
                try {
                    instance.btSocket.close();
                } catch (Exception e2) {
                }
                instance.btSocket = null;
            }
            if (instance.btSocket2 != null) {
                try {
                    instance.btSocket2.close();
                } catch (Exception e2) {
                }
                instance.btSocket2 = null;
            }
            instance = null;
        }
    }

    public static ConnectionManajer getInstance() {
        if (instance == null) {
            instance = new ConnectionManajer();
        }
        instance.bCanceled = false;
        return instance;
    }

    public void ReadStop(boolean z) {
        this.bResdStop = z;
    }

    public void cancel() {
        try {
            if (this.btSocket != null) {
                this.btSocket.close();
                this.btSocket = null;
            }
            if (this.btSocket2 != null) {
                this.btSocket2.close();
                this.btSocket2 = null;
            }
        } catch (IOException e) {
            logError(e);
        }
    }

    public boolean checkSocket2() {
        return this.btSocket2 != null && this.btSocket2.isConnected();
    }
    public boolean checkSocket() {
        return this.btSocket != null;
    }


    public void clearData() {
        this.bReadOK = false;
        this.iBufferPos = 0;
    }

    public void dispose() {
        this.bCanceled = true;
        try {
            join();
        } catch (Exception e) {
            logError(e);
        }
        if (this.btSocket != null) {
            try {
                this.btSocket.close();
            } catch (Exception e2) {
                logError(e2);
            }
            this.btSocket = null;
        }
        if (this.btSocket2 != null) {
            try {
                this.btSocket2.close();
            } catch (Exception e2) {
                logError(e2);
            }
            this.btSocket2 = null;
        }
        this.bResdStop = false;
    }

    public byte[] getData() {
        if (this.bReadOK) {
            return this.bReadData;
        }
        return null;
    }
    
    public int getReadDataSize() {
        return this.iBufferPos;
    }

    public byte[] getSendData() {
        return this.bWriteData;
    }

    public boolean isConnect() {
        return this.bConnect;
    }

    public boolean isServer() {
        return this.bServer;
    }
    
    public void reset() {
        try {
            if (this.in != null && this.in.available() > 0) {
                byte[] bArr = new byte[this.in.available()];
                this.in.read(bArr, 0, bArr.length);
            }
        } catch (Exception e) {
            logError(e);
        }
        this.bWrite = false;
        this.bSendOK = false;
        this.bReadOK = false;
        this.iBusyCount = 0;
        this.iBufferPos = 0;
    }

    /* Lutadores e cartas que os DOIS lados tem: os aparelhos podem ter dados diferentes (ex.: PSP x Android). */
    static byte[] peerData;
    private static final int HS = 4 + 32 + 128;   // "TCB1" + 256 lutadores + 1024 cartas, um bit cada

    private void trocarListas() {
        peerData = null;
        try {
            GlobalWork gw = Utility.GetGlobalWork();
            byte[] meu = new byte[HS];
            meu[0] = 'T'; meu[1] = 'C'; meu[2] = 'B'; meu[3] = '1';
            for (int i = 0; i < 256; i++) {
                if (Utility.checkFile(gw.context, "char" + Utility.InttoString(2, i) + ".pac")
                        && Utility.checkFile(gw.context, "chardemo" + Utility.InttoString(2, i) + ".pac")
                        && Utility.checkFile(gw.context, "charf00" + Utility.InttoString(2, i) + ".pac")) meu[4 + i / 8] |= 1 << (i & 7);
            }
            for (int i = 0; i < 1000; i++) {
                if (Utility.checkFile(gw.context, "card" + Utility.InttoString(3, i) + ".pac")) meu[36 + i / 8] |= 1 << (i & 7);
            }
            this.out.write(meu);
            byte[] outro = new byte[HS];
            int n = 0;
            while (n < HS) {
                int k = this.in.read(outro, n, HS - n);
                if (k < 0) return;
                n += k;
            }
            if (outro[0] != 'T' || outro[1] != 'C' || outro[2] != 'B' || outro[3] != '1') return;
            for (int i = 4; i < HS; i++) outro[i] &= meu[i];
            peerData = outro;
        } catch (Exception e) {
            logError(e);
        }
    }

    /** tipo 0 = lutador, 1 = carta. Sem conexao (ou lista) vale tudo. */
    public static boolean emComum(int tipo, int i) {
        byte[] p = peerData;
        if (p == null) return true;
        if (i < 0 || i >= (tipo == 0 ? 256 : 1024)) return false;
        return (p[(tipo == 0 ? 4 : 36) + i / 8] & (1 << (i & 7))) != 0;
    }

    public void setSocket(BluetoothSocket bluetoothSocket, boolean z) {
        this.btSocket = bluetoothSocket;
        this.bServer = z;
        try {
            this.in = this.btSocket.getInputStream();
            this.out = this.btSocket.getOutputStream();
        } catch (Exception e) {
            logError(e);
        }
        trocarListas();
    }
    public void setSocket2(Socket socket, /*InetAddress ipAddress, int port,*/ boolean isServer) {
        this.btSocket2 = socket;//new Socket(ipAddress, port);
        this.bServer = isServer;
        try {
            this.in = this.btSocket2.getInputStream();
            this.out = this.btSocket2.getOutputStream();
        } catch (Exception e) {
            logError(e);
        }
        trocarListas();
    }

    @Override
    public void run() {
        int i = 0;
        boolean z = false;
        while (!this.bCanceled && this.in != null && this.out != null) {
            try {
                if (this.btSocket2 == null && this.btSocket == null) {
                    if (z || (i = i + 1) > 600) {
                        break;
                    }
                } else {
                    z = true;
                    if (this.out != null && this.bWrite) {
                        this.bWrite = false;
                        this.out.write(this.bWriteData);
                        this.bSendOK = true;
                        this.bReadOK = false;
                    }
                    if (this.in != null && !this.bResdStop && this.bSendOK && !this.bReadOK) {
                        this.iBusyCount++;
                        if (this.in.available() > 0 || this.iBusyCount > 200) {
                            int read = this.in.read(this.bReadData, this.iBufferPos, this.bReadData.length - this.iBufferPos);
                            this.iBusyCount = 0;
                            if (read < 0) {
                                break;
                            }
                            this.iBufferPos += read;
                            // O Wi-Fi pode entregar um pacote em pedaços: só libera quando fechar os 90 bytes
                            if (read > 0 && this.iBufferPos % 90 == 0) {
                                this.bSendOK = false;
                                this.bReadOK = true;
                            }
                        }
                    }
                    try {
                        Thread.sleep(5L);
                    } catch (Exception e) {
                        logError(e);
                    }
                }
            } catch (Exception e) {
                //Toast.makeText(mContext, e.getMessage(), Toast.LENGTH_SHORT).show();
            }
        }
        if (this.btSocket != null) {
            try {
                this.btSocket.close();
            } catch (Exception e) {
                logError(e);
            }
            this.btSocket = null;
        }
        if (this.btSocket2 != null) {
            try {
                this.btSocket2.close();
            } catch (Exception e) {
                logError(e);
            }
            this.btSocket2 = null;
        }
        this.bConnect = false;
    }

    public void setData(byte[] bArr) {
        this.bWriteData = null;
        if (this.bWriteBuf == null) {
            this.bWriteBuf = new byte[90];
        }
        System.arraycopy(bArr, 0, this.bWriteBuf, 0, bArr.length);
        this.bWriteData = this.bWriteBuf;
        this.bWrite = true;
    }

    public void setData(byte[] bArr, byte[] bArr2) {
        if (bArr2 == null) {
            setData(bArr);
            return;
        }
        this.bWriteData = null;
        int length = bArr.length + bArr2.length;
        try {
            if (this.bWriteData != null && this.bWriteData.length != length) {
                this.bWriteData = null;
            }
            if (this.bWriteData == null) {
                this.bWriteData = new byte[length];
            }
            System.arraycopy(bArr, 0, this.bWriteData, 0, bArr.length);
            System.arraycopy(bArr2, 0, this.bWriteData, 90, bArr2.length);
            this.bWrite = true;
        } catch (Exception e) {
            logError(e);
            this.bCanceled = true;
            this.bConnect = false;
        }
    }
    
    private void logError(Exception e) {
        try {
            // Obtém o diretório da pasta "test" no armazenamento externo
            File dir = Utility.getFolder("");
            // Cria o arquivo log.txt no diretório especificado
            File logFile = new File(dir, "logerror.txt");
            FileWriter writer = new FileWriter(logFile, true); // Abre em modo append
            writer.append("Erro: ").append(e.toString()).append("\n");
            for (StackTraceElement element : e.getStackTrace()) {
                writer.append("\tat ").append(element.toString()).append("\n");
            }
            writer.append("\n");
            writer.close(); // Fecha o escritor para garantir a gravação
        } catch (IOException ioException) {
            ioException.printStackTrace(); // Log no console se a gravação falhar
        }
    }
}