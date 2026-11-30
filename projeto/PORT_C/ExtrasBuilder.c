/* j2c v4: ExtrasBuilder */
#include "j2c_all.h"

int32_t ExtrasBuilder_FUNC_PLAY_VIDEO;
int32_t ExtrasBuilder_FUNC_ANIM_TEX;
int32_t ExtrasBuilder_FUNC_REAL_OPT;
int32_t ExtrasBuilder_FLAG_FIXO;
int32_t ExtrasBuilder_FLAG_FULLSCREEN;
int32_t ExtrasBuilder_FLAG_STOP;
int32_t ExtrasBuilder_FLAG_HAS_STOP_POINT;
int32_t ExtrasBuilder_FLAG_MUTE_BGM;
int32_t ExtrasBuilder_FLAG_MUTE_SE;
int32_t ExtrasBuilder_FLAG_MUTE_VIDEO;
int32_t ExtrasBuilder_FLAG_HAS_NEW_BGM;
int32_t ExtrasBuilder_FLAG_END_ANO;
void ExtrasBuilder___init(ExtrasBuilder *self) {
    if (!self) return;
}

ExtrasBuilder *ExtrasBuilder_new(void) {
    ExtrasBuilder *self = (ExtrasBuilder *)J2C_OBJECT_CALLOC(1, sizeof(ExtrasBuilder));
    if (!self) return NULL;
    self->__cls = ExtrasBuilder_CLSID;
    ExtrasBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
bool ExtrasBuilder_hasExtras(MptInstance * mpt) {
    return (!(J2CList_size(ExtrasParser_getFunctionsFor(mpt)) == 0));
}

/* completo: 0 TODO */
void ExtrasBuilder_write(ByteSink * w, MptInstance * mpt) {
    j2c_virt_writeShortLE_1((void *)(w), 225);
    J2CList * extras = ExtrasParser_getFunctionsFor(mpt);
    bool needsRealOpt = mpt->opt->used;
    int32_t funcCount = (J2CList_size(extras) + (needsRealOpt ? 1 : 0));
    j2c_virt_writeByte_1((void *)(w), funcCount);
    if (needsRealOpt) {
        {
        j2c_virt_writeByte_1((void *)(w), ExtrasBuilder_FUNC_REAL_OPT);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(extras); j2c_iNone++) {
        ExtraFunction * f = (ExtraFunction *)J2CList_get(extras, j2c_iNone);
        {
        j2c_virt_writeByte_1((void *)(w), j2c_virt_code_0((void *)(f)));
        }
    }
    if (needsRealOpt) {
        {
        j2c_virt_writeShortLE_1((void *)(w), mpt->opt->flag);
        j2c_virt_writeByte_1((void *)(w), mpt->opt->data[0]);
        j2c_virt_writeByte_1((void *)(w), mpt->opt->data[1]);
        j2c_virt_writeByte_1((void *)(w), mpt->opt->data[2]);
        j2c_virt_writeByte_1((void *)(w), mpt->opt->data[3]);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(extras); j2c_iNone++) {
        ExtraFunction * f = (ExtraFunction *)J2CList_get(extras, j2c_iNone);
        {
        ExtrasBuilder_writeFunctionPayload(w, f);
        }
    }
}

/* completo: 0 TODO */
void ExtrasBuilder_writeFunctionPayload(ByteSink * w, ExtraFunction * f) {
    if (J2C_isinst((const void *)(f), (int32_t)(ExtrasParser_CLSID))) {
        {
        VidFunction * vid = ((VidFunction *)(f));
        int32_t finalFlags = 0;
        if (vid->fixo) {
            (finalFlags |= ExtrasBuilder_FLAG_FIXO);
        }
        if (vid->fullscreen) {
            (finalFlags |= ExtrasBuilder_FLAG_FULLSCREEN);
        }
        if (vid->stopEnabled) {
            (finalFlags |= ExtrasBuilder_FLAG_STOP);
        }
        if ((vid->stopEnabled && vid->hasStopPoint)) {
            (finalFlags |= ExtrasBuilder_FLAG_HAS_STOP_POINT);
        }
        if (vid->muteBgm) {
            (finalFlags |= ExtrasBuilder_FLAG_MUTE_BGM);
        }
        if (vid->muteSe) {
            (finalFlags |= ExtrasBuilder_FLAG_MUTE_SE);
        }
        if (vid->muteVideo) {
            (finalFlags |= ExtrasBuilder_FLAG_MUTE_VIDEO);
        }
        if (vid->hasNewBgm) {
            (finalFlags |= ExtrasBuilder_FLAG_HAS_NEW_BGM);
        }
        if (vid->endAno) {
            (finalFlags |= ExtrasBuilder_FLAG_END_ANO);
        }
        j2c_virt_writeShortLE_1((void *)(w), vid->skip);
        j2c_virt_writeShortLE_1((void *)(w), finalFlags);
        j2c_virt_writeShortLE_1((void *)(w), vid->width);
        j2c_virt_writeShortLE_1((void *)(w), vid->height);
        if ((vid->stopEnabled && vid->hasStopPoint)) {
            {
            j2c_virt_writeShortLE_1((void *)(w), vid->stopAno);
            j2c_virt_writeByte_1((void *)(w), vid->stopMpt);
            }
        }
        if (vid->hasNewBgm) {
            {
            j2c_virt_writeByte_1((void *)(w), vid->newBgmId);
            }
        }
        }
    } else if (J2C_isinst((const void *)(f), (int32_t)(ExtrasParser_CLSID))) {
        {
        GifFunction * gif = ((GifFunction *)(f));
        j2c_virt_writeShortLE_1((void *)(w), gif->gifIndex);
        }
    }
}

void ExtrasBuilder__clinit(void) {
    ExtrasBuilder_FUNC_PLAY_VIDEO = 60;
    ExtrasBuilder_FUNC_ANIM_TEX = 61;
    ExtrasBuilder_FUNC_REAL_OPT = 250;
    ExtrasBuilder_FLAG_FIXO = 1;
    ExtrasBuilder_FLAG_FULLSCREEN = 8;
    ExtrasBuilder_FLAG_STOP = 16;
    ExtrasBuilder_FLAG_HAS_STOP_POINT = 32;
    ExtrasBuilder_FLAG_MUTE_BGM = 64;
    ExtrasBuilder_FLAG_MUTE_SE = 128;
    ExtrasBuilder_FLAG_MUTE_VIDEO = 256;
    ExtrasBuilder_FLAG_HAS_NEW_BGM = 512;
    ExtrasBuilder_FLAG_END_ANO = 1024;
}

