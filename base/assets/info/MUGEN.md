# Personagens de MUGEN

`projeto/Tools/mugen_convert.py` transforma um personagem de MUGEN 1.0 ou 1.1 em um personagem do jogo. Precisa de Python 3 com Pillow.

```
python projeto/Tools/mugen_convert.py "PASTA/Personagem.def" SAIDA
```

| Pasta criada | Para | Texturas |
|---|---|---|
| `SAIDA/highmem` | PC, Android, Switch, Wii U | PNG, sprites ampliados quando cabem |
| `SAIDA/lowmem` | PSP, PS2, 3DS e outros com pouca memória | paleta de 8 bits, menos quadros e golpes |

Copie o conteúdo da pasta escolhida para a pasta de dados do jogo (`assets`, ou `files` se ela existir). O número do personagem é o próximo livre; não pode haver buraco na numeração.

O personagem novo começa bloqueado. Para liberar o número 13, acrescente a linha `13:1` em `Config/CharUnlocked.sav`.

| Opção | O que faz |
|---|---|
| `--id 13` | escolhe o número do personagem |
| `--name "Goku"` | troca o nome mostrado |
| `--install` | copia a versão highmem para a pasta de dados e já libera o personagem |
| `--poses arquivo.txt` | troca a animação de um golpe do jogo (veja abaixo) |
| `--game PASTA` | pasta que tem `assets/char00.pac` |

## O que vem do MUGEN

- **Sprites** (`.sff` v1 e v2), paleta (`.act`), animações (`.air`), retrato e sons (`.snd`).
- **Golpes e combos** (`.cmd` e `.cns`): comando, animação, área de acerto, dano, reação do oponente, avanço, custo e de quais golpes cada um cancela.

Os golpes ficam em `Config/combos/charNN.ini`, lido pelo ComboEngine. Dá para editar no Bloco de Notas: o arquivo é relido a cada luta.

## O que vem do jogo

Corrida, defesa, explosões, vida e as escolhas da CPU são do `char00`. A tabela de golpes (normais, especiais, supremos e projéteis) é refeita com os golpes do
personagem, e a CPU usa a mesma tabela. Só continua a animação do `char00` quando o personagem não tem um golpe equivalente. O jogo não executa o código do MUGEN: transformações, barras próprias, ajudantes, arremessos com cena e variáveis não funcionam.

## Botões

O MUGEN tem seis botões de golpe; o jogo tem um de ataque (`A`) e os extras (`B1`, `B2`).

- **Perto do oponente**, `A` dá o golpe fraco do personagem, e apertar de novo segue a sequência que ele permite. **Longe**, `A` continua sendo a investida do jogo.
- **Especiais** usam o movimento original mais `A`. Se dois golpes têm o mesmo movimento, o segundo usa `B1` e o terceiro `B2`.
- **Especial que era um botão sozinho** vira direção + `A`.

O comentário acima de cada golpe no `.ini` mostra o comando original.

## Formato de `Config/combos/charNN.ini`

```
[sequencia 200 > 250]
input=A          ; D, DF, F, A = baixo, diagonal, frente, ataque
ano=346          ; animação
type=20          ; linha da tabela de golpes: 20 corpo a corpo, 21 em diante golpes com projétil, 9 e 10 supremo
when=cancel      ; neutral, cancel ou any
from=343         ; animações de onde pode cancelar
near=130         ; distância máxima, em pixels
flash=0          ; cancela sem a pausa com clarão
cost=100         ; gasto da barra
```

`Config/combos/combo.ini` vale para todos os personagens. A lista completa de chaves está no começo de `java/ComboEngine.java`.

## Trocar a animação de um golpe do jogo

Cada linha do arquivo de `--poses` é `número do golpe = ação do .air`:

```
51 = 3000
```

| Número | Golpe do jogo |
|---|---|
| 0 | parado |
| 14, 15 | entrada e vitória |
| 27, 29 a 39 | socos, chutes e investidas |
| 40, 41 | disparo de energia |
| 44, 45, 46, 55, 59 | artes corpo a corpo |
| 51, 57 | raio supremo |
| 61, 62 | supremo de duas barras |
| 84 a 86 | carregar energia |
