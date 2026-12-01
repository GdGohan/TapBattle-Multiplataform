/* j2c v4: OnlineManajer */
#include "j2c_all.h"

const char * OnlineManajer_TAG;
OnlineManajer * OnlineManajer__instance;
void OnlineManajer___init(OnlineManajer *self) {
    if (!self) return;
}

OnlineManajer *OnlineManajer_new(void) {
    OnlineManajer *self = (OnlineManajer *)J2C_OBJECT_CALLOC(1, sizeof(OnlineManajer));
    if (!self) return NULL;
    self->__cls = OnlineManajer_CLSID;
    self->onlineRole = false;
    self->socketBt = NULL;
    self->socketTcp = NULL;
    self->isServer = false;
    self->readLock = J2C_TODO("new de classe externa", "Object");
    self->writeLock = J2C_TODO("new de classe externa", "Object");
    self->connected = J2C_TODO("new de classe externa", "AtomicBoolean");
    self->stopRead = J2C_TODO("new de classe externa", "AtomicBoolean");
    self->readBuffer = ByteArrayOutputStream_new();
    self->bReadOK = false;
    self->readSize = 0;
    self->lastSent = NULL;
    OnlineManajer___init(self);
    return self;
}

/* completo: 0 TODO */
OnlineManajer * OnlineManajer_getInstance(void) {
    if ((OnlineManajer__instance == NULL)) {
        (OnlineManajer__instance = OnlineManajer_new());
    }
    return OnlineManajer__instance;
}

/* completo: 0 TODO */
void OnlineManajer_clearInstance(void) {
    if ((OnlineManajer__instance != NULL)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                OnlineManajer_dispose(OnlineManajer__instance);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        (OnlineManajer__instance = NULL);
        }
    }
}

/* completo: 0 TODO */
void OnlineManajer_setOnlineRole(OnlineManajer *self, bool role) {
    (self->onlineRole = role);
}

/* completo: 0 TODO */
bool OnlineManajer_getOnlineRole(OnlineManajer *self) {
    return self->onlineRole;
}

/* completo: 0 TODO */
int32_t OnlineManajer_readIntLE(int8_t * b, int32_t off) {
    return ((((b[off] & 0xFF) | ((b[(off + 1)] & 0xFF) << 8)) | ((b[(off + 2)] & 0xFF) << 16)) | ((b[(off + 3)] & 0xFF) << 24));
}

/* completo: 0 TODO */
int32_t OnlineManajer_readShortLE(int8_t * b, int32_t off) {
    return ((b[off] & 0xFF) | ((b[(off + 1)] & 0xFF) << 8));
}

/* completo: 0 TODO */
int32_t OnlineManajer_u8(int8_t b) {
    return (b & 0xFF);
}

/* completo: 0 TODO */
bool OnlineManajer_hasFullPacket(int32_t length) {
    return (length >= 90);
}

/* completo: 0 TODO */
int32_t OnlineManajer_getPacketType(int8_t * pkt) {
    return (pkt[0] & 0xFF);
}

/* completo: 0 TODO */
int32_t OnlineManajer_readTapX(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, off);
}

/* completo: 0 TODO */
int32_t OnlineManajer_readTapY(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, (off + 4));
}

/* completo: 0 TODO */
int32_t OnlineManajer_readJoyTrig(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, off);
}

/* completo: 0 TODO */
int32_t OnlineManajer_readJoy(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, (off + 4));
}

/* completo: 0 TODO */
int32_t OnlineManajer_readTouchVal1(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, (off + 2));
}

/* completo: 0 TODO */
int32_t OnlineManajer_readTouchVal2(int8_t * b, int32_t off) {
    return OnlineManajer_readIntLE(b, (off + 6));
}

/* completo: 0 TODO */
void OnlineManajer_extractCpuRand(int8_t * pkt, int32_t * out3xShort) {
    int32_t off = 1;
    (out3xShort[0] = OnlineManajer_readShortLE(pkt, off));
    (off += 2);
    (out3xShort[1] = OnlineManajer_readShortLE(pkt, off));
    (off += 2);
    (out3xShort[2] = OnlineManajer_readShortLE(pkt, off));
}

/* completo: 0 TODO */
int32_t OnlineManajer_extractEventFlag(int8_t * pkt) {
    return (pkt[7] & 0xFF);
}

/* completo: 0 TODO */
void OnlineManajer_extractEventValues(int8_t * pkt, int32_t * out3bytes) {
    int32_t off = 9;
    (out3bytes[0] = (pkt[off] & 0xFF));
    (out3bytes[1] = (pkt[(off + 1)] & 0xFF));
    (out3bytes[2] = (pkt[(off + 2)] & 0xFF));
}

/* parcial: 2 TODO */
void OnlineManajer_setSocket__0(OnlineManajer *self, BluetoothSocket * sock, bool server) {
    OnlineManajer_dispose(self);
    (self->socketBt = sock);
    (self->socketTcp = NULL);
    (self->isServer = server);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->in = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getInputStream"));
    (self->out = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getOutputStream"));
    AtomicBoolean_set(self->connected, true);
}

/* completo: 0 TODO */
void OnlineManajer_setSocket__1(OnlineManajer *self, Socket * sock, bool server) {
    OnlineManajer_dispose(self);
    (self->socketTcp = sock);
    (self->socketBt = NULL);
    (self->isServer = server);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->in = Socket_getInputStream(sock));
    (self->out = Socket_getOutputStream(sock));
    AtomicBoolean_set(self->connected, true);
}

/* parcial: 2 TODO */
void OnlineManajer_start(OnlineManajer *self) {
    if (((self->ioThread != NULL) && J2C_TODO("API externa sem esse metodo", "Thread.isAlive"))) {
        return;
    }
    if ((self->in == NULL)) {
        return;
    }
    AtomicBoolean_set(self->stopRead, false);
    (self->ioThread = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineManajer_anon1_new(self))));
    J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
    Thread_start(self->ioThread);
}

/* completo: 0 TODO */
void OnlineManajer_ReadStop(OnlineManajer *self, bool stop) {
    AtomicBoolean_set(self->stopRead, stop);
}

/* parcial: 1 TODO */
void OnlineManajer_readerLoop(OnlineManajer *self) {
    int8_t * buf = J2C_NEWARR(int8_t, 1024);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            while (AtomicBoolean_get(self->connected)) {
                {
                if (AtomicBoolean_get(self->stopRead)) {
                    {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    Thread_sleep(10);
                    continue;
                    }
                }
                bool volatile ok = false;
                if ((self->socketBt != NULL)) {
                    {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    (ok = j2c_virt_isConnected_0((void *)(self->socketBt)));
                    }
                } else if ((self->socketTcp != NULL)) {
                    {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    (ok = (!J2C_TODO("API externa sem esse metodo", "Socket.isClosed")));
                    }
                }
                if ((!ok)) {
                    break;
                }
                int32_t n = InputStream_readArray(self->in, buf);
                if ((n <= 0)) {
                    break;
                }
                ByteArrayOutputStream_write(self->readBuffer, buf, 0, n);
                (self->readSize = ByteArrayOutputStream_size(self->readBuffer));
                (self->bReadOK = true);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * ignored = j2c_te1;
                (void)ignored;
            } else {
                AtomicBoolean_set(self->connected, false);
                OnlineManajer_safeCloseBt(self->socketBt);
                OnlineManajer_safeCloseTcp(self->socketTcp);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            AtomicBoolean_set(self->connected, false);
            OnlineManajer_safeCloseBt(self->socketBt);
            OnlineManajer_safeCloseTcp(self->socketTcp);
        }
    }
}

/* completo: 0 TODO */
bool OnlineManajer_isConnect(OnlineManajer *self) {
    return AtomicBoolean_get(self->connected);
}

/* completo: 0 TODO */
bool OnlineManajer_isServer(OnlineManajer *self) {
    return self->isServer;
}

/* completo: 0 TODO */
void OnlineManajer_setData(OnlineManajer *self, int8_t * data) {
    if (((data == NULL) || (J2C_ALEN(data) == 0))) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->out != NULL)) {
        {
        OutputStream_writeArray(self->out, data);
        OutputStream_flush(self->out);
        (self->lastSent = J2C_arrcopyOf(data, (int32_t)J2C_ALEN(data), sizeof(*(data))));
        }
    }
}

/* completo: 0 TODO */
int8_t * OnlineManajer_getData(OnlineManajer *self) {
    if ((!self->bReadOK)) {
        return NULL;
    }
    return ByteArrayOutputStream_toByteArray(self->readBuffer);
}

/* completo: 0 TODO */
int32_t OnlineManajer_getReadDataSize(OnlineManajer *self) {
    return self->readSize;
}

/* completo: 0 TODO */
int8_t * OnlineManajer_getSendData(OnlineManajer *self) {
    return self->lastSent;
}

/* completo: 0 TODO */
void OnlineManajer_clearData(OnlineManajer *self) {
    ByteArrayOutputStream_reset(self->readBuffer);
    (self->readSize = 0);
    (self->bReadOK = false);
}

/* completo: 0 TODO */
void OnlineManajer_reset(OnlineManajer *self) {
    OnlineManajer_clearData(self);
    (self->lastSent = NULL);
}

/* parcial: 1 TODO */
void OnlineManajer_dispose(OnlineManajer *self) {
    AtomicBoolean_set(self->stopRead, true);
    if ((self->ioThread != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("API externa sem esse metodo", "Thread.interrupt");
        (self->ioThread = NULL);
        }
    }
    AtomicBoolean_set(self->connected, false);
    OnlineManajer_safeCloseBt(self->socketBt);
    OnlineManajer_safeCloseTcp(self->socketTcp);
    (self->socketBt = NULL);
    (self->socketTcp = NULL);
    (self->in = NULL);
    (self->out = NULL);
    OnlineManajer_reset(self);
}

/* completo: 0 TODO */
void OnlineManajer_safeCloseBt(BluetoothSocket * s) {
    if ((s == NULL)) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    j2c_virt_close_0((void *)(s));
}

/* completo: 0 TODO */
void OnlineManajer_safeCloseTcp(Socket * s) {
    if ((s == NULL)) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Socket_close(s);
}

void OnlineManajer__clinit(void) {
    OnlineManajer_TAG = "OnlineManajer";
}

