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
| Nintendo DS | 4 MB | núcleo reduzido, sprites em 3D | alto; o jogo completo não cabe |
| PS1 | 2 MB + 1 MB de vídeo | núcleo reduzido (PSn00bSDK) | alto; texturas de até 256 e leitura do CD durante o jogo |
| Nintendo 64 | 4 ou 8 MB | núcleo reduzido (libdragon) | alto; só 4 KB de memória de textura, os lutadores têm de ser cortados em faixas |
| GBA | 288 KB + 96 KB de vídeo | núcleo reduzido | alto; 2 lutadores em 16 ou 256 cores, arte reduzida |
| Super Nintendo | 128 KB + 64 KB de vídeo | reescrita em C ou assembly (PVSnesLib) | muito alto; processador de 3,58 MHz, arte refeita |
| Mega Drive | 64 KB + 64 KB de vídeo | reescrita em C (SGDK) | muito alto; 64 cores na tela, arte refeita |
| Meta Quest 3 (app próprio) | 8 GB | port Android com OpenXR: tela no ambiente e passthrough | médio; o `xr_openxr.c` de hoje é só para Windows |

## Ordem sugerida

1. **Meta Quest 3**: aproveita o port Android e o modo "arena no mundo" ([`CAMERA_VR.md`](CAMERA_VR.md)).
2. **Wii**: leva o jogo completo, com pouca coisa nova.
3. **Nintendo DS ou GBA**: primeiro reescrever o núcleo reduzido em C, que depois serve de base para PS1, N64, SNES e Mega Drive.

## Pendente: multiplayer entre plataformas

Pedido: qualquer versão com o motor de 2013 (Android, PC, PSP, M3G...) jogar com qualquer outra, usando sempre os dados da mais fraca. **Não está feito.**

- Android, PC e PSP saem do mesmo código e usam TCP, porta 5000, pacotes de 90 bytes. Entre aparelhos diferentes isso não foi testado, e não há troca
  de lista de dados: personagens ou cartas que só um lado tem quebram a partida.
- A versão M3G usa o motor de 2013 sem as mudanças posteriores, a porta 5190 e só os pacotes originais. Para jogar com as outras é preciso: mesma porta
  e mesma saudação, comparar pacote por pacote, trocar a lista de dados comuns e desligar em rede o que muda a luta (paredes, equipe, combos novos).

## Pendente: dados leves no Dreamcast e no PS2

A versão M3G gasta cerca de 3 MB no jogo e 4 MB em texturas (metade do tamanho, 256 cores). Levar esses dados reduzidos ao port em C é o caminho para o
Dreamcast (16 MB) rodar; hoje ele não tem memória suficiente.
