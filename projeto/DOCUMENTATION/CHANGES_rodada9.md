# Rodada 9 — reaplica a rodada 8 (que não estava no zip v3) + medições

O `CHANGES_rodada8.md` do zip v3 descrevia correções que **não estavam no código**. Esta rodada as reaplica,
verifica cada uma e corrige o que faltava.

## Áudio (causa: não era RAM)
1. `Utility_InttoString` ignorava a largura (`se_0` em vez de `se_000`, `bgm_0` em vez de `bgm_00`): os .ogg não eram achados.
2. BGM nunca tocava: `MediaPlayer_setDataSourceFdParts` era um stub que devolvia `false`. Novo
   `MediaPlayer_setDataSourceAsset` (reabre o arquivo pelo `path` guardado em `AssetFileDescriptor`). Corrigido em
   `SoundEffect.c` (playBgm/playBgm2), `Screen.c` e `StoryMode.c`.
3. `SoundEffect_load` só abria e fechava o arquivo: agora cria `SoundPool` + `soundPoolMap` como no Java
   (id = número do nome; fallback `_0` -> `_`). Retorna `-1` em falha, como o Java.
4. `setOnCompletionListener(self)` passava o objeto como ponteiro de função (crash no fim da faixa): agora `NULL`.
5. Thread de áudio com pilha de 256 KB (stb_vorbis usa alloca; 64 KB era pouco).

## Desempenho (suspeitas do 2 fps — NÃO medido em PSP/PPSSPP)
- Log em buffer (antes: `fopen`/`fclose` no Memory Stick por mensagem); descarrega a cada ~500 ms, com buffer cheio e ao sair.
  Tags ruidosas filtradas (`Era *`, `write ls`, `tasks`). OOM agora vai para o log.txt.
- Clock 333 MHz (`scePowerSetClockFrequency`; o padrão é 222).
- Texturas 4444 em layout swizzled (validado numericamente contra o algoritmo do PSPSDK) e cache de bind.
- Texturas 100% transparentes não ocupam RAM e seus draws são pulados.

## Memória
- `.pac` lido em `GameData_Init2` agora é liberado após decodificar (e o buffer original, após descriptografar). Medido no PC:
  pico 7,5 MB -> 5,4 MB estáveis.
- `TCBManajer_SetString`: se `J2C_NEWARR` falhar, o texto é pulado (antes: escrita perto de NULL).

## Medições no PC (32 bits + ASan, 240–420 quadros, título)
- Nenhum erro de memória do ASan. Vazamentos só ao sair (sem coletor de lixo).
- Crescimento em regime: ~8 bytes/quadro (≈1 bloco/quadro). Batalha e seleção de personagem NÃO foram exercitadas.
- Teste de áudio (`HOST_AUDIO_TEST=1`): InttoString, SoundEffect_load, SE e BGM audíveis no mixer — todos OK.

## Não feito
- **Não há coletor de lixo.** `j2c_memory` só rastreia; objetos Java convertidos continuam sem ser liberados.
- Sem validação em PSP real/PPSSPP: fps e uso de RAM reais ainda precisam ser medidos (veja log.txt).
- `test_all`, `test_system` e `test_ui` não compilam (Uri/Toast retornam ponteiro, os testes esperam struct) — já era assim no v3.

## Rodada 10
- **Textura (v4)**: `tex_image_bitmap_direct` (gles_core.c) nao preenchia `x->img`; o UV virava 0/0 = NaN e as texturas saiam ilegiveis (PC: tela preta). Agora `x->img = image; x->img.data = NULL; x->grid = NULL;`.
- **Confronto de botoes (batalha)**: tarefa 625 do TCBManajer.c aceita o controle: X/QUADRADO = botao normal (+1), BOLA/TRIANGULO = botao especial (+2); cada apertada acerta um botao. Toque continua valendo. `AP_padConsume` em view.c.
- **PC**: rasterizador por varredura (test/host_game.c), janela Win32+waveOut+teclado/mouse (test/win_layer.h), build mingw (ap_win_compat.h, winsock em jdk_shim.h), HOST_PAD para entrada por script.
