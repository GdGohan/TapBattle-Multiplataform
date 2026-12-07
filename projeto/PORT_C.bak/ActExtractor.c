/* j2c v4: ActExtractor */
#include "j2c_all.h"

void ActExtractor___init(ActExtractor *self) {
    if (!self) return;
}

ActExtractor *ActExtractor_new(void) {
    ActExtractor *self = (ActExtractor *)J2C_OBJECT_CALLOC(1, sizeof(ActExtractor));
    if (!self) return NULL;
    self->__cls = ActExtractor_CLSID;
    ActExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void ActExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    File * base = File_new2(outDir, J2C_concat(index, ".act"));
    ActExtractor_dumpLogic(data, File_new(J2C_concat(File_getAbsolutePath(base), ".txt")));
    ActExtractor_dumpHex(data, File_new(J2C_concat(File_getAbsolutePath(base), ".hex.txt")));
}

/* completo: 0 TODO */
void ActExtractor_saveRaw(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(out);
        OutputStream_writeArray(((OutputStream *)(fos)), data);
        FileOutputStream_close(fos);
    }
}

/* parcial: 7 TODO */
void ActExtractor_dumpLogic(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * w = J2C_TODO("new de classe externa", "PrintWriter");
        j2c_virt_println_1((void *)(w), "ACT_DUMP");
        j2c_virt_println_1((void *)(w), J2C_concat("size = ", Str_valueOfI((int32_t)(J2C_ALEN(data)))));
        j2c_virt_println_0((void *)(w));
        int32_t countU16 = (J2C_ALEN(data) / 2);
        j2c_virt_println_1((void *)(w), "---- U16 VIEW ----");
        for (int32_t i = 0; (i < countU16); (i++)) {
            {
            int32_t off = (i * 2);
            int32_t v = ((data[off] & 0xFF) | ((data[(off + 1)] & 0xFF) << 8));
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            }
        }
        if ((J2C_ALEN(data) >= 4)) {
            {
            j2c_virt_println_0((void *)(w));
            j2c_virt_println_1((void *)(w), "---- U32 VIEW ----");
            int32_t countU32 = (J2C_ALEN(data) / 4);
            for (int32_t i = 0; (i < countU32); (i++)) {
                {
                int32_t off = (i * 4);
                int32_t v = ((((data[off] & 0xFF) | ((data[(off + 1)] & 0xFF) << 8)) | ((data[(off + 2)] & 0xFF) << 16)) | ((data[(off + 3)] & 0xFF) << 24));
                J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
                }
            }
            }
        }
        J2C_TODO("close de recurso sem stub", "PrintWriter");
    }
}

/* parcial: 10 TODO */
void ActExtractor_dumpHex(int8_t * data, File * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        PrintWriter * w = J2C_TODO("new de classe externa", "PrintWriter");
        int32_t cols = 16;
        for (int32_t i = 0; (i < J2C_ALEN(data)); (i += cols)) {
            {
            J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
            for (int32_t j = 0; (j < cols); (j++)) {
                {
                if (((i + j) < J2C_ALEN(data))) {
                    {
                    J2C_TODO("metodo de objeto externo", "PrintWriter.printf");
                    }
                } else {
                    {
                    J2C_TODO("metodo de objeto externo", "PrintWriter.print");
                    }
                }
                }
            }
            J2C_TODO("metodo de objeto externo", "PrintWriter.print");
            for (int32_t j = 0; ((j < cols) && ((i + j) < J2C_ALEN(data))); (j++)) {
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

