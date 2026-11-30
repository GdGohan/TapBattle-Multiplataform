/* j2c v4: DatExtractor */
#include "j2c_all.h"

void DatExtractor___init(DatExtractor *self) {
    if (!self) return;
}

DatExtractor *DatExtractor_new(void) {
    DatExtractor *self = (DatExtractor *)J2C_OBJECT_CALLOC(1, sizeof(DatExtractor));
    if (!self) return NULL;
    self->__cls = DatExtractor_CLSID;
    DatExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void DatExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    File * base = File_new2(outDir, J2C_concat(index, ".dat"));
    DatExtractor_dumpLogic(data, File_new(J2C_concat(File_getAbsolutePath(base), ".txt")));
    DatExtractor_dumpHex(data, File_new(J2C_concat(File_getAbsolutePath(base), ".hex.txt")));
    DatExtractor_dumpStrings(data, File_new(J2C_concat(File_getAbsolutePath(base), ".strings.txt")));
}

/* completo: 0 TODO */
void DatExtractor_saveRaw(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(out);
        OutputStream_writeArray(((OutputStream *)(fos)), data);
        FileOutputStream_close(fos);
    }
}

/* parcial: 7 TODO */
void DatExtractor_dumpLogic(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * w = J2C_TODO("new de classe externa", "PrintWriter");
        j2c_virt_println_1((void *)(w), "DAT_DUMP");
        j2c_virt_println_1((void *)(w), J2C_concat("size = ", Str_valueOfI((int32_t)(J2C_ALEN(data)))));
        j2c_virt_println_0((void *)(w));
        j2c_virt_println_1((void *)(w), "---- U16 ----");
        for (int32_t i = 0; ((i + 1) < J2C_ALEN(data)); (i += 2)) {
            {
            int32_t v = ((data[i] & 0xFF) | ((data[(i + 1)] & 0xFF) << 8));
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            }
        }
        j2c_virt_println_0((void *)(w));
        j2c_virt_println_1((void *)(w), "---- U32 ----");
        for (int32_t i = 0; ((i + 3) < J2C_ALEN(data)); (i += 4)) {
            {
            int32_t v = ((((data[i] & 0xFF) | ((data[(i + 1)] & 0xFF) << 8)) | ((data[(i + 2)] & 0xFF) << 16)) | ((data[(i + 3)] & 0xFF) << 24));
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            }
        }
        J2C_TODO("close de recurso sem stub", "PrintWriter");
    }
}

/* parcial: 11 TODO */
void DatExtractor_dumpStrings(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * w = J2C_TODO("new de classe externa", "PrintWriter");
        j2c_virt_println_1((void *)(w), "---- UTF-16LE STRINGS ----");
        for (int32_t i = 0; ((i + 1) < J2C_ALEN(data)); (i += 2)) {
            {
            int32_t len = 0;
            while ((((i + len) + 1) < J2C_ALEN(data))) {
                {
                if (((data[(i + len)] == 0) && (data[((i + len) + 1)] == 0))) {
                    break;
                }
                (len += 2);
                }
            }
            if ((len >= 6)) {
                {
                const char * s = Str_fromBytesRange(data, i, len);
                if (DatExtractor_isSane(s)) {
                    {
                    J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
                    }
                }
                }
            }
            (i += len);
            }
        }
        j2c_virt_println_0((void *)(w));
        j2c_virt_println_1((void *)(w), "---- ASCII STRINGS ----");
        int32_t start = (-1);
        for (int32_t i = 0; (i < J2C_ALEN(data)); (i++)) {
            {
            int32_t c = (data[i] & 0xFF);
            if (((c >= 0x20) && (c <= 0x7E))) {
                {
                if ((start < 0)) {
                    (start = i);
                }
                }
            } else {
                {
                if (((start >= 0) && ((i - start) >= 4))) {
                    {
                    const char * s = Str_fromBytesRange(data, start, (i - start));
                    J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
                    }
                }
                (start = (-1));
                }
            }
            }
        }
        J2C_TODO("close de recurso sem stub", "PrintWriter");
    }
}

/* completo: 0 TODO */
bool DatExtractor_isSane(const char * s) {
    { uint16_t *j2c_arrNone = Str_toCharArray(s);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(j2c_arrNone); j2c_iNone++) {
        uint16_t c = (uint16_t)j2c_arrNone[j2c_iNone];
        {
        if (((c < 0x20) && (c != '\t'))) {
            return false;
        }
        }
    } }
    return true;
}

/* parcial: 10 TODO */
void DatExtractor_dumpHex(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * w = J2C_TODO("new de classe externa", "PrintWriter");
        for (int32_t i = 0; (i < J2C_ALEN(data)); (i += 16)) {
            {
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            for (int32_t j = 0; (j < 16); (j++)) {
                {
                if (((i + j) < J2C_ALEN(data))) {
                    J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
                } else {
                    J2C_TODO("metodo de objeto externo", "PrintWriter.print");
                }
                }
            }
            J2C_TODO("metodo de objeto externo", "PrintWriter.print");
            for (int32_t j = 0; ((j < 16) && ((i + j) < J2C_ALEN(data))); (j++)) {
                {
                int32_t c = (data[(i + j)] & 0xFF);
                J2C_TODO("metodo de objeto externo", "PrintWriter.print");
                }
            }
            j2c_virt_println_0((void *)(w));
            }
        }
        J2C_TODO("close de recurso sem stub", "PrintWriter");
    }
}

