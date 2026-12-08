# Outros consoles e visores: o que dá para portar

Nada desta página está implementado. É a análise para escolher o próximo port.

A versão M3G é Java, e nenhum destes aparelhos roda Java. Como base, há dois caminhos:

- **Port em C** (`PORT_C` + `PSP/android_psp_compat`): o jogo inteiro. Usa dezenas de MB, ou bem menos nas regras de pouca memória (`TCB_LOWMEM`).
- **Núcleo reduzido** (`javame/src/Fight.java`, 210 linhas só com inteiros): reescrito em C, com desenho próprio de cada console.

| Console | Memória | Caminho | Esforço e riscos |
|---|---|---|---|
| PS2 | 32 MB | **já existe** (`ps2/`) | falta teste no aparelho |
| Wii | 24 + 64 MB | port em C com OpenGL 1.x sobre o GX (OpenGX) | médio; o melhor próximo passo |
| GameCube | 24 MB + 16 MB de áudio | o mesmo do Wii, com `TCB_LOWMEM` | pouco depois do Wii; memória apertada |
| Xbox (original) | 64 MB | port em C com SDL (nxdk) | médio; precisa de um backend de vídeo |
| Nintendo DS / DSi | 4 MB (DS) / 16 MB (DSi) | motor inteiro em modo DSi (`platforms/nds`): desenho no **motor 3D do ARM9** (`gles_nds.c` + `nds_hw.c`, sem quadro por software em RAM), texturas 8 bpp com paleta na VRAM (bancos B/C/D), cache de texturas de 384 KB | médio; o DS original (4 MB) ainda não comporta |
| PS1 | 2 MB + 1 MB de vídeo | núcleo reduzido (PSn00bSDK) | alto; texturas de até 256 e leitura do CD durante o jogo |
| Nintendo 64 | 4 ou 8 MB | núcleo reduzido (libdragon) | alto; só 4 KB de memória de textura, os lutadores têm de ser cortados em faixas |
| GBA | 288 KB + 96 KB de vídeo | lógica do M3G em loop reduzido, tiles (plano) | alto; 2 lutadores em 16 ou 256 cores, arte reduzida |
| Super Nintendo | 128 KB + 64 KB de vídeo | reescrita em C ou assembly (PVSnesLib) | muito alto; processador de 3,58 MHz, arte refeita |
| Mega Drive | 64 KB + 64 KB de vídeo | reescrita em C (SGDK) | muito alto; 64 cores na tela, arte refeita |
| Meta Quest 3 (app próprio) | 8 GB | port Android com OpenXR: tela no ambiente e passthrough | médio; o `xr_openxr.c` de hoje é só para Windows |

## Ordem sugerida

1. **Meta Quest 3**: aproveita o port Android e o modo "arena no mundo" ([`CAMERA_VR.md`](CAMERA_VR.md)).
2. **Wii**: leva o jogo completo, com pouca coisa nova.
3. **Nintendo DS ou GBA**: primeiro reescrever o núcleo reduzido em C, que depois serve de base para PS1, N64, SNES e Mega Drive.

## Multiplayer entre plataformas

**Android, PC e PSP:** ao conectar, os dois trocam a lista de lutadores e cartas que têm, e a partida em rede só oferece o que existe nos dois
(`ConnectionManajer.trocarListas`). Cada aparelho continua usando os próprios gráficos e sons. Os dois precisam desta versão ou mais nova.

- Testado: dois jogos no mesmo PC, com um lutador a menos de um lado, conectam, passam pela escolha e lutam com os mesmos números nos dois.
- Não conferido: se o lutador que falta some mesmo da tela de escolha; aparelhos diferentes de verdade (PSP x Android); cenários, paletas e personagens
  convertidos que só um lado tem; mecânicas novas (paredes, equipe, combos) em rede.

**M3G:** ainda não joga com as outras. Falta usar a mesma porta e saudação, comparar pacote por pacote e desligar em rede o que o motor de 2013 não tem.

## Pendente: dados leves no Dreamcast e no PS2

A versão M3G gasta cerca de 3 MB no jogo e 4 MB em texturas (metade do tamanho, 256 cores). Levar esses dados reduzidos ao port em C é o caminho para o
Dreamcast (16 MB) rodar; hoje ele não tem memória suficiente.

## Wii: iniciado

`wii/` compila o port em C com SDL2 (job `wii` no CI). Ainda não executado.
