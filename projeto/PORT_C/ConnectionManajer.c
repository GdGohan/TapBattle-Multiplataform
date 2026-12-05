/* j2c v4: ConnectionManajer */
#include "j2c_all.h"

ConnectionManajer * ConnectionManajer_instance;
static void cm_worker(void *p) { ConnectionManajer_run((ConnectionManajer *)p); }
int8_t * ConnectionManajer_peerData;
int32_t ConnectionManajer_HS;
void ConnectionManajer___init(ConnectionManajer *self) {
    if (!self) return;
}

ConnectionManajer *ConnectionManajer_new(void) {
    ConnectionManajer *self = (ConnectionManajer *)J2C_OBJECT_CALLOC(1, sizeof(ConnectionManajer));
    if (!self) return NULL;
    self->__cls = ConnectionManajer_CLSID;
    self->btSocket = NULL;
    self->in = NULL;
    self->out = NULL;
    self->bWrite = false;
    self->bWriteBuf = NULL;
    self->bWriteData = NULL;
    self->bReadData = J2C_NEWARR(int8_t, 4096);
    self->iBufferPos = 0;
    self->bServer = false;
    self->bCanceled = false;
    self->bSendOK = false;
    self->bReadOK = false;
    self->iBusyCount = 0;
    self->bConnect = true;
    self->bResdStop = false;
    self->bout = NULL;
    self->btSocket2 = NULL;
    self->worker = NULL;
    ConnectionManajer___init(self);
    return self;
}

/* parcial: 1 TODO */
void ConnectionManajer_clearInstance(void) {
    if ((ConnectionManajer_instance != NULL)) {
        {
        (ConnectionManajer_instance->bCanceled = true);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo inexistente", "ConnectionManajer.join");
        if ((ConnectionManajer_instance->btSocket != NULL)) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            j2c_virt_close_0((void *)(ConnectionManajer_instance->btSocket));
            (ConnectionManajer_instance->btSocket = NULL);
            }
        }
        if ((ConnectionManajer_instance->btSocket2 != NULL)) {
            {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Socket_close(ConnectionManajer_instance->btSocket2);
            (ConnectionManajer_instance->btSocket2 = NULL);
            }
        }
        (ConnectionManajer_instance = NULL);
        }
    }
}

/* completo: 0 TODO */
ConnectionManajer * ConnectionManajer_getInstance(void) {
    if ((ConnectionManajer_instance == NULL)) {
        {
        (ConnectionManajer_instance = ConnectionManajer_new());
        }
    }
    (ConnectionManajer_instance->bCanceled = false);
    return ConnectionManajer_instance;
}

/* completo: 0 TODO */
void ConnectionManajer_ReadStop(ConnectionManajer *self, bool z) {
    (self->bResdStop = z);
}

/* completo: 0 TODO */
void ConnectionManajer_cancel(ConnectionManajer *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->btSocket != NULL)) {
        {
        j2c_virt_close_0((void *)(self->btSocket));
        (self->btSocket = NULL);
        }
    }
    if ((self->btSocket2 != NULL)) {
        {
        Socket_close(self->btSocket2);
        (self->btSocket2 = NULL);
        }
    }
}

/* completo: 0 TODO */
bool ConnectionManajer_checkSocket2(ConnectionManajer *self) {
    return ((self->btSocket2 != NULL) && Socket_isConnected(self->btSocket2));
}

/* completo: 0 TODO */
bool ConnectionManajer_checkSocket(ConnectionManajer *self) {
    return (self->btSocket != NULL);
}

/* completo: 0 TODO */
void ConnectionManajer_clearData(ConnectionManajer *self) {
    (self->bReadOK = false);
    (self->iBufferPos = 0);
}

/* parcial: 1 TODO */
void ConnectionManajer_dispose(ConnectionManajer *self) {
    (self->bCanceled = true);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    J2C_TODO("metodo desconhecido", "join");
    if ((self->btSocket != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        j2c_virt_close_0((void *)(self->btSocket));
        (self->btSocket = NULL);
        }
    }
    if ((self->btSocket2 != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Socket_close(self->btSocket2);
        (self->btSocket2 = NULL);
        }
    }
    (self->bResdStop = false);
}

/* completo: 0 TODO */
int8_t * ConnectionManajer_getData(ConnectionManajer *self) {
    if (self->bReadOK) {
        {
        return self->bReadData;
        }
    }
    return NULL;
}

/* completo: 0 TODO */
int32_t ConnectionManajer_getReadDataSize(ConnectionManajer *self) {
    return self->iBufferPos;
}

/* completo: 0 TODO */
int8_t * ConnectionManajer_getSendData(ConnectionManajer *self) {
    return self->bWriteData;
}

/* completo: 0 TODO */
bool ConnectionManajer_isConnect(ConnectionManajer *self) {
    return self->bConnect;
}

/* completo: 0 TODO */
bool ConnectionManajer_isServer(ConnectionManajer *self) {
    return self->bServer;
}

/* completo: 0 TODO */
void ConnectionManajer_reset(ConnectionManajer *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((self->in != NULL) && (InputStream_available(self->in) > 0))) {
                {
                int8_t * bArr = J2C_NEWARR(int8_t, InputStream_available(self->in));
                InputStream_readBuf(self->in, bArr, 0, J2C_ALEN(bArr));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                ConnectionManajer_logError(self, e);
            }
        }
    }
    (self->bWrite = false);
    (self->bSendOK = false);
    (self->bReadOK = false);
    (self->iBusyCount = 0);
    (self->iBufferPos = 0);
}

/* completo: 0 TODO */
void ConnectionManajer_trocarListas(ConnectionManajer *self) {
    (ConnectionManajer_peerData = NULL);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            GlobalWork * gw = Utility_GetGlobalWork();
            int8_t * volatile meu = J2C_NEWARR(int8_t, ConnectionManajer_HS);
            (meu[0] = 'T');
            (meu[1] = 'C');
            (meu[2] = 'B');
            (meu[3] = '1');
            for (int32_t i = 0; (i < 256); (i++)) {
                {
                if (((Utility_checkFile(gw->context, J2C_concat(J2C_concat("char", Utility_InttoString(2, i)), ".pac")) && Utility_checkFile(gw->context, J2C_concat(J2C_concat("chardemo", Utility_InttoString(2, i)), ".pac"))) && Utility_checkFile(gw->context, J2C_concat(J2C_concat("charf00", Utility_InttoString(2, i)), ".pac")))) {
                    (meu[(4 + (i / 8))] |= (1 << (i & 7)));
                }
                }
            }
            for (int32_t i = 0; (i < 1000); (i++)) {
                {
                if (Utility_checkFile(gw->context, J2C_concat(J2C_concat("card", Utility_InttoString(3, i)), ".pac"))) {
                    (meu[(36 + (i / 8))] |= (1 << (i & 7)));
                }
                }
            }
            OutputStream_writeArray(self->out, meu);
            int8_t * volatile outro = J2C_NEWARR(int8_t, ConnectionManajer_HS);
            int32_t volatile n = 0;
            while ((n < ConnectionManajer_HS)) {
                {
                int32_t k = InputStream_readBuf(self->in, outro, n, (ConnectionManajer_HS - n));
                if ((k < 0)) {
                    J2C_ex_pop(&j2c_tf1);
                    return;
                }
                (n += k);
                }
            }
            if (((((outro[0] != 'T') || (outro[1] != 'C')) || (outro[2] != 'B')) || (outro[3] != '1'))) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            for (int32_t i = 4; (i < ConnectionManajer_HS); (i++)) {
                (outro[i] &= meu[i]);
            }
            (ConnectionManajer_peerData = outro);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                ConnectionManajer_logError(self, e);
            }
        }
    }
}

/* completo: 0 TODO */
bool ConnectionManajer_emComum(int32_t tipo, int32_t i) {
    int8_t * p = ConnectionManajer_peerData;
    if ((p == NULL)) {
        return true;
    }
    if (((i < 0) || (i >= ((tipo == 0) ? 256 : 1024)))) {
        return false;
    }
    return ((p[(((tipo == 0) ? 4 : 36) + (i / 8))] & (1 << (i & 7))) != 0);
}

/* parcial: 2 TODO */
void ConnectionManajer_setSocket(ConnectionManajer *self, BluetoothSocket * bluetoothSocket, bool z) {
    (self->btSocket = bluetoothSocket);
    (self->bServer = z);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->in = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getInputStream"));
    (self->out = J2C_TODO("metodo de objeto externo", "BluetoothSocket.getOutputStream"));
    ConnectionManajer_trocarListas(self);
}

void ConnectionManajer_setSocket2(ConnectionManajer *self, Socket * socket, bool isServer) {
    (self->btSocket2 = socket);
    (self->bServer = isServer);
    /* J2C_REVIEW: try/catch aproximado */
    (self->in = Socket_getInputStream(self->btSocket2));
    (self->out = Socket_getOutputStream(self->btSocket2));
    self->bConnect = self->in != NULL && self->out != NULL;
    if (self->bConnect) ConnectionManajer_trocarListas(self);
    if (self->worker == NULL) { self->worker = Thread_new(cm_worker, self); Thread_start(self->worker); }
}

/* completo: 0 TODO */
void ConnectionManajer_run(ConnectionManajer *self) {
    int32_t volatile i = 0;
    bool volatile z = false;
    while ((((!self->bCanceled) && (self->in != NULL)) && (self->out != NULL))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if (((self->btSocket2 == NULL) && (self->btSocket == NULL))) {
                    {
                    if ((z || ((i = (i + 1)) > 600))) {
                        {
                        J2C_ex_pop(&j2c_tf1);
                        break;
                        }
                    }
                    }
                } else {
                    {
                    (z = true);
                    if (((self->out != NULL) && self->bWrite)) {
                        {
                        (self->bWrite = false);
                        OutputStream_writeArray(self->out, self->bWriteData);
                        (self->bSendOK = true);
                        (self->bReadOK = false);
                        }
                    }
                    if (((((self->in != NULL) && (!self->bResdStop)) && self->bSendOK) && (!self->bReadOK))) {
                        {
                        (self->iBusyCount++);
                        if (((InputStream_available(self->in) > 0) || (self->iBusyCount > 200))) {
                            {
                            int32_t read = InputStream_readBuf(self->in, self->bReadData, self->iBufferPos, (J2C_ALEN(self->bReadData) - self->iBufferPos));
                            (self->iBusyCount = 0);
                            if ((read < 0)) {
                                {
                                J2C_ex_pop(&j2c_tf1);
                                break;
                                }
                            }
                            (self->iBufferPos += read);
                            if (((read > 0) && ((self->iBufferPos % 90) == 0))) {
                                {
                                (self->bSendOK = false);
                                (self->bReadOK = true);
                                }
                            }
                            }
                        }
                        }
                    }
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    Thread_sleep(5LL);
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        }
    }
    if ((self->btSocket != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        j2c_virt_close_0((void *)(self->btSocket));
        (self->btSocket = NULL);
        }
    }
    if ((self->btSocket2 != NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Socket_close(self->btSocket2);
        (self->btSocket2 = NULL);
        }
    }
    (self->bConnect = false);
}

/* completo: 0 TODO */
void ConnectionManajer_setData__0(ConnectionManajer *self, int8_t * bArr) {
    (self->bWriteData = NULL);
    if ((self->bWriteBuf == NULL)) {
        {
        (self->bWriteBuf = J2C_NEWARR(int8_t, 90));
        }
    }
    J2C_arraycopy(bArr, 0, self->bWriteBuf, 0, J2C_ALEN(bArr), sizeof(*(self->bWriteBuf)));
    (self->bWriteData = self->bWriteBuf);
    (self->bWrite = true);
}

/* completo: 0 TODO */
void ConnectionManajer_setData__1(ConnectionManajer *self, int8_t * bArr, int8_t * bArr2) {
    if ((bArr2 == NULL)) {
        {
        j2c_virt_setData_1((void *)(self), bArr);
        return;
        }
    }
    (self->bWriteData = NULL);
    int32_t length = (J2C_ALEN(bArr) + J2C_ALEN(bArr2));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((self->bWriteData != NULL) && (J2C_ALEN(self->bWriteData) != length))) {
        {
        (self->bWriteData = NULL);
        }
    }
    if ((self->bWriteData == NULL)) {
        {
        (self->bWriteData = J2C_NEWARR(int8_t, length));
        }
    }
    J2C_arraycopy(bArr, 0, self->bWriteData, 0, J2C_ALEN(bArr), sizeof(*(self->bWriteData)));
    J2C_arraycopy(bArr2, 0, self->bWriteData, 90, J2C_ALEN(bArr2), sizeof(*(self->bWriteData)));
    (self->bWrite = true);
}

/* parcial: 7 TODO */
void ConnectionManajer_logError(ConnectionManajer *self, Exception * e) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * dir = Utility_getFolder("");
    File * logFile = File_new2(dir, "logerror.txt");
    FileWriter * writer = FileWriter_newAppend(logFile, true);
    J2C_TODO("metodo de objeto sem tipo", "append");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(((StackTraceElement **)J2C_ex_stackTrace(e))); j2c_iNone++) {
        StackTraceElement * element = ((StackTraceElement **)J2C_ex_stackTrace(e))[j2c_iNone];
        {
        J2C_TODO("metodo de objeto sem tipo", "append");
        }
    }
    J2C_TODO("API externa sem esse metodo", "FileWriter.append");
    FileWriter_close(writer);
}

void ConnectionManajer__clinit(void) {
    ConnectionManajer_instance = NULL;
    ConnectionManajer_HS = ((4 + 32) + 128);
}

