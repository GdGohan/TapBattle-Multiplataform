# JavaME: celulares antigos com Java

**Status:** testado no PC, com as classes do JAR final. Ainda não testado num celular.

Versão reduzida, feita do zero para celulares com MIDP 2.0 e CLDC 1.1. Usa os desenhos, os golpes e os sons do jogo original.

**Tem:** 13 lutadores, arcade, Versus contra a CPU, treino, energia, golpe final, choque de raios, defesa e recorde salvo.
**Não tem:** cartas, história, loja, transformações, rede, música e os outros cenários.

## Montar

Precisa de Python com Pillow, um JDK (8 a 25) e a pasta `assets` do jogo. O JAR leva dados do jogo, por isso não é feito no GitHub.

    python projeto/platforms/javame/montar.py caminho/assets --jdk "D:/Program Files/Java/jdk-18.0.2.1"

O resultado fica em `build-javame`:

| Arquivo | Tela do celular | Tamanho |
|---|---|---|
| `TapBattle-240.jar` | 240x320 ou 320x240 | 597 KB |
| `TapBattle-176.jar` | 176x208 ou 176x220 | 375 KB |
| `TapBattle-128.jar` | 128x160, sem som | 211 KB |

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

## Arquivos

- `src/Fight.java`: as regras da luta. Só inteiros, sem criar objetos e sem desenhar, para servir também ao GBA.
- `src/Screen.java`: menus, desenho e botões.
- `recursos.py`: lê os `.pac` e gera as folhas de desenhos. Cada lutador usa 32 cores.
- `montar.py`: compila e converte as classes para o formato do CLDC.
- `pc/`: imitação do `javax.microedition`, para compilar e testar no PC.
