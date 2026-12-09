# JavaME com M3G: o jogo original

**Status:** testado no PC, com as classes do JAR final e um desenho por software que imita o M3G. Ainda não testado num celular.

É o motor de 2013 (`TCBManajer` e os outros de [Tap-Battle-PSP](https://github.com/Ramasticly/Tap-Battle-PSP)), com a parte do Android trocada por MIDP 2.1 e M3G (JSR-184).
O visual é o mesmo do jogo: menus, abertura, cartas, golpes finais, choque de poderes e textos.

Para celulares sem M3G, use a versão reduzida em `../javame`.

## O que o celular precisa

- MIDP 2.0 ou 2.1, CLDC 1.1 e M3G (JSR-184).
- JAR de 5,6 MB, ou cerca de 6,4 MB com as imagens das cartas (o do CI): o celular precisa aceitar um JAR desse tamanho.
- Memória: cerca de 3 MB para o jogo e 4 MB para as texturas na luta. Se o celular guarda as texturas em 32 bits, elas passam de 17 MB.
- Funciona com tela deitada ou em pé (o jogo gira), e com textura máxima de 256 (o texto é reduzido pela metade).

## Montar

    python projeto/platforms/javame-m3g/montar.py caminho/assets --jdk "D:/Program Files/Java/jdk-18.0.2.1"

Se o mod trouxer só `.pac` prontos em `assets/` (sem `Dump/`), nada muda: os arquivos são usados como estão e o jar não entra.

O montador aceita `--mod-assets caminho/para/assets-do-mod`. Assim ele gera variantes independentes `*-base.jar`/`*-mod.jar` (e os respectivos `.jad`); o JAR base nunca referencia recursos do mod.

Se o mod trouxer o **Dump do jogo** (`assets/Dump/<pack>/...` ou `Dump/<pack>/...` ao lado de `assets/`),
o montador compila cada pack em `.pac` com o `PacTool.jar` antes de gerar os recursos. O PAC compilado substitui o temporário de mesmo nome em `assets/`.
Para a pasta base, use `assets/Dump/<pack>/...`. Não precisa distribuir `.pac` pronto.
Compile o jar uma vez com `python projeto/Tools/pac_tool/build.py` (precisa de JDK) e passe outro caminho com `--pac-tool`
ou `$PAC_TOOL`, se quiser. Sem o jar, só Dump já binário é aceito. Para converter/checar à parte:

    python projeto/platforms/javame/preparar_dump.py --assets-root Mods --output-root build-mods
    java -jar projeto/Tools/pac_tool/build/PacTool.jar check caminho/gamedata.pac

Detalhes em [`../../Tools/pac_tool/README.md`](../../Tools/pac_tool/README.md).

O resultado fica em `build-javame-m3g` (fora do Git, porque leva dados do jogo). O ícone (`icon.png`, 48x48) é o mesmo da versão reduzida: o logo sobre o primeiro cenário.

No GitHub, o job `javame` sempre compila e verifica o código. O JAR só sai quando o workflow recebe `assets_zip_url` (artefato `TCB-JavaME-M3G`), e já vem com `--cartas`.

| Opção | Efeito |
|---|---|
| `--chars 0,4,5` | só esses lutadores, para um JAR menor (sem a opção, entram todos os `charNN.pac` da pasta) |
| `--cartas` | inclui as imagens das cartas (o JAR fica bem maior) |
| `--escala 1` | texturas inteiras, até 512; o padrão (2) usa metade e serve para qualquer celular |
| `--so-codigo` | recompila e reaproveita os dados já convertidos |

## Jogar no PC

    java -Dmidlet=Jogo -cp "build-javame-m3g/pc;build-javame-m3g/TapBattle-M3G.jar" javax.microedition.lcdui.Emu 320x240

## Controles

| Tecla | Menus | Luta |
|---|---|---|
| direcional, 2 4 6 8 | move o cursor | direcional do jogo |
| 5 ou OK | toca onde está o cursor | ataque |
| 7, 9, *, # | | os outros botões do jogo |
| 0 | | o rosto do personagem |
| tecla de voltar | voltar | pausa |

Na luta, cada tecla de botão também vale um toque nos painéis do choque e da disputa de poder. Em celular com tela de toque, o toque funciona normalmente.
O jogo começa com o controle de botões. A opção do jogo troca para o toque livre.

## Torneio e Mission 100

Os dois modos da versão GdGohan (`java/ExtraModes.java`) entram antes do arcade: Batalha, toque na tela de explicação e um menu pede Arcade, Torneio ou Mission 100. O mesmo menu liga e desliga o desenho do gamepad na tela (**Botões na tela**); o toque e as teclas continuam funcionando.
As regras são as mesmas: chave de 4, 8 ou 16 lutadores conforme a dificuldade; 100 lutas seguidas, com o rival mais forte a cada 10. Antes de cada luta aparece a chave ou o rival.
As telas novas ficam em `src/Modos.java`, desenhadas em M3G. O recorde do Mission 100 fica no RMS (`tcbm100`).
Ficam de fora o modo História da versão GdGohan (precisa de vídeo e de roteiros do usuário), os Eventos e o modo Equipe.

## Dois jogadores

A opção de Bluetooth do jogo original voltou a funcionar, por Bluetooth ou Wi-Fi (veja [`../rede-jme/README.md`](../rede-jme/README.md)). Os JARs podem ter listas de lutadores diferentes: ao conectar, os dois ficam só com os comuns (essa troca ainda não foi testada na versão M3G).
Não conversa com a versão Android. No PC, a luta com duas cópias foi testada só pela imitação do Bluetooth.

## Diferenças do Android

- Sem loja, jogo pela internet e download de dados: o jogo pula essa etapa ao abrir.
- O save inicial é o `save.bin` da pasta `assets`. O save fica na memória do celular (RMS).
- As músicas são MIDI, transcritas dos `.ogg` por `../javame/musica.c` (cerca de 2 KB cada). Os sons e as vozes são WAV de 8 kHz.
- As texturas viram imagens de 256 cores (`dados.py`).

## Arquivos

- `motor/`: o jogo de 2013, com poucas mudanças marcadas em português.
- `src/Graphics2D.java`: o desenho do jogo em M3G, em lotes de até 64 retângulos.
- `src/Screen.java`: tela, teclas, toque e o ritmo de 60 passos por segundo.
- `src/Apoio.java`: o que o CLDC não tem (`split`, `atan2`, texto em Shift_JIS) e partes do Android que o jogo chama.
- `src/BluetoothManajer.java`: a partida de dois jogadores sobre `../rede-jme`.
- `src/Modos.java`: Torneio, Mission 100 e a opção do gamepad.
- `pc/`: imitação do M3G para testar no PC.
