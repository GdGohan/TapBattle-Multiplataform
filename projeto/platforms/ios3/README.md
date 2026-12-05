# iOS 3: iPhone e iPod touch antigos

**Status:** o código foi testado no PC com OpenGL 1.1. Para iOS ele só é compilado no CI (job `ios3`) e ainda não foi testado.

Para aparelhos com processador armv7 e iOS 3.1 ou mais novo, como o iPhone 3GS. Não usa SDL: a janela, o toque e o som são do próprio sistema, e o vídeo é OpenGL ES 1.1.

## Instalar

1. Baixe `TCB-iOS3-unsigned` do GitHub Actions.
2. Coloque `assets/` e `font.ttf` (dados de lowmem) na pasta Documents do app ou dentro do `.app`. No touchHLE, a pasta Documents fica em `touchHLE_sandbox`.

## Arquivos

- `ios3_main.m`: janela, toque, som e relógio.
- `../../PSP/android_psp_compat/src/gles_es1.c`: vídeo. `src/ios3_rt.c`: funções que o sistema antigo não tem.
- Teste no PC: `make -f Makefile.es1test` em `projeto/PSP/android_psp_compat`.
