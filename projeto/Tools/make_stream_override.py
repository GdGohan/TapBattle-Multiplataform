"""Gera Tools/overrides/GameData.c/functions/GameData_InitNoDispose.c a partir do GameData_Init__0 gerado (PORT_C),
e reescreve GameData_Init2.c para decodificar o .pac em fluxo (uma entrada por vez, sem ler o arquivo inteiro).

Uso: python make_stream_override.py <projeto>
Re-execute depois de mudar o GameData.java (o InitNoDispose e uma copia do Init__0 sem o Dispose inicial)."""
import os
import re
import sys

proj = sys.argv[1]
src = open(os.path.join(proj, 'PORT_C', 'GameData.c'), encoding='utf-8').read()
m = re.search(r'bool GameData_Init__0\(GameData \*self, GlobalWork \* globalWork, int8_t \* bArr, int32_t i, int32_t i2\) \{', src)
assert m, 'Init__0 nao achado'
start = m.start()
end = src.index('\n}\n', start) + 3
body = src[start:end]
# so o ramo vivo (depois do "int8_t * bArr2;"); o primeiro Dispose daquele ramo sai (o fluxo faz Dispose uma vez, antes)
k = body.index('int8_t * bArr2;')
head, tail = body[:k], body[k:]
assert tail.count('GameData_Dispose(self, globalWork);\n    if ((bArr == NULL))') == 1, 'padrao do Dispose inicial mudou'
tail = tail.replace('GameData_Dispose(self, globalWork);\n    if ((bArr == NULL))', 'if ((bArr == NULL))', 1)
new = (head + tail).replace('bool GameData_Init__0(', 'bool GameData_InitNoDispose(', 1)
new = '/* Copia do GameData_Init__0 sem o Dispose inicial: decodifica as entradas de um mini-pac (uma por vez). Gerada por\n * Tools/make_stream_override.py; regenere se mudar GameData.java. */\n' + new
out_dir = os.path.join(proj, 'Tools', 'overrides', 'GameData.c', 'functions')
open(os.path.join(out_dir, 'GameData_InitNoDispose.c'), 'w', encoding='utf-8', newline='\n').write(new)

init2 = r'''/* Abre o .pac como o GameData_readPacBytes (assets ou pasta do jogo) mas devolve o FILE*, sem ler tudo. NULL = nao existe. */
static FILE *GameData_openPacStream(const char * str) {
    File * pacFile = AndroidData_getFile(Utility_activ, J2C_concat(str, ".pac"));
    if ((AndroidData_assets && (!File_exists(pacFile)))) {
        InputStream * is = AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat(str, ".pac"));
        return is ? is->fp : NULL;
    }
    return File_exists(pacFile) ? fopen(pacFile->path, "rb") : NULL;
}

/* Decodifica o .pac em fluxo: le a tabela e, para cada entrada, so os bytes dela (num mini-pac de 1 entrada).
 * O pico de RAM cai de "tamanho do .pac" (ate ~10 MB em char01) para "maior entrada" (<= ~1 MB). Devolve -1 se o arquivo nao
 * serve para fluxo (zip, criptografado, curto): o chamador volta ao caminho antigo. */
static int GameData_initStream(GameData *self, GlobalWork * globalWork, FILE * fp, int32_t i, int32_t i2) {
    uint8_t h[8];
    if (fread(h, 1, 8, fp) != 8) return -1;
    if (memcmp(h, "gdgohan", 7) == 0 || (h[0] == 'P' && h[1] == 'K')) return -1;     /* criptografado / zip */
    int32_t count = h[0] | (h[1] << 8);
    if (count <= 0 || count > 4096) return -1;
    fseek(fp, 0, SEEK_END); long total = ftell(fp);
    uint8_t * tab = (uint8_t *)malloc((size_t)count * 16);
    if (!tab) return -1;
    fseek(fp, 2, SEEK_SET);
    if (fread(tab, 16, (size_t)count, fp) != (size_t)count) { free(tab); return -1; }
    long base = 2 + (long)count * 16;
    for (int32_t e = 0; e < count; e++) {                                            /* valida antes de mexer no GameData */
        const uint8_t * t = tab + e * 16;
        uint32_t off = t[0] | (t[1] << 8) | (t[2] << 16) | ((uint32_t)t[3] << 24), sz = t[4] | (t[5] << 8) | (t[6] << 16) | ((uint32_t)t[7] << 24);
        if ((long)off < 0 || (long)sz < 0 || base + (long)off + (long)sz > total) { free(tab); return -1; }
    }
    GameData_Dispose(self, globalWork);
    int rc = 1;
    for (int32_t e = 0; e < count && rc == 1; e++) {
        const uint8_t * t = tab + e * 16;
        uint32_t off = t[0] | (t[1] << 8) | (t[2] << 16) | ((uint32_t)t[3] << 24), sz = t[4] | (t[5] << 8) | (t[6] << 16) | ((uint32_t)t[7] << 24);
        int8_t * mini = J2C_NEWARR(int8_t, 18 + (int32_t)sz);
        if (!mini) { rc = 0; break; }
        mini[0] = 1; mini[1] = 0;                                                    /* count = 1 */
        memset(mini + 2, 0, 4);                                                      /* offset = 0 */
        mini[6] = (int8_t)(sz & 255); mini[7] = (int8_t)((sz >> 8) & 255); mini[8 - 0] = mini[8]; /* (size abaixo) */
        mini[6] = (int8_t)(sz & 255); mini[7] = (int8_t)((sz >> 8) & 255); mini[8] = (int8_t)((sz >> 16) & 255); mini[9] = (int8_t)((sz >> 24) & 255);
        memcpy(mini + 10, t + 8, 8);                                                 /* tipo + reservado, iguais ao original */
        fseek(fp, base + (long)off, SEEK_SET);
        if (sz > 0 && fread(mini + 18, 1, sz, fp) != sz) { J2C_arrfree(mini); rc = 0; break; }
        if (!GameData_InitNoDispose(self, globalWork, mini, i, i2)) rc = 0;          /* ja faz Dispose em falha */
        J2C_arrfree(mini);
    }
    free(tab);
    return rc;
}

bool GameData_Init2(GameData *self, GlobalWork * globalWork, const char * str, int32_t i, int32_t i2) {
    if ((self->SUB != NULL)) {
        return GameData_InitSub(self, globalWork, str, self->SUB, i, i2);
    }
    (self->NAME = str);
    GameData_Dispose(self, globalWork);
    if (((str == NULL) || (Str_len(str) <= 0))) {
        {
        return false;
        }
    }
    File * file = AndroidData_getFile(Utility_activ, "");
    if ((!File_exists(file))) {
        {
        File_mkdirs(file);
        }
    }
    /* Caminho em fluxo (RAM baixa): .pac simples, sem o compilador de dump. */
    if (!(Utility_Dump() && (!AndroidData_privatem))) {
        FILE * fp = GameData_openPacStream(str);
        if (fp) {
            int rc = GameData_initStream(self, globalWork, fp, i, i2);
            fclose(fp);
            if (rc >= 0) return rc == 1;
        }
    }
    /* Caminho antigo: le o arquivo inteiro (zip, criptografado, dump). */
    int8_t * bytes = GameData_readPacBytes(self, str);
    if ((Utility_Dump() && (!AndroidData_privatem))) {
        {
        Compiler * compilerInstance = Compiler_new();
        return Compiler_startCompile__1(compilerInstance, globalWork, GlobalWork_getTCBM(globalWork), self->id, i, bytes);
        }
    }
    if (GameData_isZip(bytes)) {
        return GameData_InitFromZip__0(self, globalWork, bytes, i, str);
    } else {
        /* Java deixava o byte[] do .pac para o GC (~7 MB no boot); aqui libera apos decodificar. */
        bool ok = GameData_Init__0(self, globalWork, bytes, i, i2);
        J2C_arrfree(bytes);
        return ok;
    }
}
'''
# remove a linha de lixo gerada acima (mini[8 - 0] = mini[8]) para ficar limpo
init2 = init2.replace("        mini[6] = (int8_t)(sz & 255); mini[7] = (int8_t)((sz >> 8) & 255); mini[8 - 0] = mini[8]; /* (size abaixo) */\n", '')
p1 = init2.index('/* Abre o .pac como')
p2 = init2.index('/* Decodifica o .pac em fluxo')
p3 = init2.index('bool GameData_Init2(')
open(os.path.join(out_dir, 'GameData_openPacStream.c'), 'w', encoding='utf-8', newline='\n').write(init2[p1:p2].replace('static FILE *', 'FILE *', 1))
open(os.path.join(out_dir, 'GameData_initStream.c'), 'w', encoding='utf-8', newline='\n').write(init2[p2:p3].replace('static int GameData_initStream', 'int GameData_initStream', 1))
open(os.path.join(out_dir, 'GameData_Init2.c'), 'w', encoding='utf-8', newline='\n').write(init2[p3:])
print('ok', len(new), 'bytes de InitNoDispose')
