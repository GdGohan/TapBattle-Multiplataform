/* j2c v4: ExtrasExtractor */
#include "j2c_all.h"

int32_t ExtrasExtractor_FUNC_PLAY_VIDEO;
int32_t ExtrasExtractor_FUNC_ANIM_TEX;
int32_t ExtrasExtractor_FUNC_REAL_OPT;
int32_t ExtrasExtractor_FLAG_FIXO;
int32_t ExtrasExtractor_FLAG_FULLSCREEN;
int32_t ExtrasExtractor_FLAG_STOP;
int32_t ExtrasExtractor_FLAG_HAS_STOP_POINT;
int32_t ExtrasExtractor_FLAG_MUTE_BGM;
int32_t ExtrasExtractor_FLAG_MUTE_SE;
int32_t ExtrasExtractor_FLAG_MUTE_VIDEO;
int32_t ExtrasExtractor_FLAG_HAS_NEW_BGM;
int32_t ExtrasExtractor_FLAG_END_ANO;
void ExtrasExtractor___init(ExtrasExtractor *self) {
    if (!self) return;
}

ExtrasExtractor *ExtrasExtractor_new(void) {
    ExtrasExtractor *self = (ExtrasExtractor *)J2C_OBJECT_CALLOC(1, sizeof(ExtrasExtractor));
    if (!self) return NULL;
    self->__cls = ExtrasExtractor_CLSID;
    ExtrasExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
bool ExtrasExtractor_isExtrasFlag(int32_t optFlag) {
    return (optFlag == 225);
}

/* completo: 0 TODO */
void ExtrasExtractor_extractAndPrint(BufReader * reader, Printer * printer) {
    int32_t funcCount = BufReader_readUnsignedByte(reader);
    int32_t * funcCodes = J2C_NEWARR(int32_t, funcCount);
    for (int32_t i = 0; (i < funcCount); (i++)) {
        {
        (funcCodes[i] = BufReader_readUnsignedByte(reader));
        }
    }
    for (int32_t i = 0; (i < funcCount); (i++)) {
        {
        ExtrasExtractor_printFunctionPayload(reader, printer, funcCodes[i]);
        }
    }
}

/* completo: 0 TODO */
void ExtrasExtractor_printFunctionPayload(BufReader * reader, Printer * printer, int32_t funcCode) {
    switch (funcCode) {
    case 250:
        {
        int32_t optFlag = BufReader_readShortLE(reader);
        int32_t d0 = BufReader_readUnsignedByte(reader);
        int32_t d1 = BufReader_readUnsignedByte(reader);
        int32_t d2 = BufReader_readUnsignedByte(reader);
        int32_t d3 = BufReader_readUnsignedByte(reader);
        Vars * v = printer->vars;
        (v->pos = 0);
        Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(v, optFlag), d0), d1), d2), d3);
        if (Printer_hasPendingLine(printer)) {
            {
            Printer_println__0(printer);
            }
        }
        Printer_writef(printer, "$OPT:{$FLAG: %d, $DATA: B[%d,%d,%d,%d]}, ");
        Printer_println__0(printer);
        break;
        }
    case 60:
        {
        int32_t skip = BufReader_readShortLE(reader);
        int32_t flags = BufReader_readShortLE(reader);
        int32_t w = BufReader_readShortLE(reader);
        int32_t h = BufReader_readShortLE(reader);
        bool stopEnabled = ((flags & ExtrasExtractor_FLAG_STOP) != 0);
        bool hasStopPoint = ((flags & ExtrasExtractor_FLAG_HAS_STOP_POINT) != 0);
        int32_t stopAno = 0;
        int32_t stopMpt = 0;
        if (hasStopPoint) {
            {
            (stopAno = BufReader_readShortLE(reader));
            (stopMpt = BufReader_readUnsignedByte(reader));
            }
        }
        bool hasNewBgm = ((flags & ExtrasExtractor_FLAG_HAS_NEW_BGM) != 0);
        int32_t newBgmId = 0;
        if (hasNewBgm) {
            {
            (newBgmId = BufReader_readUnsignedByte(reader));
            }
        }
        bool muteBgm = ((flags & ExtrasExtractor_FLAG_MUTE_BGM) != 0);
        bool muteSe = ((flags & ExtrasExtractor_FLAG_MUTE_SE) != 0);
        bool muteVideo = ((flags & ExtrasExtractor_FLAG_MUTE_VIDEO) != 0);
        bool endAno = ((flags & ExtrasExtractor_FLAG_END_ANO) != 0);
        bool fullscreen = ((flags & ExtrasExtractor_FLAG_FULLSCREEN) != 0);
        bool fixo = ((flags & ExtrasExtractor_FLAG_FIXO) != 0);
        if (Printer_hasPendingLine(printer)) {
            {
            Printer_println__0(printer);
            }
        }
        Vars * v = printer->vars;
        (v->pos = 0);
        Vars_addInt(Vars_addInt(Vars_addInt(v, skip), w), h);
        Printer_writef(printer, "$VID:{ $SKIP: %d, $W: %d, $H: %d, ");
        (v->pos = 0);
        Vars_add(Vars_add(v, (fixo ? "yes" : "not")), (fullscreen ? "yes" : "not"));
        Printer_writef(printer, "$FIXO: %s, $FULLSCREEN: %s, ");
        (v->pos = 0);
        Vars_add(Vars_add(Vars_add(Vars_add(v, (muteBgm ? "yes" : "not")), (muteSe ? "yes" : "not")), (muteVideo ? "yes" : "not")), (endAno ? "yes" : "not"));
        Printer_writef(printer, "$MUTE_BGM: %s, $MUTE_SE: %s, $MUTE_VIDEO: %s, $END_ANO: %s, ");
        if (hasNewBgm) {
            {
            (v->pos = 0);
            Vars_addInt(v, newBgmId);
            Printer_writef(printer, "$NEW_BGM: %d, ");
            }
        } else {
            {
            Printer_writef(printer, "$NEW_BGM: not, ");
            }
        }
        if (stopEnabled) {
            {
            if (hasStopPoint) {
                {
                (v->pos = 0);
                Vars_addInt(Vars_addInt(v, stopAno), stopMpt);
                Printer_writef(printer, "$STOP:{ yes, $ANO: %d, $MPT: %d } ");
                }
            } else {
                {
                Printer_writef(printer, "$STOP:{ yes, $ANO: not, $MPT: 0 } ");
                }
            }
            }
        } else {
            {
            Printer_writef(printer, "$STOP:{ not } ");
            }
        }
        Printer_writef(printer, "}, ");
        Printer_println__0(printer);
        break;
        }
    case 61:
        {
        int32_t gifIndex = BufReader_readShortLE(reader);
        if (Printer_hasPendingLine(printer)) {
            {
            Printer_println__0(printer);
            }
        }
        Vars * v = printer->vars;
        (v->pos = 0);
        Vars_addInt(v, gifIndex);
        Printer_writef(printer, "$GIF:{ $ID: %d }, ");
        Printer_println__0(printer);
        break;
        }
    default:
        break;
    }
}

void ExtrasExtractor__clinit(void) {
    ExtrasExtractor_FUNC_PLAY_VIDEO = 60;
    ExtrasExtractor_FUNC_ANIM_TEX = 61;
    ExtrasExtractor_FUNC_REAL_OPT = 250;
    ExtrasExtractor_FLAG_FIXO = 1;
    ExtrasExtractor_FLAG_FULLSCREEN = 8;
    ExtrasExtractor_FLAG_STOP = 16;
    ExtrasExtractor_FLAG_HAS_STOP_POINT = 32;
    ExtrasExtractor_FLAG_MUTE_BGM = 64;
    ExtrasExtractor_FLAG_MUTE_SE = 128;
    ExtrasExtractor_FLAG_MUTE_VIDEO = 256;
    ExtrasExtractor_FLAG_HAS_NEW_BGM = 512;
    ExtrasExtractor_FLAG_END_ANO = 1024;
}

