/* j2c v4: HdatTabela (de HdatTabela.java) */
#ifndef J2C_HDATTABELA_H
#define J2C_HDATTABELA_H

typedef struct HdatTabela {
    int32_t __cls;
} HdatTabela;


void HdatTabela___init(HdatTabela *self);
HdatTabela *HdatTabela_new(void);
const char * HdatTabela_rotulo(const char * * nomes, int32_t linha);
bool HdatTabela_escrever(BufferedWriter * w, const char * tag, const char * * doc, int8_t * data, int32_t xsize, int32_t ysize, bool shorts, const char * * nomes);
int8_t * HdatTabela_compilar(const char * block, int32_t xsize, int32_t ysize, bool shorts, const char * * nomes, int32_t hdatIndex, ErrorReporter * reporter);
#endif
