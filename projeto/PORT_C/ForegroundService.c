/* j2c v4: ForegroundService */
#include "j2c_all.h"

int32_t ForegroundService_NOTIFICATION_ID;
const char * ForegroundService_CHANNEL_ID;
void ForegroundService___init(ForegroundService *self) {
    if (!self) return;
}

ForegroundService *ForegroundService_new(void) {
    ForegroundService *self = (ForegroundService *)J2C_OBJECT_CALLOC(1, sizeof(ForegroundService));
    if (!self) return NULL;
    self->__cls = ForegroundService_CLSID;
    self->rodando = true;
    ForegroundService___init(self);
    return self;
}

/* parcial: 1 TODO */
void ForegroundService_onCreate(ForegroundService *self) {
    J2C_TODO("super sem base traduzida");
    ForegroundService_criarCanalNotificacao(self);
}

/* parcial: 4 TODO */
int32_t ForegroundService_onStartCommand(ForegroundService *self, Intent * intent, int32_t flags, int32_t startId) {
    Notification * notification = ForegroundService_criarNotificacao(self);
    J2C_TODO("metodo desconhecido", "startForeground");
    if (((self->worker == NULL) || (!J2C_TODO("API externa sem esse metodo", "Thread.isAlive")))) {
        {
        (self->rodando = true);
        (self->worker = Thread_new((Task)j2c_tramp_Task_run_0, (void *)(ForegroundService_anon1_new(self))));
        J2C_TODO("API externa sem esse metodo", "Thread.setDaemon");
        Thread_start(self->worker);
        }
    }
    return J2C_TODO("campo desconhecido", "START_NOT_STICKY");
}

/* parcial: 2 TODO */
void ForegroundService_onDestroy(ForegroundService *self) {
    (self->rodando = false);
    if ((self->worker != NULL)) {
        J2C_TODO("API externa sem esse metodo", "Thread.interrupt");
    }
    J2C_TODO("super sem base traduzida");
}

/* parcial: 11 TODO */
void ForegroundService_onTaskRemoved(ForegroundService *self, Intent * rootIntent) {
    (self->rodando = false);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    J2C_TODO("metodo desconhecido", "stopForeground");
    J2C_TODO("metodo desconhecido", "stopSelf");
    VideoTexture_releaseAll();
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo de objeto sem tipo", "killProcess");
}

/* completo: 0 TODO */
IBinder * ForegroundService_onBind(ForegroundService *self, Intent * intent) {
    return NULL;
}

/* parcial: 10 TODO */
Notification * ForegroundService_criarNotificacao(ForegroundService *self) {
    void * builder;
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "O"))) {
        {
        (builder = J2C_TODO("builder Android externo", "Notification.Builder"));
        }
    } else {
        {
        (builder = J2C_TODO("builder Android externo", "Notification.Builder"));
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "setOngoing");
    return j2c_virt_build_0((void *)(builder));
}

/* parcial: 4 TODO */
int32_t ForegroundService_obterIconeApp(ForegroundService *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return J2C_TODO("campo de objeto sem tipo", "icon");
}

/* parcial: 10 TODO */
void ForegroundService_criarCanalNotificacao(ForegroundService *self) {
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "O"))) {
        {
        NotificationChannel * channel = J2C_TODO("new de classe externa", "NotificationChannel");
        NotificationManager * manager = ((NotificationManager *)(J2C_TODO("metodo desconhecido", "getSystemService")));
        if ((manager != NULL)) {
            {
            J2C_TODO("metodo de objeto externo", "NotificationManager.createNotificationChannel");
            }
        }
        }
    }
}

void ForegroundService__clinit(void) {
    ForegroundService_NOTIFICATION_ID = 1;
    ForegroundService_CHANNEL_ID = "canal_service";
}

