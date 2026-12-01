/* j2c v4: OnlineStoreActivity_anon2_anon1 */
#include "j2c_all.h"

void OnlineStoreActivity_anon2_anon1___init(OnlineStoreActivity_anon2_anon1 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon2_anon1 *OnlineStoreActivity_anon2_anon1_new(OnlineStoreActivity_anon2 *j2c_outer) {
    OnlineStoreActivity_anon2_anon1 *self = (OnlineStoreActivity_anon2_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon2_anon1));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon2_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineStoreActivity_anon2_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void OnlineStoreActivity_anon2_anon1_run(OnlineStoreActivity_anon2_anon1 *self) {
    BufferedReader * br = BufferedReader_new(J2C_TODO("new de classe externa", "StringReader"));
    const char * linha = NULL;
    OnlineChar * atual = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    while (((linha = BufferedReader_readLine(br)) != NULL)) {
        {
        (linha = Str_trim(linha));
        if ((Str_len(linha) == 0)) {
            continue;
        }
        if (((Str_startsWith(linha, "//") || Str_startsWith(linha, ";")) || Str_startsWith(linha, "#"))) {
            continue;
        }
        if ((Str_startsWith(linha, "[") && Str_endsWith(linha, "]"))) {
            {
            if ((atual != NULL)) {
                J2CList_add(self->j2c_outer->j2c_outer->lista, (void *)(atual));
            }
            Header * hd = OnlineStoreIds_parseHeader(Str_sub2(linha, 1, (Str_len(linha) - 1)));
            if ((hd == NULL)) {
                {
                (atual = NULL);
                continue;
                }
            }
            (atual = J2C_TODO("instancia externa indisponivel", "OnlineStoreActivity"));
            (atual->id = hd->number);
            (atual->replace = hd->replace);
            continue;
            }
        }
        if (((atual != NULL) && (Str_indexOf(linha, "=") > 0))) {
            {
            const char * * p = Str_splitMax(linha, "=", 2);
            const char * k = Str_trim(p[0]);
            const char * v = Str_trim(p[1]);
            if (Str_eq(k, "name")) {
                (atual->name = J2C_strkeep(v));
            } else if (Str_eq(k, "description")) {
                (atual->description = J2C_strkeep(v));
            } else if (Str_eq(k, "price")) {
                (atual->price = J2C_strkeep(v));
            } else if (Str_eq(k, "thumb")) {
                (atual->thumb = J2C_strkeep(v));
            } else if (Str_eq(k, "img1")) {
                (atual->img1 = J2C_strkeep(v));
            } else if (Str_eq(k, "img2")) {
                (atual->img2 = J2C_strkeep(v));
            } else if (Str_eq(k, "img3")) {
                (atual->img3 = J2C_strkeep(v));
            } else if (Str_eq(k, "pac1")) {
                (atual->pac1 = J2C_strkeep(v));
            } else if (Str_eq(k, "pac2")) {
                (atual->pac2 = J2C_strkeep(v));
            } else if (Str_eq(k, "pac3")) {
                (atual->pac3 = J2C_strkeep(v));
            } else if (Str_eq(k, "x")) {
                (atual->cropX = OnlineStoreActivity_parseIntOr(v, atual->cropX));
            } else if (Str_eq(k, "y")) {
                (atual->cropY = OnlineStoreActivity_parseIntOr(v, atual->cropY));
            } else if (Str_eq(k, "size")) {
                (atual->cropSize = OnlineStoreActivity_parseIntOr(v, atual->cropSize));
            }
            }
        }
        }
    }
    if ((atual != NULL)) {
        J2CList_add(self->j2c_outer->j2c_outer->lista, (void *)(atual));
    }
    OnlineStoreActivity_montarLista(self->j2c_outer->j2c_outer);
}

