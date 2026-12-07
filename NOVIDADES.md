# O que esta versão tem de novo

Comparação com o *Dragon Ball Tap Battle* de 2013, feita a partir do código dos dois jogos. O código do original está em
[Ramasticly/Tap-Battle-PSP](https://github.com/Ramasticly/Tap-Battle-PSP/tree/HEAD/original/java).

**O original já tinha:** batalha em três dificuldades, treino, ranking, cartas, esferas do dragão, paredes que quebram e luta por Bluetooth.

**O que saiu:** o ranking não está mais no menu. No lugar dele entrou o Versus contra a CPU.

Na coluna **Onde**:

- **Todos:** Android e ports em C.
- **Ports:** só nos ports em C.
- **Android:** só no APK original em Java; nos ports ainda não funciona.
- **Todos, sem teste:** o código está nos ports, mas ainda não foi testado neles.

## Modos de jogo

| Novidade | O que faz | Onde |
|---|---|---|
| Versus contra a CPU | Luta avulsa, com escolha do adversário, do cenário e da música | Todos |
| Equipe | De 1 contra 1 até 5 contra 5, no Versus e no Treino. Troca tocando no ícone do personagem | Todos, sem teste |
| Torneio | Chave de 4, 8 ou 16 lutadores, conforme a dificuldade | Todos, e JavaME com M3G |
| Mission 100 | 100 lutas seguidas, cada vez mais difíceis, com recorde salvo | Todos, e JavaME com M3G |
| Eventos | Séries de lutas com data de início e fim e prêmio em Zeni | Todos |
| História | Sagas e episódios com diálogos, vozes e vídeos, inclusive no meio da luta | Todos, sem teste |
| Introdução | Tour guiado antes do título | Todos, sem teste |

## Lutadores

| Novidade | O que faz | Onde |
|---|---|---|
| Transformações | O personagem vira outro durante a luta, sem tela de carregamento, e volta ao original no fim da luta | Todos |
| Combos próprios | Sequências de botões por personagem, em arquivo de texto | Todos |
| Roupas e versões | Várias versões do mesmo personagem | Todos, sem teste |
| Paletas | Cores alternativas, escolhidas antes da luta | Todos |
| Troca de lado | Um golpe pode trocar os personagens dos dois jogadores | Todos, sem teste |
| Personagens novos | Basta copiar os arquivos para a pasta do jogo | Todos |
| Personagens de MUGEN | Conversor em desenvolvimento ([como usar](base/assets/info/MUGEN.md)) | Ports |

## Cenários e efeitos

| Novidade | O que faz | Onde |
|---|---|---|
| Paredes ajustáveis | No original a parede já quebrava. Agora dá para definir, por cenário, onde ela fica, quanto aguenta e quantas vezes quebra | Todos |
| Cenário que muda | Um golpe pode trocar o cenário da luta | Todos, sem teste |
| Sombra | Encolhe quando o lutador pula ou voa | Todos |
| Clima | Efeitos animados na frente do cenário | Todos, sem teste |
| Zoom da câmera | Ajustável por arquivo | Todos, sem teste |
| Cenas de golpe | Animações em XML e vídeos durante a luta | Todos, sem teste |
| Texturas animadas | GIF e APNG dentro dos personagens e cenários | Todos, sem teste no jogo |
| Texturas de vídeo | MP4 e WebM (com transparência) como textura | Android, PC, macOS, iOS e iOS 3, sem teste no jogo |
| Modelos 3D | OBJ dentro dos personagens e cenários | Android |
| Câmera no cenário | A imagem da câmera vira o fundo da luta | Ports |
| Arena no mundo | A luta fica distante (lutadores longe, arena pequena no mundo), média ou grande, e você a acompanha girando o aparelho ou a cabeça | Android, iOS e OpenXR, sem teste em aparelho |
| VR e 3D | Óculos de celular, TV 3D, OpenXR e a tela do 3DS | Ports |

## Menus, loja e som

| Novidade | O que faz | Onde |
|---|---|---|
| Zeni e loja | Desbloqueia personagens e cartas, com bônus diário | Todos |
| Loja online | Baixa personagens novos | Android, PC e iOS |
| Teclado próprio na tela | O IP e a porta do multiplayer manual usam um teclado do próprio jogo (toque, mouse, direcional + confirmar), igual em todos os ports e no Android | Todos, testado só no PC |
| Carregador de mods | Tela antes do jogo com os mods da pasta `Mods/`, cada um com nome, autor e ícone (fundo e ícone padrão do PSP) | Android e ports, sem teste em aparelho |
| Seleção de personagens | Posição dos ícones editável, com [editor visual](base/assets/Config/select/editor_layout_selecao.html) | Todos |
| Sala de música | Toca as trilhas do jogo | Todos |
| Música da luta | Escolha com prévia antes da batalha | Todos |
| Banner de notícias | Imagem no menu, baixada da internet | Todos (consoles mostram um arquivo local) |
| Idiomas | Aceita arquivos em português, inglês e espanhol | Todos, sem teste |

## Controles e rede

| Novidade | O que faz | Onde |
|---|---|---|
| Controle e teclado | Jogam a luta, os menus e os minijogos | Todos |
| Luta em rede local | Dois aparelhos na mesma rede | Todos, menos o navegador |
| Dados iguais na rede | Só valem os personagens e cartas idênticos nos dois aparelhos (compara o conteúdo, não só o nome). O aparelho mais fraco é a referência (empate: quem criou a sala) e o outro usa as opções de simulação dele (parede, limite do cenário, transformação, troca de lado) durante a conexão | Android e ports em C, menos JavaME (rede própria); os dois aparelhos precisam ter esta versão |
| Dois jogadores no JavaME | Bluetooth ou Wi-Fi, nas duas versões | JavaME, sem teste em celular |
| Lobby online | Lista de jogadores e convites | Android |

## Para quem faz mods

- As opções ficam em arquivos de texto na pasta `Config`. Não é preciso recompilar. A lista está em [`base/assets/info/README.md`](base/assets/info/README.md).
- Modelo pronto: a pasta `base/` (mod de conteúdo base/exemplo). Cada mod é uma pasta em `Mods/<nome>/`, com `mod.ini` e `mod_icon.png` na raiz e os dados em `assets/`, no mesmo formato da pasta de dados (veja [`base/assets/info/README.md`](base/assets/info/README.md#carregador-de-mods)).
- Os personagens podem ser lidos de `.pac`, de uma pasta ou de um ZIP.
- O app Android abre e remonta os arquivos do jogo (`.pac`, `.dac`, `.spr`, `.cnv`) e tem menu de depuração.
- O mesmo código roda em 15 plataformas, e há duas versões para celulares com JavaME: a original de 2013 em M3G e uma reduzida. Veja a tabela no [`README.md`](README.md#plataformas).
