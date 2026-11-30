# Dados necessários para executar o jogo portado

O projeto e o EBOOT PSP estão compilados, mas o workspace entregue não contém os dados binários originais do jogo. A documentação `ASSETS/apk/assets/info/HDAT_JOGO.md` descreve `gamedata.pac`, porém não substitui o arquivo binário.

Para testar no PPSSPP, copie os PACs originais para:

```text
ms0:/PSP/GAME/TCB/assets/
```

Os nomes esperados pelo código incluem `common.pac`, `select0.pac`, `back.pac`, `bobj.pac`, `char.pac`, `chardemo.pac`, `charf.pac`, `effect.pac`, `demo_00.pac`, `demo_08.pac`, `font00.pac`, `card_preview.pac`, `gamedata.pac`, `text00.pac` e `card.pac`, além das variantes de idioma quando existirem. O carregador também pode procurar dados de slot no diretório de dados externo conforme a configuração Android original.

Não redistribua esses arquivos se eles forem protegidos por direitos autorais; use uma cópia obtida legalmente pelo proprietário do jogo.
