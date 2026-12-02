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

O jogo lê os dados de `mass:/TapBattle/`, ou seja, uma pasta `TapBattle` na raiz de um dispositivo de armazenamento USB.
Os dados não entram no ELF. Copie para essa pasta os mesmos assets que as outras plataformas usam (os `.pac`, `.ogg` e
`font.ttf` que não estão no repositório, ver `.gitignore`).

## Memória

O PS2 tem 32 MB de RAM e 4 MB de VRAM. `TCB_LOWMEM` mantém as texturas CLUT8 como índices, com a paleta no rasterizador.
O heap do jogo chega a cerca de 37 MB até o título (`projeto/DOCUMENTATION/HISTORICO.md`), então **o build ainda deve
estourar a memória**. Falta o carregamento por demanda dos `.pac`.

## Rodar no PCSX2

1. Configure o BIOS do PS2 no PCSX2 (um dump do seu próprio console; sem ele o emulador não inicia).
2. Em **File > Boot ELF** (ou "Run ELF", conforme a versão), escolha o `tapbattle.elf`.
3. Para o `mass:/`, configure um dispositivo USB de armazenamento emulado apontando para uma pasta do PC que contenha
   `TapBattle/` com os dados. Os nomes das opções mudam entre versões do PCSX2; confira a documentação da sua versão.

Se o jogo não iniciar, verifique primeiro se a pasta `TapBattle/` está na raiz do dispositivo emulado. Se a falha for de
memória, o problema já está descrito acima.
