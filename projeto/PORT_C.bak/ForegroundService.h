/* j2c v4: ForegroundService (de ForegroundService.java) */
#ifndef J2C_FOREGROUNDSERVICE_H
#define J2C_FOREGROUNDSERVICE_H

typedef struct ForegroundService {
    int32_t __cls;
    bool rodando;
    Thread * worker;
} ForegroundService;

extern int32_t ForegroundService_NOTIFICATION_ID;
extern const char * ForegroundService_CHANNEL_ID;

void ForegroundService___init(ForegroundService *self);
ForegroundService *ForegroundService_new(void);
void ForegroundService_onCreate(ForegroundService *self);
int32_t ForegroundService_onStartCommand(ForegroundService *self, Intent * intent, int32_t flags, int32_t startId);
void ForegroundService_onDestroy(ForegroundService *self);
void ForegroundService_onTaskRemoved(ForegroundService *self, Intent * rootIntent);
IBinder * ForegroundService_onBind(ForegroundService *self, Intent * intent);
Notification * ForegroundService_criarNotificacao(ForegroundService *self);
int32_t ForegroundService_obterIconeApp(ForegroundService *self);
void ForegroundService_criarCanalNotificacao(ForegroundService *self);
void ForegroundService__clinit(void);
#endif
