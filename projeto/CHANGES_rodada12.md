# Rodada 12 - correcoes (cursor e extracao de assets)

## Causa encontrada: extracao de assets abortava no meio
`Utility_writeExtraFiles` gravava loading.gif, musicas select_*.ogg, TapBattle.mp3, effects/*, dialog.png e
Config/ball.png dentro de UM unico try (IOException). Qualquer falha antes (ex.: asset ausente) pulava o resto,
inclusive o ball.png. Sem ball.png, WhiteBallController_step retorna cedo (data == NULL) e o cursor nunca aparece
nos menus no PSP.

## Alteracoes
- Utility_writeExtraFiles: effects/*, dialog.png e ball.png agora ficam num bloco try proprio.
  Espelhado em Tools/overrides/Utility.c/functions/Utility_writeExtraFiles.c (sobrevive ao j2c.py).

## Nao verificado
- Nao compilado para PSP (psp-gcc ausente no ambiente). Sintaxe checada com gcc (Utility.c, -fsyntax-only).
- Nao testado no PPSSPP: cursor, vozes e chiado do BGM ainda precisam de validacao.
- Chiado do BGM: NAO corrigido. Hipotese a verificar: underrun do ring de streaming (Audio_decodeService /
  mix_chunk em media.c) gerando cliques ao reprimir voz. Precisa de log de underrun no PPSSPP.
- Vozes nao tocam: NAO corrigido; a causa pode estar no mesmo tipo de falha de extracao (Audios/*) - verificar log.
- Cartas diferentes do Java: NAO investigado nesta rodada.
- Regen do PORT_C: a alteracao foi feita em PORT_C e no override; rodar regen_port.py + port_overrides.py
  para confirmar que o CI "PORT_C reproduzivel" continua passando.

## Crash na batalha (investigacao, em andamento)
- Effects_createTextures: frame de efeito com arquivo ausente passava NULL para loadTexture (J2C_ALEN(NULL) = crash).
  Agora pula o frame com Log_w. Override em Tools/overrides/Effects.c/functions/Effects_createTextures.c.
- SUSPEITA NAO CONFIRMADA: Utility_writeExtraFiles grava os efeitos em "effects/BackXX" (literal), enquanto
  Effects_parseXml le "effects/Back<NN>/effects.xml" para cada cenario. Ou seja, as pastas Back01..Back10 podem
  nao receber os frames. Precisa checar a lista real de pastas de efeitos nos assets do jogo.
- Pendente: log do PPSSPP (ou data/log.txt) e o endereco do crash, para confirmar a causa.

## TODOs eliminados (lote 1)
- `Character.isWhitespace` (10 ocorrencias: BitmapTextRenderer.c x2, DacParser.c x4, DacParser_2.c x1,
  ExtrasParser.c x3) trocado por `Character_isWhitespace` ja existente em PORT_C/include/java_lang.h.
  O argumento vem do `Str_charAt(var, p)` da mesma funcao (var = o `n = Str_len(var)` logo acima).
- Sintaxe checada com gcc -fsyntax-only (BitmapTextRenderer, DacParser, DacParser_2, ExtrasParser): 0 erros.
- ATENCAO: estas edicoes estao so no PORT_C. Se o j2c.py regenerar, o marcador volta. Para tornar permanente,
  o j2c.py precisa preservar os argumentos de "Java boxed static API" e mapear Character.isWhitespace.
- Contagem: 2846 -> 2836 J2C_TODO.

## Correcoes de build (CI: Android NDK e Dreamcast/KOS)
- SagaCarouselView.c (onTouchEvent, case 2): declaracao logo apos label -> bloco com chaves. Erro "expected expression".
- Labels de case seguidos de declaracao (TCBManajer.c e TCBMan_2.c, 10 ocorrencias): "case N: ;" (instrucao vazia, valida em C99).
- Tools/j2c.py: a regeneracao agora emite a instrucao vazia (funcao case_stmts) antes de declaracao no primeiro
  statement de um case, nos dois emissores de switch (switch normal e switch sobre string). Sem isso o PORT_C
  regenerado voltaria a quebrar o build. Regex testada contra declaracoes e statements reais.
- platform_host.c (Dreamcast): KOS define __DREAMCAST__ / _arch_dreamcast, nao __dreamcast__. Macro AP_DC aceita as tres.
- Makefile.sdl + build.yml: EXTRA_CF e matriz gles2/gles1 no sdl-linux (-DTCB_GLES1 para o caminho ES 1.1).

## Pendente
- Dialogs do WifiSearch (ProgressDialog.setTitle/setProgressStyle/setOnCancelListener): NAO aplicado. O ui_root.c
  do origin mudou (ProgressDialog_setMessage e tratamento de tecla reescritos), entao a implementacao precisa ser
  refeita sobre a versao atual. Os marcadores J2C_TODO continuam no WifiSearch.c.
- Verificacao: sintaxe checada no host (gcc -fsyntax-only). Nao compilado no NDK, no KOS nem no PSP.
