# iOS 3: iPhone e iPod touch antigos

**Status:** o código foi testado no PC com OpenGL 1.1. Para iOS ele só é compilado no CI (job `ios3`). Ainda não foi testado em aparelho nem no touchHLE.

Para aparelhos com processador armv7 e iOS 3.1 ou mais novo, como o iPhone 3GS. Não usa SDL: a janela, o toque e o som são do próprio sistema, e o vídeo é OpenGL ES 1.1.

## Instalar

1. Baixe `TCB-iOS3-unsigned` do GitHub Actions.
2. Coloque `assets/` e `font.ttf` (dados de lowmem) na pasta Documents do app ou dentro do `.app`. No touchHLE, a pasta Documents fica em `touchHLE_sandbox`.

## touchHLE

O build foi preparado para o touchHLE 0.3.0, comparando o código dele com o executável do CI:

- `ios3_rt.c` traz as funções que o touchHLE não tem (`__assert_rtn`, `_exit`, `inet_aton`, `inet_ntoa`, `rmdir`, `strtok_r`).
- `getenv`/`setenv` são do próprio jogo, porque o touchHLE escreve um aviso a cada consulta.
- `setjmp`/`longjmp` são do próprio jogo, em assembly ARM: o do touchHLE não guarda os registradores d8 a d15, que o jogo usa em cada `try`/`catch`.

A rede pode parar o emulador, porque várias funções de socket do touchHLE estão incompletas.

## Vídeos

O job `ios3` compila o FFmpeg para armv7 e o liga ao jogo, para os vídeos da História e as texturas de vídeo. Se o FFmpeg não compilar ou não ligar,
o aviso aparece no GitHub e o app sai sem vídeo. Essa parte ainda não rodou no CI. A decodificação é por software: use vídeos pequenos.

## Arquivos

- `ios3_main.m`: janela, toque, som e relógio.
- `../../PSP/android_psp_compat/src/gles_es1.c`: vídeo. `src/ios3_rt.c`: funções que o sistema antigo não tem.
- Teste no PC: `make -f Makefile.es1test` em `projeto/PSP/android_psp_compat`.
