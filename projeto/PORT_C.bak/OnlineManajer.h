/* j2c v4: OnlineManajer (de OnlineManajer.java) */
#ifndef J2C_ONLINEMANAJER_H
#define J2C_ONLINEMANAJER_H

typedef struct OnlineManajer {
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
    bool onlineRole;
    BluetoothSocket * socketBt;
    Socket * socketTcp;
    bool isServer;
    void * readLock;
    void * writeLock;
    AtomicBoolean * connected;
    AtomicBoolean * stopRead;
    ByteArrayOutputStream * readBuffer;
    int32_t readSize;
    int8_t * lastSent;
    Thread * ioThread;
} OnlineManajer;

extern const char * OnlineManajer_TAG;
extern OnlineManajer * OnlineManajer__instance;

void OnlineManajer___init(OnlineManajer *self);
OnlineManajer *OnlineManajer_new(void);
OnlineManajer * OnlineManajer_getInstance(void);
void OnlineManajer_clearInstance(void);
void OnlineManajer_setOnlineRole(OnlineManajer *self, bool role);
bool OnlineManajer_getOnlineRole(OnlineManajer *self);
int32_t OnlineManajer_readIntLE(int8_t * b, int32_t off);
int32_t OnlineManajer_readShortLE(int8_t * b, int32_t off);
int32_t OnlineManajer_u8(int8_t b);
bool OnlineManajer_hasFullPacket(int32_t length);
int32_t OnlineManajer_getPacketType(int8_t * pkt);
int32_t OnlineManajer_readTapX(int8_t * b, int32_t off);
int32_t OnlineManajer_readTapY(int8_t * b, int32_t off);
int32_t OnlineManajer_readJoyTrig(int8_t * b, int32_t off);
int32_t OnlineManajer_readJoy(int8_t * b, int32_t off);
int32_t OnlineManajer_readTouchVal1(int8_t * b, int32_t off);
int32_t OnlineManajer_readTouchVal2(int8_t * b, int32_t off);
void OnlineManajer_extractCpuRand(int8_t * pkt, int32_t * out3xShort);
int32_t OnlineManajer_extractEventFlag(int8_t * pkt);
void OnlineManajer_extractEventValues(int8_t * pkt, int32_t * out3bytes);
void OnlineManajer_setSocket__0(OnlineManajer *self, BluetoothSocket * sock, bool server);
void OnlineManajer_setSocket__1(OnlineManajer *self, Socket * sock, bool server);
void OnlineManajer_start(OnlineManajer *self);
void OnlineManajer_ReadStop(OnlineManajer *self, bool stop);
void OnlineManajer_readerLoop(OnlineManajer *self);
bool OnlineManajer_isConnect(OnlineManajer *self);
bool OnlineManajer_isServer(OnlineManajer *self);
void OnlineManajer_setData(OnlineManajer *self, int8_t * data);
int8_t * OnlineManajer_getData(OnlineManajer *self);
int32_t OnlineManajer_getReadDataSize(OnlineManajer *self);
int8_t * OnlineManajer_getSendData(OnlineManajer *self);
void OnlineManajer_clearData(OnlineManajer *self);
void OnlineManajer_reset(OnlineManajer *self);
void OnlineManajer_dispose(OnlineManajer *self);
void OnlineManajer_safeCloseBt(BluetoothSocket * s);
void OnlineManajer_safeCloseTcp(Socket * s);
void OnlineManajer__clinit(void);
#endif
