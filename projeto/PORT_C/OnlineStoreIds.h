/* j2c v4: OnlineStoreIds (de OnlineStoreIds.java) */
#ifndef J2C_ONLINESTOREIDS_H
#define J2C_ONLINESTOREIDS_H

typedef struct OnlineStoreIds {
    int32_t __cls;
} OnlineStoreIds;

extern Pattern * OnlineStoreIds_CHARDEMO;
extern Pattern * OnlineStoreIds_HEADER;

void OnlineStoreIds___init(OnlineStoreIds *self);
OnlineStoreIds *OnlineStoreIds_new(void);
Header * OnlineStoreIds_parseHeader(const char * inner);
int32_t OnlineStoreIds_proximoId(Iterable * nomesDeArquivo);
const char * OnlineStoreIds_ultimoSegmento(const char * url);
const char * OnlineStoreIds_nomeLocal(const char * url, int32_t posicao, int32_t id);
void OnlineStoreIds__clinit(void);
#endif
