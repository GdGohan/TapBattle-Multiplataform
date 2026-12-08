# Nintendo DS / DSi

O jogo inteiro (port em C, `PORT_C` + `PSP/android_psp_compat`) rodando no **motor 3D do ARM9** (`libnds`/`videoGL`).
Não há mais rasterizador por software: o quadro de 480x272 é entregue ao motor como triângulos e o próprio DS
escala para a tela de cima.

## Como compilar

```sh
# com devkitPro instalado (devkitARM + libnds + calico, que já vem na imagem devkitpro/devkitarm)
make -C projeto/platforms/nds DEVKITPRO=/opt/devkitpro -j8
```

Sai `tapbattle.nds`. O CI faz o mesmo no job `nds` (`.github/workflows/build.yml`) e publica o artefato `TCB-NDS`.

Dados (`assets/` + `font.ttf`), uma das duas formas:

- `make ... DATA=caminho/da/pasta` → os dados vão **dentro da ROM** (NitroFS), como a imagem de disco do PS2/Dreamcast.
- sem `DATA`, o jogo lê `sd:/TapBattle/` (cartão SD do DSi ou pasta FAT do melonDS).

## Arquivos

| Arquivo | Papel |
|---|---|
| `nds_main.c` | laço principal: teclas/toque → `TCB_frame`, escolhe `gles_backend_nds()` |
| `gles_nds.c` | backend `GLBackend` sobre o motor 3D: texturas, triângulos, recorte, limpeza |
| `nds_hw.c` | **único** arquivo que inclui `<nds.h>`: modo de vídeo, bancos de VRAM, viewport/projeção, lotes de triângulos |
| `nds_hw.h` | a API em inteiros que separa o motor 3D do resto do jogo |
| `nds_glue.c` | arquivos (FAT/NitroFS), teclas, toque, relógio e áudio PCM pelo calico |

## Memória (o motivo da mudança)

| Item | Antes (software) | Agora (motor 3D) |
|---|---|---|
| Quadro em RAM | 480x272x4 = **510 KB** | nenhum (o motor desenha direto) |
| `.bss` do binário | 1.151 KB | **336 KB** |
| Lote de vértices (`MAX_BATCH`) | 4096 (490 KB de buffers) | 1024 |
| Driver de teste da câmera | 300 KB de quadro | fora do build (`TCB_NO_CAMTEST`) |
| Textura | RGBA8888 em RAM (~4 bytes/texel) | 8 bpp com paleta **na VRAM** (1 byte/texel) |
| Cache de texturas (`TCB_TEXCACHE_KB`) | 1536 KB | **384 KB** |
| VRAM usada | 0 | bancos B/C/D = 384 KB (textura) + E = 64 KB (paletas); A = quadro do motor (96 KB) |

## Como o motor é usado

- **Escala**: 256/480 ≈ 0,533. O quadro ocupa 256x145 px, com 23 px de barra em cima e embaixo (`NDS_VIEW_Y`).
- **Recorte (scissor)**: o DS não tem scissor. `nds_hw_view` troca a projeção para cobrir exatamente o retângulo
  recortado e põe o viewport do mesmo tamanho na tela — o resultado é o mesmo recorte, sem passar por software.
- **Transparência**: o motor não tem alfa por vértice. Cada polígono recebe `POLY_ALPHA` (0..31) tirado do alfa
  do primeiro vértice; a transparência dentro do sprite vem da paleta (bit 15 de cada cor = opaco).
- **Texturas**: o `gles_core` já entrega recortadas e quantizadas para 8 bits (modo `compact`), o que cai direto no
  formato nativo `GL_RGB256`. Sem paleta vai `GL_RGBA` (15 bits + 1 bit de alfa). Tamanho sempre potência de 2
  entre 8 e 1024, como o motor exige. Sem VRAM livre, a textura não é criada (o objeto sai sem textura em vez de
  derrubar o jogo).
- **Limpeza**: o `videoGL` não tem `glClear`; a tela é limpa com dois triângulos opacos na projeção da tela toda.
- **Lotes**: os triângulos vão ao motor em blocos de até 96 (o `videoGL` guarda poucos vértices por primitiva).

## Cuidados

- `gles_core.c` implementa `glGenTextures`, `glBindTexture`, `glTexImage2D` e `glDeleteTextures` (a API GL do jogo)
  com os mesmos nomes do `videoGL`. O `Makefile` renomeia essas quatro **só nas fontes do jogo** (`GLREN`);
  `nds_hw.c` continua chamando as do libnds.
- O DS original tem 4 MB de RAM: o jogo só roda em modo DSi (16 MB). No melonDS, escolha o modo DSi e uma pasta FAT
  com `TapBattle/`.
- A tela de baixo mostra o console de diagnóstico (quadros, heap, VRAM de textura).
