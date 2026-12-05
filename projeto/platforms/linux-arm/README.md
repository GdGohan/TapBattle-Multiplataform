# Linux ARM: Raspberry Pi e portáteis

**Status:** compilado pelo job `linux-arm` do CI. Ainda não testado em aparelho.

Para Raspberry Pi (2 ou mais novo) e portáteis com Linux que tenham SDL2: Anbernic, Powkiddy, Miyoo e parecidos, com ArkOS, muOS, ROCKNIX, Knulli ou PortMaster.
O sistema precisa ter glibc 2.31 ou mais nova, ou a versão menor que o CI mostra no fim da compilação.

## Instalar

1. Baixe `TCB-Linux-ARM` do GitHub Actions e copie tudo para a pasta de ports do aparelho (`roms/ports`).
2. Copie `assets/` e `font.ttf` para dentro da pasta `tapbattle`. Nos aparelhos com 1 GB de memória ou menos, prefira os dados do PSP (`TCB-assets-psp`).
3. Abra **Tap Battle** no menu de ports. No Raspberry Pi: `sh "Tap Battle.sh"`.

Se não abrir, o motivo fica em `tapbattle/saida.txt`.

## Detalhes

- O jogo usa a GPU quando o SDL2 do aparelho é 2.0.18 ou mais novo. Nos mais antigos, desenha pela CPU em 480x272. Para forçar: `TCB_RENDERER=soft`.
- Os vídeos da História são pulados, porque esta versão não leva o FFmpeg.
- Controles: os mesmos do `README.md` da raiz. O cursor dos menus anda com o direcional.
