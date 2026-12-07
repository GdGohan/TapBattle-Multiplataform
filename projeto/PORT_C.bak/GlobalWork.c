/* j2c v4: GlobalWork */
#include "j2c_all.h"

void GlobalWork___init(GlobalWork *self) {
    if (!self) return;
    GlobalWork_Init(self);
    for (int32_t i = 0; (i < J2C_ALEN(self->build_version)); (i++)) {
        {
        (self->build_version[i] = 0);
        }
    }
    (self->keyData = KeyData_new());
    (self->BtAdapter = J2C_TODO("metodo de objeto sem tipo", "getDefaultAdapter"));
    if ((!j2c_virt_equals_1((void *)(self->BtAdapter), ((void *)(NULL))))) {
        {
        (self->bBluetoothEnebled = true);
        }
    } else {
        {
        (self->bBluetoothEnebled = false);
        }
    }
}

GlobalWork *GlobalWork_new(void) {
    GlobalWork *self = (GlobalWork *)J2C_OBJECT_CALLOC(1, sizeof(GlobalWork));
    if (!self) return NULL;
    self->__cls = GlobalWork_CLSID;
    self->TouchPoints = J2CMap_new();
    self->TouchStatus = J2CMap_new();
    self->build_model = "";
    self->build_version = J2C_NEWARR(int32_t, 6);
    self->download = NULL;
    self->fScreenGameScale = 1.0f;
    self->fScreenScale = 1.0f;
    self->gl = NULL;
    self->iAppFree = 0;
    self->iPauseWait = 0;
    self->iScreenOffsetX = 0;
    self->iScreenOffsetY = 0;
    self->iSmapEnd = 0;
    self->keyData = NULL;
    self->sFilesPath = "";
    self->smapK = "";
    self->tm = NULL;
    self->debugValue = (-1);
    self->debugValue2 = 0;
    GlobalWork___init(self);
    return self;
}

/* completo: 0 TODO */
void GlobalWork_Init(GlobalWork *self) {
    (self->bBackKey = false);
    (self->bRenderStop = false);
    (self->bResume = false);
    (self->bAppPause = false);
    (self->bThreadActive = true);
}

/* completo: 0 TODO */
void GlobalWork_dispose(GlobalWork *self) {
    (self->bThreadActive = false);
    (self->keyData = NULL);
    (self->bluetoothIntent = NULL);
}

/* completo: 0 TODO */
void * GlobalWork_getGLES(GlobalWork *self) {
    if (J2C_isinst((const void *)(self->gl), (int32_t)(GL20_CLSID))) {
        {
        return ((GL20 *)(self->gl));
        }
    }
    return ((GL10 *)(self->gl));
}

/* completo: 0 TODO */
TCBManajer * GlobalWork_getTCBM(GlobalWork *self) {
    if (J2C_isinst((const void *)(self->tm), (int32_t)(TCBMan_2_CLSID))) {
        {
        return ((TCBMan_2 *)(self->tm));
        }
    }
    return ((TCBManajer *)(self->tm));
}

/* completo: 0 TODO */
void GlobalWork_setTCBM(GlobalWork *self, void * tCBManajer) {
    if (J2C_isinst((const void *)(tCBManajer), (int32_t)(TCBMan_2_CLSID))) {
        {
        (self->tm = ((TCBMan_2 *)(tCBManajer)));
        }
    } else if (J2C_isinst((const void *)(tCBManajer), (int32_t)(TCBManajer_CLSID))) {
        {
        (self->tm = ((TCBManajer *)(tCBManajer)));
        }
    }
}

