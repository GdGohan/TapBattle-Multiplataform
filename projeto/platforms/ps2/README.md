# PlayStation 2 (ELF, ps2sdk + SDL2)

Gera o `tapbattle.elf`. **Status: não validado.** O job `ps2` do CI é experimental (`continue-on-error`) e nenhum build foi
testado em PCSX2 ou em hardware.

## Build

Pelo CI (container `ps2dev/ps2dev`), o mesmo passo que você pode repetir localmente:

    cmake -S projeto/platforms/ps2 -B build-ps2 -DCMAKE_TOOLCHAIN_FILE=$PS2DEV/share/ps2dev.cmake -DTCB_LOWMEM=ON
    cmake --build build-ps2 -j

O `CMakeLists.txt` liga `TCB_LOWMEM`, `TCB_DEFAULT_ROOT="mass:/TapBattle"` e as bibliotecas do ps2sdk-ports (`gskit`,
`dmakit`, `audsrv`, `patches`, `debug`). O `TCB_FFMPEG` é opcional: se o FFmpeg não compilar para PS2 (ver
`platforms/ffmpeg/README.md`), o build sai sem vídeo.

## Dados do jogo

Os dados (`assets/` com os `.pac`/`.ogg` + `font.ttf`) não entram no ELF. No início o jogo procura `assets/gamedata.pac` e usa a
primeira pasta que o tiver (cada tentativa aparece no log como `[root] ...`):

1. `--root=PASTA` ou a variável `TCB_ROOT` (se informados, valem sempre);
2. a pasta do próprio ELF (e a subpasta `TapBattle/` dela): funciona em `host:`, `mass:`, `mc0:` e dentro de ISO sem configurar nada;
3. `mass:/TapBattle`, `mass:` (raiz do pendrive), `host:/TapBattle`, `host:` (os assets ficam em `host:/assets`),
   `mc0:/TapBattle`, `mc1:/TapBattle`, `cdrom0:/TapBattle`, `cdrom0:`, `cdrom0:/TAPBATTLE`, `hdd0:/TapBattle`.

Se nada for achado, cai em `mass:/TapBattle`.

### Imagem de disco (cdrom0:)

Antes de gerar o perfil lowmem, o workflow compila `Dump/` da base e de cada mod em `.pac` com o PacTool; também aceita fontes em `Mods/<id>/Dump/` ou `Mods/<id>/assets/Dump/`.
Com `assets_zip_url`, o job `ps2-iso` gera `TapBattle-PS2.iso` (artefatos `TCB-PS2-ISO-*`): `TCB.ELF`, `SYSTEM.CNF` e os dados lowmem na raiz.
Também gera um ISO pré-mesclado para cada pasta `assets/Mods/<id>/assets` recebida: o overlay do mod substitui os arquivos correspondentes da base,
e os arquivos `TapBattle-PS2-<id>-<hash>.iso` ficam juntos no artefato `TCB-PS2-ISO-Mods-*`. Assim, a imagem já inicia com o conteúdo daquele mod,
sem depender do seletor de mods. O ELF à parte continua no artefato `TCB-PS2-*`. No disco, `src/ps2_cd.c` converte os nomes para o formato do CD (maiúsculas e `;1`).
O disco é só de leitura: configurações e save não são gravados.
**Não validado:** nenhuma ISO foi gerada nem testada. Dois riscos: o jogo lista algumas pastas (seleção, personagens extras), o que o leitor de CD
do sistema pode não aceitar; e a memória (abaixo).

## Memória

O PS2 tem 32 MB de RAM e 4 MB de VRAM. `TCB_LOWMEM` liga:

- **Texturas CLUT8**: toda imagem a partir de 32×32 vira índice de 8 bits + paleta (o rasterizador lê a paleta).
- **Cache de texturas** (`TCB_TEXCACHE_KB`, padrão 4096 no LOWMEM): as páginas de sprite ficam comprimidas (LZ) e só as
  usadas recentemente ficam descomprimidas. As que ficam 2 quadros sem uso são descartadas, das mais antigas para as mais novas.
- **Liberação imediata** dos buffers temporários de `.pac` (gamedata, text00, seções `spr` dos lutadores); o port em C não tem GC.
- **Efeitos sonoros mono** quando os dois canais são iguais (metade da RAM de PCM).

Medido numa luta 1×1 (build de PC com `-DTCB_LOWMEM`, rasterizador por software), memória do jogo, sem SDL/sistema:

| | antes | agora |
|---|---|---|
| heap Java/J2C | 12,7 MB | 5,9 MB |
| texturas | 18,7 MB | 3,9 MB descomprimidas + 3,5 MB comprimidas |
| PCM (efeitos) | 3,1 MB | 1,55 MB |
| bitmaps | 2 MB | 2 MB |
| **total** | **~39 MB** | **~17 MB** |

A imagem é idêntica bit a bit à do build sem cache (hash do framebuffer conferido nos quadros 0, 150 e 600).
O orçamento pode ser trocado na compilação (`-DTCB_TEXCACHE_KB=2048`) ou pela variável de ambiente de mesmo nome;
um orçamento menor gasta mais CPU recomprimindo ao trocar de golpe. Ainda não foi medido num PS2 real.

## Rodar no PCSX2

1. Configure o BIOS do PS2 no PCSX2 (um dump do seu próprio console; sem ele o emulador não inicia).
2. Em **File > Boot ELF** (ou "Run ELF", conforme a versão), escolha o `tapbattle.elf`.
3. Para o `mass:/`, configure um dispositivo USB de armazenamento emulado apontando para uma pasta do PC que contenha
   `TapBattle/` com os dados. Os nomes das opções mudam entre versões do PCSX2; confira a documentação da sua versão.

Se o jogo não iniciar, verifique primeiro se a pasta `TapBattle/` está na raiz do dispositivo emulado. Se a falha for de
memória, o problema já está descrito acima.

## Controles

X toca nos menus e ataca, bola é o ki, L toca no ícone do personagem. Sem toque nem mouse, o cursor fica sempre visível nos menus e na disputa de poder. Tabela completa no `README.md` da raiz.
