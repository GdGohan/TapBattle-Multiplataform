# PORT_C — tradução Java→C do jogo completo (j2c v4)

Estado desta sessão (v023). Substitui o `PORT_J2C` (v3, 1 classe por vez).

## O que é

`PORT_C/` é o jogo Android inteiro (`java/`, 142 arquivos, 91 289 linhas Java) traduzido para C
pelo `Tools/j2c.py` **v4**, compilável junto da camada `PSP/android_psp_compat` (que implementa
as APIs Android usadas pelo jogo).

| métrica | valor |
|---|---|
| classes Java indexadas | 267 |
| classes traduzidas (.c) | 268 |
| métodos traduzidos | 2 772 |
| métodos completos | 1 325 |
| métodos com try/catch aproximado | 99 |
| métodos parciais (com TODO) | 1 348 |
| linhas de C geradas | 74 074 |
| trechos `J2C_TODO` no código | 4 857 |
| classes que compilam sem erro (gcc, host) | 173 de 268 |
| erros de compilação restantes | 519 |

Comparação com a v022 (estado anterior): 1 classe traduzida (TCBManajer) com 34 erros de C.

## O que o j2c v4 faz

* índice global de todas as classes (com `extends`, campos e sobrecargas);
* `new Cls(args)` → `Cls_new(args)` (alocador + construtor gerados);
* arrays com comprimento (cabeçalho escondido) e `.length` → `J2C_ALEN`;
* `String` = `const char *` + runtime `Str_*` (length, charAt, substring, equals, split, replace…);
* concatenação de String com qualquer tipo (`J2C_concat`);
* coleções genéricas: `List/ArrayList/Set` → `J2CList`, `Map/HashMap` → `J2CMap`, `Iterator` → `J2CIter`,
  `StringBuilder` → `J2CSB`, com boxing (`Integer`… → `void *` + `J2C_box/unbox`);
* APIs Android resolvidas pelo índice dos headers de `android_psp_compat`
  (`bmp.getWidth()` → `Bitmap_getWidth(bmp)`), inclusive subindo a hierarquia Android
  (`Button.setText` → `TextView_setText`) e adaptando o `void *user` dos callbacks;
* `instanceof` por tag de classe (`__cls` + `j2c_cls.c`);
* campos e inicializadores estáticos; `switch`, rótulos, `for-each`, `synchronized` (inline);
* JDK shim (`PORT_C/include/jdk_shim.h`): `File`, streams, `BufferedReader/Writer`,
  `ByteArrayOutputStream`, `DataInputStream`, `RandomAccessFile`, `ByteBuffer/FloatBuffer/IntBuffer`,
  `Pattern/Matcher` (motor de regex mínimo), `SparseBooleanArray`, `ArrayDeque`, `SimpleDateFormat`.

## O que ainda não é traduzido (vira `J2C_TODO`)

1. **Classes anônimas e lambdas** (438 + 138 no Java): precisam de conversão de closure
   (função estática + struct de captura). É o maior bloqueio para menus/eventos de UI.
2. **API externa sem stub** (~1 300 no relatório do j2c, ~500 reais): rede (`Socket`,
   `HttpURLConnection`), `MediaCodec`, `ZipFile`, criptografia, `BluetoothSocket`.
   O jogo roda sem isso (loja online, Bluetooth, vídeo WebM); precisa de `if` de plataforma.
3. **`nome desconhecido` / `metodo de objeto sem tipo`**: variáveis cujo tipo o tradutor não infere
   (encadeamentos longos, campos de classes não indexadas, genéricos aninhados).
4. **try/catch**: o corpo do `try` é embutido e o `catch` também (sem semântica de exceção).
5. **Sobrecarga externa** que o C separa em nomes diferentes: tabela `OVERLOADS` cobre os casos
   conhecidos (buffers, File, streams); o resto aparece como "too many arguments".

## Erros de compilação restantes (519) por tipo

| # | erro | causa | correção |
|---|---|---|---|
| 198 | too many arguments to function | sobrecarga externa sem mapeamento / varargs | ampliar `OVERLOADS` e `ext_call` |
| 50 | unknown type name | tipo citado só em expressão (cast/`new`) não indexado | coletar tipos de casts/`new` |
| 47 | undeclared | `getSystemService(...)` devolvendo tipo concreto, constantes estáticas de classes Android | stubs de constantes |
| 35 | incompatible type for argument | boxing (`int` vs `void *`), arrays | casts no `str_arg`/`container_call` |
| 27 | unknown type name (did you mean) | idem 50 | idem |
| 26 | invalid operands to binary & | `&` em `boolean` (Java não tem bitwise em bool) | trocar por `&&` quando tipo é boolean |
| 26 | excess elements in array initializer | `new int[]{...}` com tamanho fixo | usar `J2C_ARRLIT` |
| 26 | case label does not reduce to integer constant | `switch` em constante de classe externa | resolver constante no tradutor |

## Próximos passos (ordem sugerida)

1. **Fechar os 519 erros** (mecânico; ~2–3 h de trabalho focado). Critério: `make -f Makefile.port`
   gera `libport.a` sem erro.
2. **Closures** (classes anônimas/lambdas): gerar `struct Cls$anon_k { Cls *this$0; ... }` +
   função estática; mapear para os callbacks `(fn, void* user)` da camada de compat.
3. **Entrada do jogo em C** (`src/game_main.c`): substituir o `demo_main.c` por
   `AndroidPSP_init` → `Context_new` → `Graphics2D_Init` → `TCBManajer` (equivalente ao
   `touhouflowerstap.onCreate` + `AndroidGLRender.onDrawFrame`).
4. **Rodar no PPSSPP** com `Tools/run_ppsspp.sh` e corrigir crash a crash (o log do emulador
   mostra o ponto exato).
5. **Áudio/vídeo**: `media_converter.py` (OGG/AT3) e o player `sceMpeg` já escrito (`video_psp.c`).
6. **Memória**: o port não tem GC; medir com `ap_plat_free_memory()` e liberar nos pontos óbvios
   (o PSP tem 32 MB).

## Como reproduzir

```bash
# 1. traduzir o Java para C (sobrescreve PORT_C/)
Tools/build_port.sh

# 2. censo de erros por arquivo
Tools/build_port.sh --check

# 3. compilar o EBOOT (precisa do pspdev)
Tools/build_psp.sh

# 4. rodar no emulador (Xvfb + PPSSPP) e tirar screenshot
Tools/run_ppsspp.sh
```

## Rodada 11 — tradução reproduzível

* Regenerar: `python Tools/regen_port.py` (guarda `PORT_C.bak-<data>`) ou `--out <dir>` para comparar.
  Etapas: j2c.py → runtime de `Tools/templates` → `patch_psp_network.py` → `port_overrides.py apply` → censo.
* **Não edite a PORT_C à mão.** Adaptações sem equivalente direto ficam em `Tools/overrides/<arquivo>/`
  (`functions/*.c` ou `edits.json`), documentadas em `Tools/overrides/README.md`.
* Ferramentas: `port_drift.py` (PORT_C × regeneração, por função), `port_classify.py`, `todo_census.py`, `c_funcs.py`.
* Constantes Java/Android: `PORT_C/include/java_lang.h`, `ext_libs.h` e os `#define Classe_NOME` da camada, indexados pelo j2c.
* Censo atual: 3.482 `J2C_TODO` (rodada 10: 3.696). Detalhes em `CHANGES_rodada11.md`.