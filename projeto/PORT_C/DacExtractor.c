/* j2c v4: DacExtractor */
#include "j2c_all.h"

ActNode * * DacExtractor_nodes;
bool DacExtractor_legacyExpanded;
bool DacExtractor_trailerExpanded;
void DacExtractor___init(DacExtractor *self) {
    if (!self) return;
}

DacExtractor *DacExtractor_new(void) {
    DacExtractor *self = (DacExtractor *)J2C_OBJECT_CALLOC(1, sizeof(DacExtractor));
    if (!self) return NULL;
    self->__cls = DacExtractor_CLSID;
    DacExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * DacExtractor_readAllBytes(File * file) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * fis = FileInputStream_new(file);
            int8_t * buffer = J2C_NEWARR(int8_t, ((int32_t)(File_length(file))));
            int32_t volatile total = 0;
            while ((total < J2C_ALEN(buffer))) {
                {
                int32_t n = InputStream_readBuf(((InputStream *)(fis)), buffer, total, (J2C_ALEN(buffer) - total));
                if ((n < 0)) {
                    break;
                }
                (total += n);
                }
            }
            FileInputStream_close(fis);
            int8_t * j2c_return_2 = buffer;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
void DacExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir) {
    File * dumpFile = File_new2(outDir, J2C_concat(index, ".dac.txt"));
    DacExtractor_dumpDacBytes(src, dataPos, dataSize, dumpFile);
}

/* completo: 0 TODO */
void DacExtractor_dumpDacBytes(int8_t * src, int32_t offset, int32_t len, File * outputFile) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int8_t * local = J2C_NEWARR(int8_t, len);
    J2C_arraycopy(src, offset, local, 0, len, sizeof(*(local)));
    BufReader * reader = BufReader_new__0();
    BufReader_setBuffer(reader, local, 0, J2C_ALEN(local));
    FileOutputStream * os = FileOutputStream_new(outputFile);
    Printer * printer = Printer_new(os);
    DacExtractor_DacExtractor(reader, printer);
    FileOutputStream_close(os);
}

/* completo: 0 TODO */
void DacExtractor_dumpDac(File * inputDAC, File * outputFile) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * buffer = DacExtractor_readAllBytes(inputDAC);
            BufReader * reader = BufReader_new__0();
            BufReader_setBuffer(reader, buffer, 0, J2C_ALEN(buffer));
            OutputStream * os = FileOutputStream_new(outputFile);
            Printer * printer = Printer_new(os);
            DacExtractor_DacExtractor(reader, printer);
            OutputStream_close(os);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* parcial: 11 TODO */
const char * DacExtractor_fixedToPixels(int32_t v) {
    int64_t value = v;
    bool negative = value < 0;
    if (negative) value = -value;
    int64_t whole = value / 65536;
    int64_t remainder = value % 65536;
    J2CSB * out = J2CSB_new();
    if (negative) J2CSB_append(out, "-");
    J2CSB_appendI(out, whole);
    if (remainder != 0) {
        int64_t fraction = remainder * 152587890625LL;
        char digits[17];
        snprintf(digits, sizeof(digits), "%016lld", (long long)fraction);
        int32_t end = 16;
        while (end > 0 && digits[end - 1] == '0') end--;
        digits[end] = 0;
        J2CSB_appendC(out, '.');
        J2CSB_append(out, digits);
    }
    return J2C_strkeep(J2CSB_str(out));
}

/* completo: 0 TODO */
void DacExtractor_DacExtractor(BufReader * reader, Printer * printer) {
    {
    int8_t * tb = reader->buf;
    int32_t te = reader->count;
    (DacExtractor_trailerExpanded = (((((((tb != NULL) && (te >= 4)) && (te <= J2C_ALEN(tb))) && (tb[(te - 4)] == 't')) && (tb[(te - 3)] == 'f')) && (tb[(te - 2)] == 'm')) && (tb[(te - 1)] == 2)));
    }
    BufReader_seek(reader, 2LL);
    int32_t count = BufReader_readShortLE(reader);
    int16_t tableOffset = BufReader_readShortLE(reader);
    int16_t dataOffset = BufReader_readShortLE(reader);
    Printer_writelnf(printer, "DAC_ACT_ {");
    Printer_indent(printer, 3);
    (DacExtractor_nodes = J2C_NEWARR(ActNode *, count));
    for (int32_t idx = 0; (idx < count); (idx++)) {
        {
        (DacExtractor_nodes[idx] = ActNode_new());
        ActNode * node = DacExtractor_nodes[idx];
        BufReader_seek(reader, ((idx * 2) + tableOffset));
        int16_t entryPtr = BufReader_readShortLE(reader);
        Vars * v = printer->vars;
        (v->pos = 0);
        Vars_addInt(v, idx);
        Printer_writelnf(printer, "$ANO_%d: {");
        Printer_indent(printer, 3);
        if ((entryPtr != (-1))) {
            {
            BufReader_seek(reader, ((entryPtr << 2) + dataOffset));
            int32_t pflags = BufReader_readUnsignedByte(reader);
            (node->mptCount = BufReader_readUnsignedByte(reader));
            if (((pflags & 4) != 0)) {
                {
                (node->priority = BufReader_readSByte(reader));
                Vars * v2 = printer->vars;
                (v2->pos = 0);
                Vars_addInt(v2, node->priority);
                Printer_writef(printer, "$PRIO: %d, ");
                }
            } else {
                {
                (node->priority = 0);
                }
            }
            int32_t filePointer = ((int32_t)(BufReader_getFilePointer(reader)));
            if (((pflags & 2) != 0)) {
                {
                (node->linkCount = BufReader_readUnsignedByte(reader));
                if (((pflags & 4) != 0)) {
                    {
                    Printer_println__0(printer);
                    }
                }
                Printer_writelnf(printer, "$LNKS:{");
                Printer_indent(printer, 3);
                (filePointer = ((int32_t)(BufReader_getFilePointer(reader))));
                for (int32_t l = 0; (l < node->linkCount); (l++)) {
                    {
                    BufReader_seek(reader, filePointer);
                    int16_t bx = BufReader_readShortLE(reader);
                    int16_t by = BufReader_readShortLE(reader);
                    (node->linkFlags[l] = BufReader_readShortLE(reader));
                    const char * linkSpawnPos = ((((node->linkFlags[l] >> 12) & 1) != 0) ? "YES" : "NOT");
                    const char * linkXY = ((((node->linkFlags[l] >> 14) & 1) != 0) ? "YES" : "NOT");
                    const char * linkMpt = ((((node->linkFlags[l] >> 15) & 1) != 0) ? "YES" : "NOT");
                    Vars * v3 = printer->vars;
                    (v3->pos = 0);
                    Vars_addInt(Vars_add(Vars_add(Vars_add(Vars_addInt(Vars_addInt(Vars_addInt(v3, l), bx), by), linkSpawnPos), linkXY), linkMpt), (node->linkFlags[l] & 4095));
                    Printer_writelnf(printer, "$LINK_%d: {$BX: %d, $BY: %d, $SYNC{SPAWN_POS: %s, XY: %s, MPT: %s}, $ANO: %d},");
                    (filePointer = ((int32_t)(BufReader_getFilePointer(reader))));
                    }
                }
                Printer_indent(printer, (-3));
                Printer_println__1(printer, "}, ");
                }
            } else if (((pflags & 4) != 0)) {
                {
                Printer_println__0(printer);
                }
            }
            (node->mptBase = filePointer);
            BufReader_seek(reader, node->mptBase);
            (node->subPoints = J2C_NEWARR(ActNode *, node->mptCount));
            if ((node->mptCount > 0)) {
                {
                Printer_writelnf(printer, "$MPTS:{ ");
                Printer_indent(printer, 3);
                int32_t mptIndex = 0;
                while ((mptIndex < node->mptCount)) {
                    {
                    (node->subPoints[mptIndex] = ActNode_new());
                    ActNode * mpt = node->subPoints[mptIndex];
                    BufReader_seek(reader, (node->mptBase + (mptIndex * 2)));
                    BufReader_seek(reader, ((BufReader_readShortLE(reader) + node->mptBase) + (node->mptCount * 2)));
                    int8_t flagsByte = BufReader_readSByte(reader);
                    Vars * v4 = printer->vars;
                    (v4->pos = 0);
                    Vars_addInt(v4, mptIndex);
                    Printer_writelnf(printer, "$MPT_%d:{");
                    Printer_indent(printer, 3);
                    if (((flagsByte & 32) != 0)) {
                        {
                        int32_t tFirst = BufReader_readUnsignedByte(reader);
                        if ((DacExtractor_trailerExpanded && (tFirst == 0xFF))) {
                            {
                            (mpt->time = (BufReader_readUnsignedByte(reader) | (BufReader_readUnsignedByte(reader) << 8)));
                            }
                        } else if (((!DacExtractor_legacyExpanded) || ((tFirst & 0x80) == 0))) {
                            {
                            (mpt->time = tFirst);
                            }
                        } else {
                            {
                            int32_t tHigh = BufReader_readUnsignedByte(reader);
                            (mpt->time = (((tHigh & 0x7F) << 7) | (tFirst & 0x7F)));
                            }
                        }
                        Vars * v5 = printer->vars;
                        (v5->pos = 0);
                        Vars_addInt(v5, mpt->time);
                        Printer_writef(printer, "$TIME: %d, ");
                        (mpt->timeBackup = mpt->time);
                        }
                    } else {
                        {
                        (mpt->time = 0);
                        (mpt->timeBackup = 0);
                        }
                    }
                    (mpt->img = BufReader_readShortLE(reader));
                    Vars * v6 = printer->vars;
                    (v6->pos = 0);
                    Vars_addInt(v6, mpt->img);
                    Printer_writef(printer, "$IMG: %d, ");
                    if (((flagsByte & 1) != 0)) {
                        {
                        (mpt->midX = BufReader_readShortLE(reader));
                        (mpt->midY = BufReader_readShortLE(reader));
                        Vars * v7 = printer->vars;
                        (v7->pos = 0);
                        Vars_addInt(Vars_addInt(v7, mpt->midX), mpt->midY);
                        Printer_writef(printer, "$MID:[%d, %d], ");
                        }
                    } else {
                        {
                        (mpt->midX = 0);
                        (mpt->midY = 0);
                        }
                    }
                    (mpt->flags &= 40960);
                    if (((flagsByte & 2) != 0)) {
                        {
                        (mpt->flags = BufReader_readShortLE(reader));
                        Vars * v8 = printer->vars;
                        (v8->pos = 0);
                        Vars_addInt(v8, mpt->flags);
                        Printer_writef(printer, "$WACTFLAG: %d, ");
                        }
                    }
                    (mpt->se = (-1));
                    if (((flagsByte & 8) != 0)) {
                        {
                        int32_t seFirst = BufReader_readUnsignedByte(reader);
                        int32_t seVal;
                        if ((DacExtractor_trailerExpanded && (seFirst == 0xFF))) {
                            {
                            (seVal = (BufReader_readUnsignedByte(reader) | (BufReader_readUnsignedByte(reader) << 8)));
                            }
                        } else if (((!DacExtractor_legacyExpanded) || ((seFirst & 0x80) == 0))) {
                            {
                            (seVal = seFirst);
                            }
                        } else {
                            {
                            int32_t seHigh = BufReader_readUnsignedByte(reader);
                            (seVal = (((seHigh & 0x7F) << 7) | (seFirst & 0x7F)));
                            }
                        }
                        Vars * v9 = printer->vars;
                        (v9->pos = 0);
                        Vars_addInt(v9, seVal);
                        Printer_writef(printer, "$SE: %d, ");
                        if (((80 <= seVal) && (seVal <= 1000))) {
                            (mpt->se = seVal);
                        }
                        }
                    }
                    if (((mpt->flags & 64) == 0)) {
                        {
                        (mpt->speedX = 0);
                        (mpt->speedY = 0);
                        }
                    }
                    (mpt->accelX = 0);
                    (mpt->accelY = 0);
                    if (((flagsByte & 4) != 0)) {
                        {
                        Printer_println__0(printer);
                        int8_t mvFlags = BufReader_readSByte(reader);
                        Printer_writef(printer, "$MOVE:{");
                        if (((mvFlags & 1) != 0)) {
                            {
                            (mpt->speedX = BufReader_readIntLE(reader));
                            Vars * v10 = printer->vars;
                            (v10->pos = 0);
                            Vars_add(v10, DacExtractor_fixedToPixels(mpt->speedX));
                            Printer_writef(printer, "$XSPEED: %s, ");
                            }
                        }
                        if (((mvFlags & 2) != 0)) {
                            {
                            (mpt->speedY = BufReader_readIntLE(reader));
                            Vars * v11 = printer->vars;
                            (v11->pos = 0);
                            Vars_add(v11, DacExtractor_fixedToPixels(mpt->speedY));
                            Printer_writef(printer, "$YSPEED: %s, ");
                            }
                        }
                        if (((mvFlags & 4) != 0)) {
                            {
                            (mpt->accelX = BufReader_readIntLE(reader));
                            Vars * v12 = printer->vars;
                            (v12->pos = 0);
                            Vars_add(v12, DacExtractor_fixedToPixels(mpt->accelX));
                            Printer_writef(printer, "$XACCEL: %s, ");
                            }
                        } else {
                            {
                            (mpt->accelX = 0);
                            }
                        }
                        if (((mvFlags & 8) != 0)) {
                            {
                            (mpt->accelY = BufReader_readIntLE(reader));
                            Vars * v13 = printer->vars;
                            (v13->pos = 0);
                            Vars_add(v13, DacExtractor_fixedToPixels(mpt->accelY));
                            Printer_writef(printer, "$YACCEL: %s, ");
                            }
                        } else {
                            {
                            (mpt->accelY = 0);
                            }
                        }
                        Printer_println__1(printer, "}, ");
                        }
                    }
                    if (((flagsByte & 16) != 0)) {
                        {
                        if (((flagsByte & 4) == 0)) {
                            Printer_println__0(printer);
                        }
                        (mpt->hitCount = BufReader_readUnsignedByte(reader));
                        Printer_writelnf(printer, "$HITS:{");
                        Printer_indent(printer, 3);
                        for (int32_t h = 0; (h < mpt->hitCount); (h++)) {
                            {
                            int8_t flagByte = BufReader_readSByte(reader);
                            int32_t baseIdx = (h * 5);
                            (mpt->hits[(baseIdx + 0)] = (flagByte & Byte_MAX_VALUE));
                            if (((flagByte & 128) != 0)) {
                                {
                                (mpt->hits[(baseIdx + 1)] = BufReader_readShortLE(reader));
                                (mpt->hits[(baseIdx + 2)] = BufReader_readShortLE(reader));
                                (mpt->hits[(baseIdx + 3)] = BufReader_readShortLE(reader));
                                (mpt->hits[(baseIdx + 4)] = BufReader_readShortLE(reader));
                                }
                            } else {
                                {
                                (mpt->hits[(baseIdx + 1)] = BufReader_readSByte(reader));
                                (mpt->hits[(baseIdx + 2)] = BufReader_readSByte(reader));
                                (mpt->hits[(baseIdx + 3)] = BufReader_readUnsignedByte(reader));
                                (mpt->hits[(baseIdx + 4)] = BufReader_readUnsignedByte(reader));
                                }
                            }
                            Vars * v14 = printer->vars;
                            (v14->pos = 0);
                            Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(v14, h), (flagByte & Byte_MAX_VALUE)), mpt->hits[(baseIdx + 1)]), mpt->hits[(baseIdx + 2)]), mpt->hits[(baseIdx + 3)]), mpt->hits[(baseIdx + 4)]);
                            Printer_writelnf(printer, "$HT_%d:{$FLAG: %d, $COORDS: [%d,%d,%d,%d]}, ");
                            }
                        }
                        Printer_indent(printer, (-3));
                        Printer_println__1(printer, "},");
                        }
                    } else {
                        {
                        (mpt->hitCount = 0);
                        }
                    }
                    if (((flagsByte & 64) != 0)) {
                        {
                        (mpt->optFlag = BufReader_readShortLE(reader));
                        if (ExtrasExtractor_isExtrasFlag(mpt->optFlag)) {
                            {
                            ExtrasExtractor_extractAndPrint(reader, printer);
                            (mpt->optData[0] = (mpt->optData[1] = (mpt->optData[2] = (mpt->optData[3] = 0))));
                            }
                        } else {
                            {
                            for (int32_t k = 0; (k < 4); (k++)) {
                                {
                                (mpt->optData[k] = BufReader_readUnsignedByte(reader));
                                }
                            }
                            Vars * v15 = printer->vars;
                            (v15->pos = 0);
                            Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(v15, mpt->optFlag), mpt->optData[0]), mpt->optData[1]), mpt->optData[2]), mpt->optData[3]);
                            if (Printer_hasPendingLine(printer)) {
                                {
                                Printer_println__0(printer);
                                }
                            }
                            Printer_writef(printer, "$OPT:{$FLAG: %d, $DATA: B[%d,%d,%d,%d]}, ");
                            Printer_println__0(printer);
                            }
                        }
                        }
                    } else {
                        {
                        (mpt->optFlag = 0);
                        (mpt->optData[0] = (mpt->optData[1] = (mpt->optData[2] = (mpt->optData[3] = 0))));
                        }
                    }
                    if (((flagsByte & 128) != 0)) {
                        {
                        (mpt->rot = BufReader_readShortLE(reader));
                        (mpt->alpha = BufReader_readShortLE(reader));
                        (mpt->xzoom = BufReader_readShortLE(reader));
                        (mpt->yzoom = BufReader_readShortLE(reader));
                        Vars * v16 = printer->vars;
                        (v16->pos = 0);
                        Vars_addInt(Vars_addInt(Vars_addInt(Vars_addInt(v16, mpt->rot), mpt->alpha), mpt->xzoom), mpt->yzoom);
                        if ((J2CSB_len(printer->buf) > 0)) {
                            {
                            Printer_println__0(printer);
                            }
                        }
                        Printer_writef(printer, "$RAZ:{$ROT: %d, $ALPHA: %d, $XZOOM: %d, $YZOOM: %d}, ");
                        Printer_println__0(printer);
                        (mpt->flags |= 2048);
                        if ((mpt->alpha != 0)) {
                            {
                            int32_t top = (mpt->alpha >> 8);
                            (mpt->alpha = (255 - (mpt->alpha & 255)));
                            if ((top != 0)) {
                                {
                                if ((top == 1)) {
                                    (mpt->flags |= 512);
                                } else {
                                    (mpt->flags |= 1024);
                                }
                                }
                            }
                            }
                        } else {
                            {
                            (mpt->alpha = 255);
                            }
                        }
                        }
                    } else {
                        {
                        (mpt->alpha = 255);
                        (mpt->rot = 0);
                        (mpt->xzoom = 100);
                        (mpt->yzoom = 100);
                        }
                    }
                    if (((flagsByte & 20) == 0)) {
                        {
                        Printer_println__0(printer);
                        }
                    }
                    Printer_indent(printer, (-3));
                    Printer_writelnf(printer, "}, ");
                    (mptIndex++);
                    }
                }
                Printer_indent(printer, (-3));
                Printer_println__1(printer, "},");
                }
            } else if (((pflags & 6) == 0)) {
                {
                Printer_println__1(printer, "$MPTS:{ },");
                }
            }
            }
        }
        Printer_indent(printer, (-3));
        Printer_println__1(printer, "},");
        }
    }
    Printer_indent(printer, (-3));
    Printer_println__1(printer, "}");
}

void DacExtractor__clinit(void) {
    DacExtractor_nodes = J2C_NEWARR(ActNode *, 0);
    DacExtractor_legacyExpanded = false;
    DacExtractor_trailerExpanded = false;
}

