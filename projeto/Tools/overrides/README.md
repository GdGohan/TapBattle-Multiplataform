# Tools/overrides — adaptações explícitas pós-tradução

O `j2c.py` é a origem do código da `PORT_C`. O que ele ainda não sabe gerar, ou o que precisa de
comportamento diferente no PSP, fica registrado aqui, por arquivo gerado, e é reaplicado a cada
tradução por `Tools/regen_port.py` (etapa `port_overrides.py apply`). Não edite a `PORT_C` à mão:
a edição some na próxima tradução.

## Formato

```
Tools/overrides/<arquivo gerado>/
    functions/<Funcao>.c   função inteira (com o comentário que a precede). Substitui a gerada de
                           mesmo nome; se ela não existir, entra no topo do arquivo (com protótipo).
    edits.json             {"prelude": "...",              inserido após #include "j2c_all.h"
                            "replace": [[velho, novo]],    troca exata; falha se `velho` não existir
                            "struct_fields": ["..."],      campos no fim do typedef struct (.h)
                            "append": ["..."]}             linhas antes do #endif final (.h)
```

## Origem (rodada 11)

* As 187 funções em `functions/` foram extraídas da `PORT_C` da rodada 10 por
  `port_classify.py` + `port_overrides.py extract`: são as que tinham correção manual
  ("manual"), auxiliares escritas à mão ("extra") ou diferença sem sinal claro ("regen?",
  mantidas por segurança). As funções em que o tradutor atual gera algo melhor que a cópia antiga
  ("regen", 148) e os conflitos (só Bluetooth) NÃO foram copiadas.
* Para reduzir esta pasta: corrija o tradutor, apague o override, rode `regen_port.py --out <tmp>`,
  compile e compare.

## Adaptações com motivo específico

| Arquivo | Adaptação | Motivo |
|---|---|---|
| `WhiteBallController.c` | `use = true` quando `!ap_plat_has_touch()`; clique e desenho na escala da tela | PSP, PS2 e Dreamcast não têm toque: o cursor dos menus fica sempre visível (o Java o escondia até o controle ser mexido e a cada toque real). |
| `NewMenu.c/.h` | `IdentityHashMap` → `J2CMap` nas 4 globais; catálogo, cópias de vetores, cores e fonte dos textos | As funções do `NewMenu` (overrides) usam a API `J2CMap`; o `IdentityHashMap` do shim compara por ponteiro do mesmo jeito. |
| `TCBManajer.c` | prelúdio: `TCBManajer_pspOffline`, `gamepadInputActive`, includes | Boot sem a descarga/consultas HTTP e estado da entrada por controle no PSP. |
| `ExtraModes.c` | prelúdio: estado do `Random` (xorshift32) | `java.util.Random` mínimo usado pelos auxiliares `rnd*`. |
| `GamepadInput.c` | `GamepadInput_MAX_KEYCODE 330` | `KeyEvent.getMaxKeyCode()` do Android (o array tinha 1 posição). |
| `Utility.c` | `Utility_InttoString`, `Utility_getBytes`, `Utility_assetExists` | Largura de `InttoString` (se_000/bgm_00), EOF de `getBytes`, `assets.open().close()` com exceção → `false`. |
| `Utility.c` | `Utility_battleCursor` | Mostra o cursor na luta quando os botões somem da tela, em aparelhos sem toque. |
| `TCBManajer.c` | `TCBManajer_applyGamepadButtons`, `TCBManajer_Game10` | START vale fora da luta; L toca no ícone do personagem; painéis da colisão pelo botão de ataque ou de ki (`Utility.panelHit`). |
| `AndroidGLView.c` | `SmapStart`, `StoreStart`, `BluetoothStart` | Abriam Activities do Android: a tela ficava preta. Agora usam `PortMenu.java` (sala de música e loja) e `WifiSearch`. |
| `NetFile.c` | todas | Liga os downloads da loja online (`java/OnlineStore.java`) ao `src/tcb_http.c`. |
| `touhouflowerstap.c` | `countCharFiles` | Personagem substituído (em `files` e em `assets`) conta uma vez. |
| `NewsData.c` | `drawBanner`, `drawUpdate` | Baixa o banner do `news.ini` numa thread (`src/tcb_http.c`), sem travar o jogo. |
| `Stereo.c` | todas as funções | Profundidade por camada (VR/3D) e câmera no cenário: `gles_stereo.c` e `tcb_camera.c`. |
| `SoundEffect.c` | `SoundEffect_load`, `playBgm*`, `MPControl*` | `SoundPool` real, `setDataSource` por asset, espera de vídeo sem laço ocupado. |

Menus de cenário e música: `MenuKit`, `MenuSkin`, `OutlineText`, `Backdrop`, `ImageLoader`, `EqView`, `Row`, `TrackAdapter`, `Screen*`, `Carousel*`, `Chevron`,
`Overlay`, `Gate` e `Picker` usam o toolkit de UI dos ports. `Palette.c` cria o `slot`. Não reaplique só o override de `MenuKit.c` sobre um arquivo já corrigido: ele
duplica a função `mk_grad`.

Também: `PortMenu.c` e `OnlineStore.c` (só `edits.json`) corrigem a direção da rolagem de `ScrollView`/`HorizontalScrollView`; `NetFile_saveIcon` grava o ícone da loja.

`Picker.c` e `Picker_anon5.c`: escolha de roupa e paleta antes da luta.
