/* j2c v4: ConnectionManajer (de ConnectionManajer.java) */
#ifndef J2C_CONNECTIONMANAJER_H
#define J2C_CONNECTIONMANAJER_H

typedef struct ConnectionManajer {
    int32_t __cls;
    BluetoothSocket * btSocket;
    InputStream * in;
    OutputStream * out;
    bool bWrite;
    int8_t * bWriteBuf;
    int8_t * bWriteData;
    int8_t * bReadData;
    int32_t iBufferPos;
    bool bServer;
    bool bCanceled;
    bool bSendOK;
    bool bReadOK;
    int32_t iBusyCount;
    bool bConnect;
    bool bResdStop;
    ByteArrayOutputStream * bout;
    Socket * btSocket2;
    Thread *worker;
} ConnectionManajer;

extern ConnectionManajer * ConnectionManajer_instance;
extern int8_t * ConnectionManajer_peerData;
extern int32_t ConnectionManajer_HS;

void ConnectionManajer___init(ConnectionManajer *self);
ConnectionManajer *ConnectionManajer_new(void);
void ConnectionManajer_clearInstance(void);
ConnectionManajer * ConnectionManajer_getInstance(void);
void ConnectionManajer_ReadStop(ConnectionManajer *self, bool z);
void ConnectionManajer_cancel(ConnectionManajer *self);
bool ConnectionManajer_checkSocket2(ConnectionManajer *self);
bool ConnectionManajer_checkSocket(ConnectionManajer *self);
void ConnectionManajer_clearData(ConnectionManajer *self);
void ConnectionManajer_dispose(ConnectionManajer *self);
int8_t * ConnectionManajer_getData(ConnectionManajer *self);
int32_t ConnectionManajer_getReadDataSize(ConnectionManajer *self);
int8_t * ConnectionManajer_getSendData(ConnectionManajer *self);
bool ConnectionManajer_isConnect(ConnectionManajer *self);
bool ConnectionManajer_isServer(ConnectionManajer *self);
void ConnectionManajer_reset(ConnectionManajer *self);
void ConnectionManajer_trocarListas(ConnectionManajer *self);
bool ConnectionManajer_emComum(int32_t tipo, int32_t i);
void ConnectionManajer_setSocket(ConnectionManajer *self, BluetoothSocket * bluetoothSocket, bool z);
void ConnectionManajer_setSocket2(ConnectionManajer *self, Socket * socket, bool isServer);
void ConnectionManajer_run(ConnectionManajer *self);
void ConnectionManajer_setData__0(ConnectionManajer *self, int8_t * bArr);
void ConnectionManajer_setData__1(ConnectionManajer *self, int8_t * bArr, int8_t * bArr2);
void ConnectionManajer_logError(ConnectionManajer *self, Exception * e);
void ConnectionManajer__clinit(void);
#endif
