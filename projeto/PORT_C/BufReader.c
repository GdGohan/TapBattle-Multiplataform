/* j2c v4: BufReader */
#include "j2c_all.h"

void BufReader___init__0(BufReader *self) {
    if (!self) return;
    (self->markPos = 0);
    (self->scratch = J2C_NEWARR(int8_t, 8));
    (self->buf = NULL);
    (self->pos = 0);
    (self->count = 0);
}

BufReader *BufReader_new__0(void) {
    BufReader *self = (BufReader *)J2C_OBJECT_CALLOC(1, sizeof(BufReader));
    if (!self) return NULL;
    self->__cls = BufReader_CLSID;
    BufReader___init__0(self);
    return self;
}

void BufReader___init__1(BufReader *self, int8_t * data) {
    if (!self) return;
    (self->markPos = 0);
    (self->scratch = J2C_NEWARR(int8_t, 8));
    BufReader_setBuffer(self, data, 0, J2C_ALEN(data));
}

BufReader *BufReader_new__1(int8_t * data) {
    BufReader *self = (BufReader *)J2C_OBJECT_CALLOC(1, sizeof(BufReader));
    if (!self) return NULL;
    self->__cls = BufReader_CLSID;
    BufReader___init__1(self, data);
    return self;
}

/* completo: 0 TODO */
int32_t BufReader_readIntLE(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t b0 = BufReader_read__0(self);
            int32_t b1 = BufReader_read__0(self);
            int32_t b2 = BufReader_read__0(self);
            int32_t b3 = BufReader_read__0(self);
            if (((((b0 | b1) | b2) | b3) < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int32_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int32_t j2c_return_2 = (((b0 + (b1 << 8)) + (b2 << 16)) + (b3 << 24));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
const char * BufReader_readString(BufReader *self, int32_t len, const char * enc) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((len > (self->count - self->pos))) {
        (len = (self->count - self->pos));
    }
    const char * s = Str_fromBytesRange(self->buf, self->pos, len);
    (self->pos += len);
    return s;
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
void BufReader_setWindow(BufReader *self, BufReader * src, int32_t offset, int32_t length) {
    (self->buf = src->buf);
    (self->count = (J2C_minI((offset + length), (src->count - src->markPos)) + src->markPos));
    int32_t p = (src->markPos + offset);
    (self->pos = p);
    (self->markPos = p);
}

/* completo: 0 TODO */
int32_t BufReader_available(BufReader *self) {
    return (self->count - self->pos);
}

/* completo: 0 TODO */
int16_t BufReader_readShortLE(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t b0 = BufReader_read__0(self);
            int32_t b1 = BufReader_read__0(self);
            if (((b0 | b1) < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int16_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int16_t j2c_return_2 = ((int16_t)((b0 + (b1 << 8))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
void BufReader_setBuffer(BufReader *self, int8_t * data, int32_t ignored1, int32_t len) {
    (self->buf = data);
    (self->pos = 0);
    (self->markPos = 0);
    (self->count = J2C_minI((len + 0), J2C_ALEN(data)));
}

/* completo: 0 TODO */
void BufReader_close(BufReader *self) {
}

/* completo: 0 TODO */
int64_t BufReader_getFilePointer(BufReader *self) {
    return (self->pos - self->markPos);
}

/* completo: 0 TODO */
int64_t BufReader_length(BufReader *self) {
    return (self->count - self->markPos);
}

/* completo: 0 TODO */
void BufReader_mark(BufReader *self, int32_t readlimit) {
    (self->markPos = self->pos);
}

/* completo: 0 TODO */
bool BufReader_markSupported(BufReader *self) {
    return true;
}

/* completo: 0 TODO */
int32_t BufReader_readUnsignedByte(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t r = BufReader_read__0(self);
            if ((r < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int32_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int32_t j2c_return_2 = r;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t BufReader_read__0(BufReader *self) {
    int32_t v;
    if ((self->pos < self->count)) {
        {
        int8_t * b = self->buf;
        int32_t p = self->pos;
        (self->pos = (p + 1));
        (v = (b[p] & 0xFF));
        }
    } else {
        {
        (v = (-1));
        }
    }
    return v;
}

/* completo: 0 TODO */
int32_t BufReader_read__1(BufReader *self, int8_t * bArr, int32_t off, int32_t len) {
    int32_t readCount = 0;
    if ((bArr == NULL)) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_NullPointerException, (const char *)(NULL))))) return (int32_t)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if ((((off < 0) || (len < 0)) || (len > (J2C_ALEN(bArr) - off)))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IndexOutOfBoundsException, (const char *)(NULL))))) return (int32_t)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    if ((len != 0)) {
        {
        if ((self->pos >= self->count)) {
            {
            (readCount = (-1));
            }
        } else {
            {
            int32_t available = (self->count - self->pos);
            if ((len <= available)) {
                (available = len);
            }
            if ((available > 0)) {
                {
                J2C_arraycopy(self->buf, self->pos, bArr, off, available, sizeof(*(bArr)));
                (self->pos += available);
                (readCount = available);
                }
            }
            }
        }
        }
    }
    return readCount;
}

/* completo: 0 TODO */
int8_t BufReader_readSByte(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t r = BufReader_read__0(self);
            if ((r < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int8_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int8_t j2c_return_2 = ((int8_t)(r));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t BufReader_readIntBE(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t b0 = BufReader_read__0(self);
            int32_t b1 = BufReader_read__0(self);
            int32_t b2 = BufReader_read__0(self);
            int32_t b3 = BufReader_read__0(self);
            if (((((b0 | b1) | b2) | b3) < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int32_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int32_t j2c_return_2 = ((((b0 << 24) + (b1 << 16)) + (b2 << 8)) + b3);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
int16_t BufReader_readShortBE(BufReader *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t b0 = BufReader_read__0(self);
            int32_t b1 = BufReader_read__0(self);
            if (((b0 | b1) < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return (int16_t)0; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            int16_t j2c_return_2 = ((int16_t)(((b0 << 8) + b1)));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
void BufReader_reset(BufReader *self) {
    (self->pos = self->markPos);
}

/* completo: 0 TODO */
void BufReader_seek(BufReader *self, int64_t j) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((j < 0)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("Negative seek offset"))))) { J2C_ex_pop(&j2c_tf1); return; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            if ((j > self->count)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_EOFException, (const char *)(NULL))))) { J2C_ex_pop(&j2c_tf1); return; }   /* ninguem captura: sai como o Java (sem o crash) */
            }
            (self->pos = (((int32_t)(j)) + self->markPos));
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

/* completo: 0 TODO */
int64_t BufReader_skip(BufReader *self, int64_t n) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int64_t avail = (self->count - self->pos);
    if ((n >= avail)) {
        (n = avail);
    } else if ((n < 0)) {
        (n = 0);
    }
    (self->pos = ((int32_t)((self->pos + n))));
    return n;
}

/* completo: 0 TODO */
int32_t BufReader_skipBytes(BufReader *self, int32_t n) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((n <= 0)) {
        return 0;
    }
    int64_t fp = BufReader_getFilePointer(self);
    int64_t len = BufReader_length(self);
    int64_t want = (n + fp);
    if ((want <= len)) {
        (len = want);
    }
    BufReader_seek(self, len);
    return ((int32_t)((len - fp)));
}

/* completo: 0 TODO */
void BufReader_writeTo(BufReader *self, OutputStream * out) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_write(out, self->buf, self->markPos, (self->count - self->markPos));
}

