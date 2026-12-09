# JavaME: celulares antigos com Java

**Status:** testado no PC, com as classes do JAR final. Ainda não testado num celular.

Versão reduzida, feita do zero para celulares com MIDP 2.0 e CLDC 1.1. Usa os desenhos, os golpes e os sons do jogo original. Para celulares com M3G existe a versão completa, em `../javame-m3g`.

**Tem:** todos os lutadores da pasta (cada `charNN.pac`, sem limite fixo; a tela de escolha rola), arcade, Versus contra a CPU, dois jogadores por Bluetooth ou Wi-Fi, treino, energia, golpe final, choque de raios, defesa, recorde salvo e música na luta.
**Não tem:** cartas, história, loja, transformações, as outras músicas e os outros cenários.

## Montar

Precisa de Python com Pillow, um JDK (8 a 25) e a pasta `assets` do jogo. O JAR leva dados do jogo, por isso o GitHub só o monta quando o workflow recebe `assets_zip_url` (artefato `TCB-JavaME`).

    python projeto/platforms/javame/montar.py caminho/assets --jdk "D:/Program Files/Java/jdk-18.0.2.1"

O montador aceita `--mod-assets caminho/para/assets-do-mod`. Assim ele gera variantes independentes `*-base.jar`/`*-mod.jar` (e os respectivos `.jad`); o JAR base nunca referencia recursos do mod.

### Mods com `.pac` prontos (sem Dump)

Um mod que traz os `.pac` direto em `assets/` (sem `Dump/`) funciona como sempre: os arquivos são lidos como
estão e não precisam do PacTool.jar. Dump é opcional pack a pack — pode misturar `gamedata.pac` pronto com
`Dump/char00/` para editar um personagem. Se houver `.pac` e `Dump/` com o **mesmo nome**, vale o Dump (igual ao
jogo, que compila o Dump e ignora o `.pac`), com um aviso.

### Mods com a pasta `Dump/` (modo Dump do jogo)

Um mod pode trazer os dados no formato que o modo Dump do jogo grava, em vez de `.pac` prontos:

```
meu-mod/assets/Dump/gamedata/000.cnv.txt, 000.dac.txt
meu-mod/assets/Dump/char00/000.bin.txt, 000.png
```

Também é aceito `meu-mod/Dump/<pack>/` ao lado de `meu-mod/assets/`. Esse layout serve para mods que mantêm PACs temporários ou vazios em `assets/` e as fontes editáveis em `Dump/`.

Esses arquivos são texto-fonte: quem compila para binário é o `PacBuilder` do jogo. Aqui quem compila é o **PacTool.jar**
(o mesmo código de `java/builder` + `java/extractor`, sem Android), gerado com:

    python projeto/Tools/pac_tool/build.py          # precisa de um JDK; cria projeto/Tools/pac_tool/build/PacTool.jar

Com o jar no lugar, o preparador JavaME compila o `Dump/` sozinho e deixa os PACs gerados substituírem os PACs de mesmo nome, inclusive placeholders com caixa diferente. Uma vista temporária de `assets/` leva os `.pac` gerados aos recursos; a pasta original não é alterada. Para apontar outro
jar, use `--pac-tool caminho/PacTool.jar` ou `$PAC_TOOL`.

Para conferir um mod antes de montar, ou converter uma pasta de Dump isolada:

    python projeto/platforms/javame/preparar_dump.py --assets-root Mods --output-root build-mods
    java -jar projeto/Tools/pac_tool/build/PacTool.jar check caminho/gamedata.pac

Sem o jar, só Dump **já binário** é aceito; com texto, o montador para e diz como compilar. Detalhes em
[`../../Tools/pac_tool/README.md`](../../Tools/pac_tool/README.md).

O resultado fica em `build-javame`:

| Arquivo | Tela do celular | Tamanho |
|---|---|---|
| `TapBattle-240.jar` | 240x320 ou 320x240 | 645 KB |
| `TapBattle-176.jar` | 176x208 ou 176x220 | 404 KB |
| `TapBattle-128.jar` | 128x160, só com a música | 231 KB |

Se o celular recusar pelo tamanho, escolha menos lutadores: `--chars 0,4,5`. Para instalar, copie o `.jar` (e o `.jad`, se o celular pedir).
No Android, ele abre no J2ME Loader.

## Jogar no PC

    java -cp "build-javame/pc;build-javame/TapBattle-240.jar" javax.microedition.lcdui.Emu 240x320

## Controles

| Tecla | Ação |
|---|---|
| 4 e 6 | andar |
| 2 | pular |
| 8 | defender |
| 5 | atacar. Repita para a sequência; de longe, avança até o rival |
| 8 + 5 | golpe forte |
| 7 | energia |
| 9 | golpe final, com a barra azul cheia |
| 1 | carregar (segure) |
| 0 | pausa |

O direcional também funciona. Em telas de toque aparecem quatro botões embaixo.

## Dois jogadores

Menu **2 jogadores**: um celular cria a partida e o outro entra (veja [`../rede-jme/README.md`](../rede-jme/README.md)). Cada um escolhe o seu lutador; quem criou é o jogador 1.
Os celulares trocam só os botões, com 3 quadros de atraso, e a luta anda no ritmo do mais lento. Os JARs podem ser diferentes (tela ou `--chars`): a escolha mostra só os lutadores que os dois têm.

## Arquivos

- `src/Fight.java`: as regras da luta. Só inteiros, sem criar objetos e sem desenhar, para servir também ao GBA.
- `src/Screen.java`: menus, desenho e botões.
- `src/Rede.java`: troca dos botões na partida de dois jogadores.
- `../rede-jme/`: telas e conexão Bluetooth e Wi-Fi.
- `recursos.py`: lê os `.pac` e gera as folhas de desenhos. Cada lutador usa 32 cores.
- `musica.c`: transcreve uma música `.ogg` do jogo para MIDI (melodia, baixo, acordes e bateria). O `bgm_03` vira `luta.mid`, de 4,6 KB.
  É uma aproximação automática, não a partitura: as notas batem com as da original (0,73 de semelhança, contra no máximo 0,30 em outro tom).
- `montar.py`: compila e converte as classes para o formato do CLDC.
- `pc/`: imitação do `javax.microedition`, para compilar e testar no PC.
