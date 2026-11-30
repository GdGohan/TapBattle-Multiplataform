# Rodada 8 — texturas, áudio, desempenho, PC

## Bugs corrigidos (causa raiz)
1. **Utility_InttoString ignorava a largura** (devolvia "0" em vez de "000"). Quebrava nomes como se_000.ogg, bgm_00.ogg, cardNNN. (PORT_C/Utility.c)
2. **BGM nunca tocava**: MediaPlayer_setDataSourceFdParts era um stub vazio. Agora MediaPlayer_setDataSourceAsset reabre o OGG do asset (AssetFileDescriptor ganhou `path`). Corrigido em SoundEffect.c (playBgm/playBgm2), Screen.c, StoryMode.c.
3. **SoundEffect_load não criava SoundPool**: agora decodifica se_NN.ogg em PCM (SoundPool_loadFd) e preenche soundPoolMap como no Java (com fallback "_0"->"_").
4. **setOnCompletionListener(self)** passava o objeto como ponteiro de função (crash ao fim da faixa): agora NULL (onCompletion() é vazio no Java).

## Desempenho
- Log em buffer (antes: printf + fopen/fclose no Memory Stick por mensagem); tags ruidosas filtradas (Era *, write ls, tasks, frame).
- Clock 333 MHz (scePowerSetClockFrequency) — o padrão é 222.
- Texturas swizzled + cache de bind (menos estado de GU por draw).
- Texturas 100% transparentes não ocupam RAM (11 de 41 no início).

## PC (host)
- HOST_PAD="60-62:CROSS;100-140:RIGHT+CROSS" injeta botões por quadro.
- HOST_WAV=saida.wav grava o áudio do mixer e imprime pico/RMS por segundo.
- Relatório psp_equiv (RAM equivalente ao PSP) por quadro.

## Pendências
- RAM: ~33 MB equivalentes no menu (texturas 4444 ~13 MB + dados ~19 MB). PSP-1000 (32 MB) não comporta; PSP-2000+/PPSSPP sim.
- Não testado em PSP real/PPSSPP. Batalha/escolha de personagem ainda não exercitadas.

## Rodada 8b (após teste no PPSSPP)
- **Logo cortado/listrado**: o swizzle usava texturas < 8 texels (ex.: 1x1 branco) com memória não inicializada. Agora só faz swizzle se largura >= 8 e altura múltipla de 8 (validado numericamente contra o endereçamento do GE).
- **Crash em TCBManajer_SetString** (escrita perto de NULL): `J2C_NEWARR` devolvia NULL por falta de memória. Agora o texto é pulado, e `ap_oom_report` registra no log o tamanho pedido e a memória livre.
- **Vazamento**: os bytes do .pac lidos em `GameData_Init` nunca eram liberados (Java deixava para o GC), ~7 MB. Agora liberados (validado com ASan).
- Thread de áudio com pilha de 256 KB (o stb_vorbis usa alloca; 64 KB era pouco) e erros de áudio no log.
- Log do SetLoad mostra o maior bloco livre.
