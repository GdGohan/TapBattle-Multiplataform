# Rodada 11 - correcoes

Os caminhos em cada pasta seguem a arvore do projeto (copie por cima).

## Renderizacao
- test/host_game.c tri(): quociente -w/A limitado a +-1e6 antes de (int); antes estourava com A~1e-9 (aresta horizontal) e descartava linhas do triangulo (cunha faltando no titulo e em outras texturas).

## Travas / crashes
- ExtraModes_toInt: reimplementado (Integer.parseInt com trim/remocao de espacos); antes strtol(NULL).
- ExtraModes_showModeMenu/showFightCard/showIntro: sem UI (dialogos Android nao existem no port em C) seguem no modo normal em vez de esperar pauseGame para sempre.
- SoundEffect_ensureVoices: Thread_new((Task)audioThread_run, audio_thread[i]); antes passava o objeto como funcao (SIGSEGV).
- concurrent.c thr_tramp: ignora thread sem funcao (Runnable nao traduzido).
- Utility_checkFile: tambem procura em assets quando AndroidData_assets (char*.pac); antes cstatusCount=0 e % cstatusCount dividia por zero.
- touhouflowerstap_countCharFilesInAssets: isPriv -> AndroidData_privatem || AndroidData_assets; antes totalchars=0 e bCharIndex vazio (SIGFPE ao trocar de personagem).
- TCBManajer_InitCard: guarda contra pGameData->piGameDataYSize NULL (mitigacao do crash do PSP; a causa - gamedata.pac nao carregado - NAO foi confirmada).

## TODOs
- Integer/Long.MIN_VALUE -> INT32_MIN/INT64_MIN (todo o PORT_C).
- NewMenu: IdentityHashMap -> J2CMap por ponteiro; J2CMap_remove corrigido (realoca o cluster).
- ExtraModes: Random (xorshift) e Collections.shuffle.
- Link.flag4: decomposto em spawnPos/xy/mpt; DacWriterCore_2 usa Link_flag4().
- SoundEffect: hasSe/hasBg/hasBgSe -> VideoIndex_has*.
- GamepadInput: array de teclas com 331 posicoes (antes 1).

## PC
- Janela com escala inteira automatica (maior que cabe em 90% da area util); redimensionavel com letterbox (barras pretas) e mouse mapeado pela area do jogo; tamanho minimo 240x136. HOST_SCALE=N forca a escala.
- Icone: res/tcb.ico (de SAVE2.PNG) embutido via windres + WM_SETICON. Makefile.win atualizado.
- Resolucao interna continua 480x272.

## Harness
- HOST_TAP="quadro:x:y[:duracao];..." (toque por script), HOST_TRACE_SHOTS=1, HOST_TRACE_TAP=1.

## Nao verificado
- tcb_pc.exe compilou (mingw), mas nao foi executado (sem Wine): janela/ícone/letterbox nao testados.
- Nenhum teste no PSP/PPSSPP.
