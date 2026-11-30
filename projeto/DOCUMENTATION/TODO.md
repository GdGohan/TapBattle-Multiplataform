# TODO — próximas tarefas (rodada 11, 2ª parte)

Estado completo em `CHANGES_rodada11.md`. Censo: `Tools/todo_census.py PORT_C` (2.839 `J2C_TODO`).

## Validação (bloqueante, depende do usuário/CI)
1. Subir `psp/` num repositório GitHub e rodar o CI: corrigir o que o **psp-gcc** acusar (`platform_psp.c`, `media.c`,
   `video_psp.c`, `gles_psp.c`, `_Generic` em `android_media.h`) e os jobs SDL2 experimentais.
2. PPSSPP: BGM sem chiado, vozes, bolinha (move e clica), exceções/strings/anônimas no jogo real.
3. Cartas: captura do PPSSPP com o defeito (no PC renderizam certo).
4. Vídeo: um `.pmf` (`Tools/video_converter.py`) + regra no `Video.dac` para testar `sceMpeg` no PPSSPP.

## Tradutor
5. Maiores grupos de TODO: métodos de objeto sem tipo (inferência de tipo em cadeias/genéricos), APIs Android sem stub
   (`LayoutParams`, `Paint` como objeto, `Intent`), `String.replaceAll` (regex), `super` em classe com base externa.
6. Referências de método (`Classe::metodo`), varargs.
7. Reduzir `Tools/overrides/functions` (187 congeladas) movendo correções para o tradutor.
8. Migrar os remendos por regex restantes de `normalize_generated`.

## Plataformas
9. 64 bits: validar o código traduzido em x86_64/arm64 (CI Linux/macOS/Switch).
10. Android (Gradle + SDL2 android-project), iOS (Xcode), Wii U (wut; auditar big-endian na camada).
11. Coletor de lixo/liberação: medir heap por cena.