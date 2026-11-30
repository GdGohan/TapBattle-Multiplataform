# J2C Memory Manager (PSP)

## O que mudou

- `PORT_C/j2c_memory.c/.h`: alocador rastreável com contagem de bytes vivos, pico, blocos, falhas e maior requisição.
- `J2C_OBJECT_CALLOC`: construtores emitidos pelo tradutor passam pelo alocador rastreável.
- Arrays, coleções, boxing e StringBuilder do runtime também usam o alocador rastreável.
- `J2CList` inicia com capacidade zero, cresce geometricamente a partir de 4 elementos e oferece `trim`/`destroy`.
- `J2CMap` e `J2CStrMap` iniciam com 8 entradas e só confirmam crescimento depois de alocar a nova tabela.
- APIs opt-in de arena (`J2CMemArena`) e pool de objetos (`J2CMemPool`) permitem alocação em lote por cena ou objetos de tamanho fixo.
- Falhas de alocação são contabilizadas; `J2C_arrnew` aciona `ap_oom_report`.

## APIs de diagnóstico

```c
J2CMemStats stats;
J2C_mem_get_stats(&stats);
J2C_mem_report("antes-da-batalha");
```

`J2CMemStats` expõe `current_bytes`, `peak_bytes`, `total_allocations`, `failed_allocations`, `live_blocks` e `largest_request`.

## APIs por cena

```c
J2CMemArena scene;
J2C_arena_init(&scene, 4096);
void *scratch = J2C_arena_alloc(&scene, 512, 16);
/* ao sair da cena */
J2C_arena_reset(&scene);
J2C_arena_destroy(&scene);
```

Arena e pool são opt-in: ainda não foram associados automaticamente ao ciclo de vida das cenas, pois isso exige conhecer a propriedade de cada ponteiro no código do jogo. Não se deve liberar objetos Java arbitrariamente: referências compartilhadas poderiam tornar-se ponteiros pendentes.

## Teste host

```sh
cc -std=c99 -I PORT_C Tools/test_memory_manager.c PORT_C/j2c_memory.c -o test_memory_manager
./test_memory_manager
```

## Limitações

Este incremento melhora rastreabilidade, tratamento de falhas e alocação sob demanda; não constitui coletor de lixo e não reduz sozinho o conjunto de recursos que o jogo mantém vivo. Para reduzir o consumo real por cena, os próximos passos são instrumentar os pontos de carregamento/descarregamento de textura, áudio, vídeo e modelos e aplicar arenas/pools somente onde a propriedade dos dados é inequívoca.

## Incremento gráfico: upload direto de Bitmap

`PSP/android_psp_compat/src/gles_core.c` agora possui um caminho direto para
`GLUtils_texImage2D` quando a imagem cabe em uma textura GU (até 512×512):

1. lê os pixels ARGB do `Bitmap`;
2. aplica a mesma pré-multiplicação de alfa já exigida pelo jogo;
3. escreve diretamente no buffer ABGR8888 temporário esperado pelo backend;
4. entrega a imagem ao backend PSP, que a converte para RGBA4444 e mantém a cópia final;
5. libera o buffer temporário.

Antes, esse caminho criava primeiro um buffer RGBA completo e, em seguida,
`GLTex_prepare` criava outro buffer ABGR completo. Agora há somente um buffer
completo de conversão antes da cópia final do backend. Para uma textura 512×512,
isso elimina aproximadamente 1 MiB de memória temporária no pico da operação
(sem contar o Bitmap de origem e a textura final). O formato, a pré-multiplicação
de alfa e o resultado visual pretendido permanecem iguais.

Texturas maiores que 512 px continuam no caminho tiled anterior; esta mudança
não reduz o buffer RGBA integral desse caso. A otimização tampouco descarrega
texturas ainda referenciadas pelo jogo.

Teste focalizado:

```sh
cd PSP/android_psp_compat
make -f Makefile.host test-texture-memory
```

O teste usa um backend gravador e verifica dimensões, ordem de canais,
pré-multiplicação de alfa e liberação do handle. Não requer PSPSDK.

## Rodada 9: o que isto NÃO é
O `j2c_memory` continua sendo **rastreador de alocações, não coletor de lixo**. Medição no PC (título, 420 quadros): ~8 bytes/quadro de crescimento;
batalha não medida. O ganho real de RAM veio de liberar o `.pac` após decodificar (pico 7,5 MB -> 5,4 MB) e de não alocar texturas 100% transparentes.
