# HDAT do jogo — `gamedata.pac` (cnv, “dac” e bin)

> Baseado nos **dumps reais** `000_cnv.txt` e `001_dac.txt` do `gamedata.pac`, cruzados com o código (`TCBManajer.java`, `BinExtractor.java`, `PacExtractor.java`). Este documento cobre os **271 HDATs** do bin do jogo. O bin dos personagens está em `HDAT_PERSONAGEM.md`.

**Legenda:** **[C]** confirmado no código · **[D]** confirmado pelos valores do dump (texto de outra tabela, números que batem etc.) · **[~]** provável · **[?]** o engine atual não lê / não consegui descobrir.

---

## 1. O que existe dentro do `gamedata.pac`

| Arquivo do dump | O que realmente é |
|---|---|
| `000_cnv.txt` | **CNV vazio**: o conteúdo é só `CNV_TXT_ {` `}`. O `gamedata` não tem sprites próprios (as imagens ficam nos `charNN.pac`, `effect`, `bobj` etc.). |
| `001_dac.txt` | **É o BIN**, não um DAC. A primeira linha é `BIN_CNV_ {$COUNT: 271,`. O nome `.dac` vem do `PacExtractor`: para `gamedata.pac` (e `text00.pac`) ele usa `cnvType == 3`, e o `BinExtractor` grava a extensão `.dac.txt` quando `pastaFixa` é 0 ou 3. Um DAC de verdade começa com `DAC_ACT_ {` (animações). |

**Consequências práticas**

- O `gamedata` **não tem ACT/DAC de animação**: tudo o que ele guarda são tabelas (HDATs).
- Ao recompilar, o arquivo `*.dac.txt` do `gamedata`/`text00` é tratado como **bin** pelo `PacBuilder` (ele distingue pelo nome do pacote, não pela extensão).
- No dump, os HDATs `7, 44, 137, 138, 154` aparecem como **texto** (`$TXT`), o `43` como `$EXP_NEXT_LEVEL`, o `158` como `$DEF_CHARS`, o `161` como `$SOUND` e o `163` como `$INIT_CHAR_VALUES`. São apenas visões formatadas do extractor dos mesmos bytes (formatos explicados abaixo).
- Os HDATs **40, 139, 168 e 169** são vazios (`$RAW:null`): mantenha-os, a numeração depende deles.

## 2. Como o engine lê o bin do jogo

- Estrutura do arquivo `.bin` (igual para qualquer bin): `u16` quantidade de HDATs; para cada HDAT 8 bytes `{u32 posição, u16 COL, u16 ROW}`; depois os blocos. O tamanho do bloco é a diferença entre posições (`$SZ` no dump).
- O engine guarda cada bloco em `pGameData.piGameData` como **bytes sem sinal** e acessa por `piGameDataPos[N]`, `piGameDataXSize[N]` (COL) e `piGameDataYSize[N]` (ROW).
- **Valores de 8 bits:** `b[Pos + COL*linha + coluna]` (alguns com `(byte)` para ter sinal). **Valores de 16 bits (little-endian, com sinal):** `b[Pos + linha*2*COL + 2*k] | b[... + 1] << 8`.
- Como saber o tamanho de cada valor: compare `SZ` com `COL×ROW` (igual → 8 bits; o dobro → 16 bits).
- **Textos** (`HDAT 7, 44, 137, 138, 154`): para cada frase, `u16` **big-endian** com o tamanho e depois os bytes UTF-8 (ou Shift_JIS). O `ROW` é o número de frases.

## 3. Mapa dos 271 HDATs

| HDAT | Forma | Bits | Conteúdo | Conf. |
|---:|---|:--:|---|:--:|
| 0 | 4 × 10 | 16 | bônus de fim de estágio por desempenho e dificuldade | C |
| 1 | 5 × 5 | 8 | 5 permutações de 0–4 (não lido pelo engine) | ? |
| 2 | 2 × 3 | 8 | distâncias da IA (perto/médio, chão/ar) | C |
| 3 | 8 × 20 | 8 | probabilidades/limiares da IA por `CPULevel` (0–7) | C/~ |
| 4 | 8 × 12 | 8 | nível do CPU, nível relativo e bônus por dificuldade/estágio | C |
| 5 | 14 × 2 | 16 | multiplicador de score e % de dano por combo | C/~ |
| 6 | 14 × 128 | 8 | sem leitura numérica no engine (padrões de grupos de 9 linhas) | ? |
| 7 | texto (490) | — | textos do sistema (UI, mensagens, chave RSA) | C |
| 8 | 128 × 1 | 8 | caractere do texto → ANO da fonte | C |
| 9 | 67 × 18 | 16 | demos/finais (BGM, ANOs e tempos) | C/~ |
| 10–39 | 14 × 1–6 | 8 | **30 tabelas de dano/reação** (`DamageType 0–29`) | C |
| 40 | — | — | vazio | — |
| 41 | 3 × 6 | 8 | bônus por dificuldade e estágio | C |
| 42 | 1 × 10 | 8 | bônus a cada 5 estágios (modo survival) | C |
| 43 | 1 × 20 | 8 | valor mostrado na tela de resultado por faixa de 5 níveis | C/~ |
| 44 | texto (72) | — | nomes e descrições dos **cartões de estratégia (作戦)** | D |
| 45–49 | 3 × 44 | 16 | 5 tabelas de 44 linhas, sem leitura | ? |
| 50 | 15 × 85 | 8 | **formações de cartas** (requisitos e id do bônus) | C |
| 51–111 | 1 × 22 | 8 | **registros de bônus** de cada formação (61) | C |
| 112–134 | 1 × 22 | 8 | reservados (todos zero) | ? |
| 135 | 1 × 17 | 8 | 17 zeros, sem leitura | ? |
| 136 | 3 × 90 | 8 | **loja de cartas** (disponibilidade e preço) | C |
| 137 | texto (62) | — | nomes das formações | D |
| 138 | texto (62) | — | descrições das formações | D |
| 139 | — | — | vazio | — |
| 140–144 | 8 × 1–4 | 8 | parâmetros por `CPULevel` 0–7, sem leitura | ? |
| 145 | 2 × 1 | 8 | códigos de caractere especiais do texto | C |
| 146 | 10 × 4 | 16 | posições de 4 elementos de UI por modo | C/~ |
| 147 | 10 × 7 | 8 | temporização da IA por `CPULevel` (0–9) | C |
| 148 | 8 × 100 | 8 | flags de destaque por passo do tutorial | C/~ |
| 149 | 1 × 5 | 8 | limiares/valores (0,5,10,12,14); usado também pela cena do estado 839 | ~ |
| 150 | 1 × 7 | 16 | pontos de score de eventos | C |
| 151 | 4 × 2 | 8 | sem leitura | ? |
| 152 | 1 × 5 | 8 | sem leitura (2,4,6,8,10) | ? |
| 153 | 11 × 77 | 16 | **condições das esferas do dragão** | C/D |
| 154 | texto (77) | — | descrição de cada condição de esfera | D |
| 155 | 1 × 1 | 16 | tipo “curinga” de carta (200) | ~ |
| 156 | 29 × 64 | 16 | layouts de 7 posições (x, y, …) do tutorial/diálogo | ~ |
| 157 | 16 × 57 | 16 | **decks iniciais** (8 cartas + 8 níveis) | C |
| 158 | 2 × 14 | 8 | personagens abertos no início | C |
| 159 | 1 × 1 | 8 | sem leitura (120) | ? |
| 160 | 2 × 7 | 8 | **cartas iniciais** (id, quantidade) | C |
| 161 | 2 × 96 | 8 | **tabela de BGM** (id+1, loop) | C/D |
| 162 | 1 × 1 | 16 | tickets iniciais (10) | C |
| 163 | 10 × 19 | 8 | estado inicial de cada personagem (nível, XP, 8 cartas) | C |
| 164 | 7 × 11 | 8 | flags (todas 0) | ~ |
| 165 | 2 × 5 | 8 | flags (1,1)×4 e (0,0) | ~ |
| 166 | 1 × 2 | 8 | flags (0, 0) | ~ |
| 167 | 1 × 1 | 8 | só em código comentado | ? |
| 168, 169 | — | — | vazios | — |
| 170–250 | 11 × 28 | 16 | **uma tabela por carta** (81 cartas) | C |
| 251–270 | 1 × 1 | 8 | 20 bytes, todos 0, sem leitura | ? |

---

## 4. IA (CPU)

### HDAT 2 — distâncias da IA  (8 bits, 2 × 3)  **[C]**

Lido na carga da batalha (estado 685) nas variáveis globais:

| Posição | Variável | Real | Significado |
|:--:|---|:--:|---|
| `[0][0]` | `iRangeBulletGuard` | 100 | distância em que um projétil do oponente aciona a situação de defesa contra projétil |
| `[1][0]` | `iDistNear` | 70 | limite “perto” com a CPU **no chão** |
| `[1][1]` | `iDistNearAir` | 70 | limite “perto” com a CPU **no ar** |
| `[2][0]` | `iDistMiddle` | 140 | limite “médio” no chão |
| `[2][1]` | `iDistMiddleAir` | 160 | limite “médio” no ar |
| `[0][1]`, `[1]…` restantes | — | — | `[0][1] = 100` não é lido |

Acima de `iDistMiddle` é “longe”. Essas faixas definem a situação (0–10) que escolhe a linha do **HDAT 0 do personagem**.

### HDAT 3 — probabilidades da IA por nível  (8 bits, colunas = `CPULevel` 0–7)  **[C/~]**

**Valores reais:**
```
H3[ 0] [0, 5, 10, 20, 20, 20, 25, 30]
H3[ 1] [0, 5, 10, 15, 15, 20, 20, 25]
H3[ 2] [0, 5, 15, 20, 25, 30, 35, 50]
H3[ 3] [15, 15, 20, 30, 40, 55, 70, 70]
H3[ 4] [100, 90, 80, 70, 60, 50, 40, 30]
H3[ 5] [2, 2, 3, 3, 3, 4, 4, 4]
H3[ 6] [4, 4, 5, 5, 6, 7, 8, 8]
H3[ 7] [3, 3, 4, 4, 5, 6, 7, 7]
H3[ 8] [2, 2, 3, 3, 4, 5, 6, 6]
H3[ 9] [1, 1, 2, 2, 3, 4, 5, 5]
H3[10] [0, 0, 1, 1, 2, 3, 4, 4]
H3[11] [5, 5, 0, 0, 1, 2, 3, 3]
H3[12] [6, 6, 6, 6, 0, 1, 2, 2]
H3[13] [7, 7, 7, 7, 7, 0, 1, 1]
H3[14] [8, 8, 8, 8, 8, 8, 0, 0]
H3[15] [255, 255, 255, 255, 255, 255, 255, 255]
H3[16] [13, 12, 12, 11, 11, 9, 8, 6]
H3[17] [35, 35, 30, 30, 25, 25, 20, 20]
H3[18] [30, 50, 60, 60, 60, 60, 60, 60]
H3[19] [60, 60, 60, 60, 60, 60, 60, 60]
```
| Linha | Uso | Conf. |
|:--:|---|:--:|
| 1 | no *hit-stop* (estado 908), chance (%) de a CPU reagir com a ação 11; real `0…25` | [~] |
| 2 | chance de **cancelar** um golpe em outro (`CancelTime == 1` e sincronia suficiente): `rand%100 > valor` impede; real `0…50` | [C] |
| 3 | limiar da **guarda**: `rand%100 >= valor` (com `CPUGuardTime == 0`); real `15…70` | [~] |
| 4 | **% do tempo restante** vira bônus ao vencer: `iTimer × valor / 100`; real `100…30` (CPU mais forte = menos tempo) | [C] |
| 18 | chance de **empurrar** (`PushCheck`) quando longe (≥ 240 px); real `30…60` | [~] |
| 19 | chance de **iniciar rush**: `valor > rand%100` junto de `RushCheck`/`RushGoCheck`; real `60` em todos | [C] |

As linhas **5–14** formam uma matriz “triangular” (nível do CPU × diferença), a linha **15** é `255` em todas as colunas e as linhas **16–17** são sequências decrescentes; o engine **não lê** essas linhas por índice numérico **[?]**. As linhas 0 e 5–17 ficam documentadas só pelos valores.

### HDAT 147 — temporização da IA  (8 bits, 10 colunas = nível 0–9)  **[C/~]**

**Valores reais:**
```
H147[0] [80, 60, 30, 24, 22, 20, 18, 16, 14, 12]
H147[1] [80, 80, 80, 80, 80, 80, 80, 80, 80, 80]
H147[2] [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H147[3] [18, 18, 18, 18, 18, 18, 18, 18, 18, 18]
H147[4] [2, 2, 2, 2, 2, 2, 2, 2, 2, 2]
H147[5] [8, 8, 8, 8, 8, 8, 8, 8, 8, 8]
H147[6] [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```
| Linha | Uso |
|:--:|---|
| 0 | **tempo de reação**: `valor + rand % 6` quadros antes de a IA agir (estado 619). Cai de **80** (nível 0) para **12** (nível 9) |
| 1 | `80` em todos os níveis (limite/teto usado junto da linha 0) **[~]** |
| 3, 4, 5 | parâmetros do contador do estado 669: `(n + 1) % valor` com `18`, `2` e `8` **[~]** |
| 2, 6 | zeros, sem leitura |

### HDAT 140–144 e HDAT 1, 6, 45–49  **[?]**

Estes HDATs **não são lidos** pelo engine atual (nenhum acesso numérico em `TCBManajer`/`TCBMan_2`). Valores reais para referência:

```
H140 [[12, 15, 15, 15, 20, 20, 20, 20], [10, 12, 20, 20, 25, 25, 25, 25], [10, 12, 20, 20, 25, 25, 25, 30], [12, 15, 15, 15, 20, 20, 20, 20]]
H141 [[20, 25, 25, 30, 35, 40, 50, 55]]
H142 [[3, 3, 5, 5, 8, 10, 20, 20], [236, 241, 241, 246, 246, 246, 246, 246]]
H143 [[2, 2, 2, 4, 4, 4, 6, 6]]
H144 [[26, 26, 26, 24, 24, 24, 22, 22]]
H151 [[1, 1, 1, 1], [0, 1, 1, 1]]
H152 [2, 4, 6, 8, 10]
```
As colunas 0–7 de 140–144 seguem o formato “por `CPULevel`” (valores crescentes/decrescentes com o nível), o que sugere parâmetros de IA do jogo original (reação, alcance, guarda), hoje substituídos pelo HDAT 3/147.

- **HDAT 1 (5 × 5):** cinco linhas, cada uma uma permutação de `0–4`: `[1, 2, 3, 4, 0]`, `[1, 4, 2, 0, 3]`, `[3, 2, 4, 1, 0]`, `[2, 3, 4, 0, 1]`, `[2, 4, 3, 0, 1]`.
- **HDAT 6 (14 × 128):** linhas agrupadas de 9 em 9 (`[g, 1..9, …]`, `g = 1,2,3…`); parece uma tabela de “sequências de IA por grupo/estágio”, mas **o engine não a lê por índice**. As colunas variam suavemente (ex.: linha 0 `[1, 1, 1, 0, 1, 5, 0, 1, 3, 2, 3, 2, 1, 2]`).
- **HDAT 45–49 (3 × 44, 16 bits):** cinco tabelas iguais em forma; poucos valores não nulos (`[5,0,0]`, `[100,0,0]`, `[2,0,0]`, `[-2,0,0]`…). Sem leitura.

## 5. Dificuldade, estágios e bônus

### HDAT 4 — dificuldade × estágio  (8 bits, 8 × 12)  **[C]**

Colunas = **estágio** (0–7); linhas:

| Linha | Uso (`TCBManajer` 10258–10262, 17043–17054) |
|:--:|---|
| 0, 1, 2 | `CPULevel[1] = H4[iDifficulty][estágio]`: **nível de IA do oponente** (0–7) nas dificuldades 0, 1 e 2 |
| 3, 4, 5 | `Level[1] = Level[0] + H4[iDifficulty + 3][estágio]`: **nível (XP) do oponente relativo ao do jogador** |
| 6, 7, 8 | `StageBonus[9] += H4[iDifficulty + 6][estágio]`: **bônus** na tela de resultado |
| 9 | `Level[1] = H4[9][estágio]` no modo missão |
| 10 | `CPULevel[1] = H4[10][estágio]` no modo missão |
| 11 | `StageBonus[9] = H4[11][iStage]` no modo missão |

**Valores reais:**
```
H4[ 0] [0, 0, 1, 1, 2, 2, 3, 4]
H4[ 1] [1, 2, 3, 4, 5, 6, 7, 7]
H4[ 2] [4, 5, 6, 7, 7, 7, 7, 7]
H4[ 3] [0, 0, 1, 1, 2, 3, 4, 5]
H4[ 4] [0, 1, 2, 3, 4, 7, 7, 7]
H4[ 5] [1, 2, 3, 5, 6, 9, 9, 9]
H4[ 6] [1, 2, 3, 5, 8, 10, 10, 10]
H4[ 7] [5, 8, 9, 10, 13, 15, 15, 15]
H4[ 8] [7, 15, 20, 23, 30, 35, 35, 35]
H4[ 9] [0, 0, 0, 0, 1, 2, 3, 4]
H4[10] [0, 0, 0, 0, 1, 1, 2, 4]
H4[11] [3, 3, 3, 3, 3, 3, 3, 3]
```
Na dificuldade 0 o nível de IA sobe de 0 a 4 ao longo dos 8 estágios; na 2 já começa em 4 e chega a 7.

### HDAT 0 — bônus por desempenho  (16 bits, 4 × 10)  **[C]**

No estado 745 o jogo mede `desempenho = x × y` (vida restante × vitórias/tempo) e percorre as 10 linhas **de trás para frente** até achar `desempenho ≥ H0[linha][0] × 100`. Daí `StageBonus[9] = H0[linha][dificuldade + 1]`.

| Col | Significado |
|:--:|---|
| 0 | limiar (×100) de desempenho |
| 1, 2, 3 | bônus para as dificuldades 0, 1 e 2 |

**Valores reais:**
```
H0[0] [0, 0, 0, 0]
H0[1] [10, 0, 0, 3]
H0[2] [18, 0, 2, 4]
H0[3] [30, 1, 3, 5]
H0[4] [50, 1, 4, 6]
H0[5] [65, 2, 5, 7]
H0[6] [100, 2, 6, 8]
H0[7] [120, 3, 7, 10]
H0[8] [140, 3, 8, 12]
H0[9] [160, 4, 10, 15]
```

### HDAT 41, 42, 43 e 53 — outros bônus (estado 745)  **[C/~]**

| HDAT | Fórmula/uso | Real |
|---:|---|---|
| 41 (3 × 6) | `StageBonus[10] = H41[estágio][dificuldade] × 10` | `[[1, 3, 6], [1, 3, 6], [2, 4, 7], [2, 5, 8], [4, 7, 9], [4, 7, 9]]` |
| 42 (1 × 10) | modo survival, a cada 5 estágios: `StageBonus[10] = H42[iStage/5] × 10` | `[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]` |
| 43 (1 × 20) | `StageBonus[8] = H43[nível/5]` (0 se nível = 98). O extractor chama isso de `EXP_NEXT_LEVEL`, indexado por `nível ÷ 5` | `[[0, 50], [5, 55], [10, 60], [15, 65], [20, 70], [25, 75], [30, 80], [35, 85], [40, 90], [45, 95], [50, 99], [55, 99], [60, 99], [65, 99], [70, 99], [75, 99], [80, 99], [85, 99], [90, 99], [95, 99]]` |
| 53 | o código lê `H53[linha][dificuldade×3+k]` como bônus de estágio | 22 bytes `[0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]` (**só o byte 6 = 4**) |

> **Atenção [?]:** neste bin o HDAT 53 é o **registro da formação nº 3** (“Heart of Fairness (Max)”), não uma tabela de bônus por dificuldade. O trecho do estado 745 que o lê usa o índice do jogo original; com este bin o resultado é, na prática, o valor `4` (byte 6) ou `0`. Se quiser um bônus real por dificuldade, mova esses valores para um HDAT livre (ex.: 112–134) e ajuste o índice no código.

### HDAT 5 — escalas por combo  (16 bits, 14 × 2)  **[C/~]**

| Linha | Uso | Conf. |
|:--:|---|:--:|
| 0 | **multiplicador de score (%)**, indexado por `var14` (ANO/índice do golpe, 0–13): `score = arredonda_centenas(valor × pontos / 100)` | ~ |
| 1 | **% de dano por golpe do combo** (índice = nº do golpe no combo − 2, limitado a 13): `dano = dano × valor / 100` | C |

**Valores reais:**
```
H5[0] [100, 100, 100, 100, 100, 200, 200, 200, 300, 300, 300, 300, 300, 300]
H5[1] [100, 100, 100, 100, 75, 75, 75, 50, 50, 50, 25, 25, 10, 10]
```
Linha 1: golpes 2–5 do combo causam 100 %, 6–8 → 75 %, 9–11 → 50 %, 12–13 → 25 %, 14–15 → 10 % (combo “degradado”).

### HDAT 150 — pontos de eventos  (16 bits, 1 × 7)  **[C]**

`AddScore` de eventos de script (estados 538, 478, 502, 660): linhas **0, 2, 4, 6**. Real: `[1000, 200, 800, 1000, 0, 0, 0]` → 1000 / 800 / 0 / 0 (as linhas 1, 3, 5 não são lidas).

## 6. Tabelas de dano — HDAT 10 a 39  **[C]**

São **30 tabelas** (tipos de dano `0–29`), todas com **14 colunas de 8 bits**. O engine escolhe a tabela assim:

- **Estado 876** (reação normal a um golpe): usa o **bin do jogo**, tabela `HDAT 10 + DamageType`.
- **Estado 877** (agarrão/arremesso, `ThrowDamage`): usa o **bin do personagem do atacante**, tabela `HDAT 14 + DamageType` (veja `HDAT_PERSONAGEM.md`).

Cada **linha** é uma **fase** do knockback (`DamageIndex`). Colunas (as mesmas do personagem):

| Col | Significado |
|:--:|---|
| 0 | duração da fase (quadros) com o defensor **no chão**; `255` = até aterrissar (vira o tipo 2, queda) |
| 1 | duração da fase **no ar** (mesma regra do 255) |
| 2 | **ANO** da animação do defensor (byte com sinal; negativo espelha o objeto) |
| 3, 4, 5, 6 | velocidade X, velocidade Y, aceleração X, aceleração Y **no chão** (byte com sinal) |
| 7, 8, 9, 10 | os mesmos, **no ar** |
| 11 | **efeito** (1–49): `11` = quique, `12`/`17`/`18`/`21`/`24`/`28`… tremor/efeito de impacto específico **[~]** |
| 12 | modo de parede/quique (`0`, `1`, `2`, `4`) lido em `switch` pelos estados 19/876 **[~]** |
| 13 | **SE de voz** do defensor (`85`, `86`, `87`; `0` = sem voz) |

Convenções de velocidade (byte com sinal): **vx negativo = empurra para trás** (relativo ao atacante), **vy negativo = sobe**, **vy positivo = desce** (ex.: tipo 7 tem `vy = +120`: *smash* para baixo). `-1` = *mantém a velocidade atual*; `-2` na aceleração X = *metade da atual*. O valor aplicado é `valor × 128 / 10` (16.16).

**Resumo por tipo** (primeira fase = golpe; a última com `255` dura até o defensor tocar o chão):

| Tipo | HDAT | Fases | vx, vy (1ª fase, chão) | Efeito | Modo | SE | Leitura |
|--:|--:|--:|---|:--:|:--:|:--:|---|
| 0 | 10 | 3 | -40, 0 | 255 | 0 | 85 | empurra para trás |
| 1 | 11 | 3 | -50, 0 | 255 | 0 | 85 | empurra para trás |
| 2 | 12 | 4 | -30, -70 | 12 | 0 | 86 | lança para cima; termina em queda (255) |
| 3 | 13 | 3 | -100, 0 | 4 | 2 | 0 | empurra para trás; termina em queda (255) |
| 4 | 14 | 3 | -70, -20 | 17 | 2 | 0 | empurra para trás e para cima |
| 5 | 15 | 2 | 0, 0 | 255 | 0 | 86 | sem deslocamento (trava/estático) |
| 6 | 16 | 4 | -5, -128 | 12 | 0 | 86 | lança para cima; termina em queda (255) |
| 7 | 17 | 3 | -50, 120 | 12 | 0 | 85 | *smash* para baixo; termina em queda (255) |
| 8 | 18 | 4 | 30, -50 | 0 | 0 | 0 | empurra para trás e para cima; termina em queda (255) |
| 9 | 19 | 6 | 0, 0 | 0 | 0 | 86 | sem deslocamento (trava/estático); termina em queda (255) |
| 10 | 20 | 2 | 0, 0 | 0 | 0 | 85 | sem deslocamento (trava/estático) |
| 11 | 21 | 3 | -80, -50 | 17 | 2 | 86 | empurra para trás e para cima |
| 12 | 22 | 3 | 0, 0 | 0 | 0 | 0 | sem deslocamento (trava/estático); termina em queda (255) |
| 13 | 23 | 1 | -1, -1 | 255 | 0 | 87 | empurra para trás e para cima; termina em queda (255) |
| 14 | 24 | 3 | -110, 90 | 12 | 0 | 85 | *smash* para baixo; termina em queda (255) |
| 15 | 25 | 4 | -50, 0 | 255 | 0 | 0 | empurra para trás; termina em queda (255) |
| 16 | 26 | 4 | -100, -50 | 17 | 2 | 0 | empurra para trás e para cima; termina em queda (255) |
| 17 | 27 | 4 | -5, 0 | 24 | 0 | 0 | empurra para trás; termina em queda (255) |
| 18 | 28 | 3 | 0, 0 | 0 | 0 | 0 | sem deslocamento (trava/estático); termina em queda (255) |
| 19 | 29 | 3 | -50, 120 | 18 | 0 | 86 | *smash* para baixo; termina em queda (255) |
| 20 | 30 | 4 | -100, -70 | 21 | 2 | 0 | lança para cima; termina em queda (255) |
| 21 | 31 | 4 | -5, 0 | 12 | 0 | 0 | empurra para trás; termina em queda (255) |
| 22 | 32 | 3 | -120, -120 | 21 | 2 | 86 | lança para cima; termina em queda (255) |
| 23 | 33 | 3 | -5, 0 | 18 | 0 | 0 | empurra para trás; termina em queda (255) |
| 24 | 34 | 4 | 0, 0 | 0 | 1 | 0 | sem deslocamento (trava/estático); termina em queda (255) |
| 25 | 35 | 3 | -100, -10 | 15 | 0 | 0 | empurra para trás e para cima |
| 26 | 36 | 5 | -100, 0 | 255 | 0 | 86 | empurra para trás |
| 27 | 37 | 3 | -30, -70 | 18 | 4 | 86 | lança para cima; termina em queda (255) |
| 28 | 38 | 4 | -5, 0 | 0 | 0 | 0 | empurra para trás; termina em queda (255) |
| 29 | 39 | 4 | -120, -70 | 28 | 2 | 86 | lança para cima; termina em queda (255) |

**Valores reais completos** (`[dur chão, dur ar, ANO]`, `[vx, vy, ax, ay chão]`, `[vx, vy, ax, ay ar]`, `[efeito, modo, SE]`):
```
HDAT 10 (tipo 0)
   [2, 2, 20] [-40, 0, 5, 0] [-40, 0, 5, 0] [255, 0, 85]
   [5, 5, 20] [-20, 0, 5, 0] [-20, 0, 5, 0] [255, 0, 0]
   [7, 7, 72] [-20, 0, 5, 0] [-20, 0, 5, 0] [255, 0, 0]
HDAT 11 (tipo 1)
   [4, 4, 20] [-50, 0, 3, 0] [-50, 0, 3, 0] [255, 0, 85]
   [5, 5, 20] [-30, 0, 3, 0] [-30, 0, 3, 0] [255, 0, 0]
   [15, 15, 72] [-30, 0, 3, 0] [-30, 0, 3, 0] [255, 0, 0]
HDAT 12 (tipo 2)
   [8, 8, 20] [-30, -70, 0, 5] [-30, -50, 0, 5] [12, 0, 86]
   [8, 8, 72] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
   [8, 8, 72] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
   [255, 255, 73] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
HDAT 13 (tipo 3)
   [8, 8, 20] [-100, 0, 0, 0] [-100, 0, 0, 0] [4, 2, 0]
   [8, 8, 72] [-1, -1, 0, 0] [-1, -1, 0, 0] [4, 2, 0]
   [255, 255, 72] [-1, -1, 0, 0] [-1, -1, 0, 0] [4, 2, 0]
HDAT 14 (tipo 4)
   [4, 4, 20] [-70, -20, 0, 5] [-70, -20, 0, 5] [17, 2, 0]
   [12, 12, 72] [-1, -1, 0, 0] [-1, -1, 0, 0] [17, 2, 0]
   [35, 35, 72] [-1, -1, 1, 0] [-1, -1, 1, 0] [17, 2, 0]
HDAT 15 (tipo 5)
   [4, 4, 20] [0, 0, 0, 0] [0, 0, 0, 0] [255, 0, 86]
   [26, 12, 72] [0, 0, 0, 0] [0, 0, 0, 0] [255, 0, 0]
HDAT 16 (tipo 6)
   [8, 8, 20] [-5, -128, 0, 5] [-10, -80, 0, 5] [12, 0, 86]
   [8, 8, 73] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
   [24, 24, 73] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
   [255, 255, 73] [-1, -1, 0, 6] [-1, -1, 0, 6] [12, 0, 0]
HDAT 17 (tipo 7)
   [4, 4, 20] [-50, 120, 0, 10] [-50, 120, 0, 10] [12, 0, 85]
   [4, 4, 73] [-30, 120, 0, 10] [-30, 120, 0, 10] [12, 0, 0]
   [255, 255, 73] [-10, 120, 0, 10] [-10, 120, 0, 10] [12, 0, 0]
HDAT 18 (tipo 8)
   [6, 6, 20] [30, -50, 0, 0] [0, 0, 0, 0] [0, 0, 0]
   [4, 4, 73] [-1, -1, 0, 3] [80, -56, 0, 3] [12, 0, 0]
   [4, 4, 73] [-1, -1, 0, 5] [80, 100, 0, 5] [12, 0, 0]
   [255, 255, 73] [-1, -1, 0, 5] [80, 100, 0, 5] [12, 0, 0]
HDAT 19 (tipo 9)
   [4, 4, 20] [0, 0, 0, 0] [0, 0, 0, 0] [0, 0, 86]
   [60, 40, 72] [0, 0, 0, 0] [0, 0, 0, 0] [0, 0, 0]
   [8, 4, 72] [-30, -100, 0, 6] [-50, -100, 0, 5] [12, 0, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [12, 0, 0]
   [16, 16, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [12, 0, 0]
   [255, 255, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [12, 0, 0]
HDAT 20 (tipo 10)
   [5, 16, 20] [0, 0, 0, 0] [100, 0, -10, 0] [0, 0, 85]
   [30, 16, 72] [100, 0, -10, 0] [0, -30, 0, 5] [255, 0, 0]
HDAT 21 (tipo 11)
   [4, 4, 20] [-80, -50, 0, 4] [-80, -50, 0, 4] [17, 2, 86]
   [8, 8, 72] [-1, -1, 0, 3] [-1, -1, 0, 3] [17, 2, 0]
   [35, 35, 72] [-1, -1, 0, 3] [-1, -1, 0, 3] [17, 2, 0]
HDAT 22 (tipo 12)
   [4, 4, 24] [0, 0, 0, 0] [0, 0, 0, 0] [0, 0, 0]
   [6, 6, 23] [-20, -30, -2, 5] [-2, -2, -2, 5] [0, 0, 0]
   [255, 255, 24] [-1, -1, -1, -1] [-1, -1, -1, -1] [11, 0, 0]
HDAT 23 (tipo 13)
   [255, 255, 26] [-1, -1, 0, -1] [-1, -1, 0, -1] [255, 0, 87]
HDAT 24 (tipo 14)
   [4, 4, 20] [-110, 90, 0, 3] [-110, 90, 0, 3] [12, 0, 85]
   [4, 4, 73] [-110, 90, 0, 1] [-110, 90, 0, 1] [12, 0, 0]
   [255, 255, 73] [-110, 90, 0, 1] [-110, 90, 0, 1] [12, 0, 0]
HDAT 25 (tipo 15)
   [8, 8, 69] [-50, 0, 3, 0] [-20, -30, 0, 6] [255, 0, 0]
   [4, 4, 69] [-10, 0, 3, 0] [-20, -30, 0, 6] [255, 0, 0]
   [4, 4, 24] [-10, 0, 0, 0] [0, 0, 0, 0] [0, 0, 0]
   [255, 255, 24] [-1, -1, -1, -1] [-1, -1, -1, -1] [11, 0, 0]
HDAT 26 (tipo 16)
   [8, 8, 20] [-100, -50, 0, 5] [-100, -50, 0, 5] [17, 2, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
   [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
HDAT 27 (tipo 17)
   [26, 26, 68] [-5, 0, 0, 0] [-5, 0, 0, 0] [24, 0, 0]
   [8, 8, 72] [-100, -30, 0, 3] [-100, -40, 0, 4] [24, 1, 0]
   [8, 8, 72] [-1, -1, 0, 3] [-1, -1, 0, 4] [24, 1, 0]
   [255, 255, 72] [-1, -1, 0, 3] [-1, -1, 0, 4] [24, 1, 0]
HDAT 28 (tipo 18)
   [8, 8, 67] [0, 0, 0, 0] [0, 0, 0, 0] [0, 0, 0]
   [6, 6, 23] [0, -10, 0, 2] [0, -2, 0, 2] [0, 0, 0]
   [255, 255, 24] [-1, -1, -1, -1] [-1, -1, -1, -1] [11, 0, 0]
HDAT 29 (tipo 19)
   [4, 4, 20] [-50, 120, 0, 10] [-50, 120, 0, 10] [18, 0, 86]
   [4, 4, 73] [-30, 120, 0, 10] [-30, 120, 0, 10] [18, 0, 0]
   [255, 255, 73] [-10, 120, 0, 10] [-10, 120, 0, 10] [18, 0, 0]
HDAT 30 (tipo 20)
   [8, 8, 20] [-100, -70, 0, 5] [-100, -70, 0, 5] [21, 2, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [21, 2, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [21, 2, 0]
   [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [21, 2, 0]
HDAT 31 (tipo 21)
   [18, 18, 68] [-5, 0, 0, 0] [-5, 0, 0, 0] [12, 0, 0]
   [8, 8, 72] [-50, -50, 0, 3] [-50, -50, 0, 5] [12, 1, 0]
   [8, 8, 72] [-1, -1, 0, 3] [-1, -1, 0, 5] [12, 1, 0]
   [255, 255, 72] [-1, -1, 0, 3] [-1, -1, 0, 5] [12, 1, 0]
HDAT 32 (tipo 22)
   [4, 4, 20] [-120, -120, 0, 5] [-120, -120, 0, 5] [21, 2, 86]
   [80, 80, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [21, 2, 0]
   [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [21, 2, 0]
HDAT 33 (tipo 23)
   [20, 20, 72] [-5, 0, 0, 0] [-5, 0, 0, 0] [18, 0, 0]
   [4, 4, 72] [-30, 100, 0, 1] [-30, 100, 0, 1] [18, 0, 0]
   [255, 255, 69] [-10, 100, 0, 1] [-10, 100, 0, 1] [18, 0, 0]
HDAT 34 (tipo 24)
   [4, 4, 67] [0, 0, 0, 0] [0, 0, 0, 0] [0, 1, 0]
   [20, 20, 69] [-50, 0, -2, 0] [-2, -2, -2, 5] [0, 1, 0]
   [8, 8, 23] [-1, -7, 0, 5] [-1, -1, -1, -1] [11, 0, 0]
   [255, 255, 24] [-1, -1, -1, -1] [-1, -1, -1, -1] [11, 0, 0]
HDAT 35 (tipo 25)
   [4, 4, 20] [-100, -10, 0, 1] [-50, 100, 0, 10] [15, 0, 0]
   [4, 4, 73] [-100, -5, 0, 1] [-30, 100, 0, 10] [15, 0, 0]
   [12, 255, 73] [-1, -1, -1, -1] [-10, 100, 0, 10] [15, 0, 0]
HDAT 36 (tipo 26)
   [4, 4, 20] [-100, 0, 5, 0] [-20, -30, 0, 6] [255, 0, 86]
   [27, 35, 72] [-50, 0, 2, 0] [-20, -30, 0, 6] [255, 0, 0]
   [4, 4, 72] [-10, 0, 0, 0] [-20, -30, 0, 6] [255, 0, 0]
   [4, 4, 72] [-1, 0, 0, 0] [-20, -30, 0, 6] [255, 0, 0]
   [4, 4, 72] [0, 0, 0, 0] [-20, -30, 0, 6] [255, 0, 0]
HDAT 37 (tipo 27)
   [8, 8, 20] [-30, -70, 0, 5] [-30, -50, 0, 5] [18, 4, 86]
   [16, 16, 72] [-1, -1, 0, 6] [-1, -1, 0, 6] [18, 0, 0]
   [255, 255, 72] [-1, -1, 0, 6] [-1, -1, 0, 6] [18, 0, 0]
HDAT 38 (tipo 28)
   [12, 12, 68] [-5, 0, 0, 0] [-5, 0, 0, 0] [0, 0, 0]
   [16, 16, 72] [-120, -30, -2, 1] [-120, -30, -2, 1] [24, 1, 0]
   [32, 32, 72] [-1, -1, -2, 1] [-1, -1, -2, 1] [24, 1, 0]
   [255, 255, 72] [-1, -1, -2, 1] [-1, -1, -2, 1] [24, 1, 0]
HDAT 39 (tipo 29)
   [8, 8, 20] [-120, -70, -5, 5] [-120, -60, -5, 5] [28, 2, 86]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [28, 2, 0]
   [8, 8, 72] [-1, -1, 0, 5] [-1, -1, 0, 5] [28, 2, 0]
   [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [28, 2, 0]
```
Tipos **usados pelo código** como destino direto: `0` (padrão), `2` (queda), `7` (golpes de evento: estados 538/595/605), `12`, `13` (aterrissagem/quique), `16`, `28`, `29`. Os demais são escolhidos pelos dados dos golpes (HDAT 3 col 13 do personagem, valores `% 50` do `HitEffect`).

## 7. Cartas, formações e loja

### HDAT 170 + n — tabela da carta `n`  (16 bits, 11 × 28)  **[C]**

Cada carta é um bloco de **28 linhas × 11 colunas**; as 11 colunas são os **níveis da carta (0–10)** (`PlayerCardLevel`). O código lê com `Pos + COL*L + nível*2` e `COL = 11`, então **o número `L` que aparece no código é o dobro da linha 16 bits**: `L = 44, 48, 50, 52` ↔ linhas **22, 24, 25, 26**.

| Linha 16b | `L` no código | Significado | Conf. |
|:--:|:--:|---|:--:|
| 22 | 44 | **tipo/alinhamento da carta** (`0` bem, `1` mal, `2` neutro; compara com a col 9 do HDAT 3 do personagem e com o HDAT 155) | C |
| 23 | 46 | preenchida em 25 cartas; **sem leitura confirmada** | ? |
| 24 | 48 | **custo** (`_iCardCost`; também usada para marcar cartas válidas, `≥ 0`) | C |
| 25 | 50 | **valor/ataque** da carta (`_iCardVal`, `GetCardAttack`) | C |
| 26 | 52 | **defesa** da carta (`GetCardDeffence`) | C |
| 0–21, 27 | — | zeros em todas as 81 cartas (sem leitura) | ? |

**No dump:** linhas usadas por quantas cartas → `linha 22: 30 cartas, linha 23: 25 cartas, linha 24: 48 cartas, linha 25: 48 cartas, linha 26: 48 cartas`.

**Exemplo (HDAT 171, carta 1):**
```
linha 22: [3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3]
linha 23: [2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2]
linha 24: [10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10]
linha 25: [5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500, 10000]
linha 26: [5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500, 10000]
```

### HDAT 50 — formações de cartas  (8 bits, 15 × 85)  **[C/D]**

Cada linha `1…61` é uma **formação** (conjunto de cartas que dá bônus extra). A linha 0 é vazia.

| Col | Significado | Conf. |
|:--:|---|:--:|
| 0 | **id do HDAT de bônus** (`51…111` = `50 + linha`) | C |
| 1 | tipo de conjunto: `0` = só por alinhamento (contagem), `1` = por **cartas específicas** | D |
| 2, 3, 4 | quantidade exigida de cartas de alinhamento **0 / 1 / 2** (bem / mal / neutro) | D |
| 5…13 | **ids das cartas** exigidas (conjunto específico); `0` = vazio | D |
| 14 | `100` em 84 das 85 linhas (multiplicador/probabilidade, sem leitura confirmada) | ? |

A confirmação vem dos textos: o HDAT 137 chama a linha 1 de “Heart of Justice (Max)” (8 cartas do bem), a 2 de “…Malevolence (Max)” (8 do mal) e a 3 de “…Fairness (Max)” (8 neutras), exatamente os `8` nas colunas 2, 3 e 4.

### HDAT 51–111 — registros de bônus da formação  (8 bits, 1 × 22)  **[C]**

O registro da formação `linha` é o HDAT `50 + linha`. Posição (byte) = linha do código:

| Byte | Bônus | Função |
|:--:|---|---|
| 3 | ataque (×1000 no cálculo) | `GetCardAttackFm*` |
| 6 | defesa (×1000 no cálculo) | `GetCardDefenceFm*` |
| 7 | sincronia | `GetCardSynchro` |
| 8 | estoque de sincronia | `GetCardSynchroStock` |
| 16 | angry | `GetCardAngry` |
| 20 | rush vermelho | `GetCardRushRed` |
| demais | zero em todos os registros | — |

Os registros **112–134 são todos zero** (reservados). Lista das 61 formações (nome = HDAT 137, requisito = HDAT 50, bônus = registro):

| # | HDAT | Nome (HDAT 137) | Bem/Mal/Neutro | Cartas exigidas | Atq | Def | Sinc |
|--:|--:|---|:--:|---|--:|--:|--:|
| 1 | 51 | Heart of Justice (Max) | 8/0/0 | — | 4 | 0 | 0 |
| 2 | 52 | Heart of Malevolence (Max) | 0/8/0 | — | 4 | 0 | 0 |
| 3 | 53 | Heart of Fairness (Max) | 0/0/8 | — | 0 | 4 | 0 |
| 4 | 54 | Heart of Justice | 6/0/0 | — | 2 | 0 | 0 |
| 5 | 55 | Heart of Malevolence | 0/6/0 | — | 2 | 0 | 0 |
| 6 | 56 | Heart of Fairness | 0/0/6 | — | 2 | 0 | 0 |
| 7 | 57 | Combo (Good, Evil) | 4/4/0 | — | 3 | 0 | 0 |
| 8 | 58 | Combo (Good, Neutrality) | 4/0/4 | — | 2 | 1 | 0 |
| 9 | 59 | Combo (Evil, Neutrality) | 0/4/4 | — | 2 | 1 | 0 |
| 10 | 60 | Heart of Good | 4/0/0 | — | 1 | 0 | 0 |
| 11 | 61 | Heart of Evil | 0/4/0 | — | 1 | 0 | 0 |
| 12 | 62 | Heart of Neutrality | 0/0/4 | — | 0 | 1 | 0 |
| 13 | 63 | Training on the Lookout | 0/0/0 | 2,3,9,12,11,29,30 | 7 | 7 | 10 |
| 14 | 64 | Scramble for the Dragon Balls | 0/0/0 | 3,4,6,7,16,34 | 7 | 4 | 0 |
| 15 | 65 | Inner Tranquility | 0/0/0 | 2,3,9,12,11,29 | 6 | 5 | 10 |
| 16 | 66 | Z Fighters | 0/0/0 | 2,3,4,5,9,12 | 5 | 4 | 0 |
| 17 | 67 | Training on King Kai's Planet | 0/0/0 | 2,5,9,12,32 | 5 | 4 | 0 |
| 18 | 68 | Pure-Blooded Saiyan | 0/0/0 | 20,22,23,2,6 | 7 | 3 | 20 |
| 19 | 69 | In the Hyperbolic Time Chamber | 0/0/0 | 2,3,5,18,40 | 2 | 8 | 10 |
| 20 | 70 | Fearsome Invaders | 0/0/0 | 7,16,6,13,10 | 4 | 3 | 10 |
| 21 | 71 | Ruthless Androids | 0/0/0 | 39,44,14,17 | 5 | 4 | 20 |
| 22 | 72 | Thwarting the Monster's Return | 0/0/0 | 19,2,4,6 | 4 | 3 | 0 |
| 23 | 73 | Protectors of Earth | 0/0/0 | 2,3,4,5 | 3 | 3 | 5 |
| 24 | 74 | That Special Someone | 0/0/0 | 3,39,1 | 0 | 6 | 15 |
| 25 | 75 | Ginyu Force | 0/0/0 | 45,34,35 | 6 | 4 | 20 |
| 26 | 76 | Dangerous Mischief | 0/0/0 | 37,21,4 | 7 | 0 | 20 |
| 27 | 77 | Trusty Aide | 0/0/0 | 7,34,16 | 5 | 2 | 10 |
| 28 | 78 | Namekian Pride | 0/0/0 | 31,15,5 | 3 | 4 | 10 |
| 29 | 79 | Miracle of Korin's Tower | 0/0/0 | 26,27,28 | 4 | 3 | 30 |
| 30 | 80 | Potara | 0/0/0 | 23,2,6 | 4 | 1 | 10 |
| 31 | 81 | Menaces to Earth | 0/0/0 | 6,7,8 | 4 | 0 | 5 |
| 32 | 82 | Training for the Young | 0/0/0 | 2,3,24 | 2 | 3 | 10 |
| 33 | 83 | 3 Saiyan Generations | 0/0/0 | 22,2,4 | 3 | 2 | 10 |
| 34 | 84 | Attack of the Saiyans | 0/0/0 | 6,13,10 | 3 | 0 | 1 |
| 35 | 85 | Final Battle | 0/0/0 | 37,42 | 6 | 0 | 20 |
| 36 | 86 | Fight for the Planet | 0/0/0 | 23,37 | 5 | 0 | 10 |
| 37 | 87 | Race Against Time | 0/0/0 | 20,32 | 5 | 0 | 2 |
| 38 | 88 | Failure Brings Success | 0/0/0 | 41,5 | 2 | 2 | 10 |
| 39 | 89 | Beyond Perfect | 0/0/0 | 8,39 | 3 | 1 | 10 |
| 40 | 90 | Last Hope | 0/0/0 | 4,43 | 2 | 2 | 10 |
| 41 | 91 | Another Future | 0/0/0 | 18,39 | 3 | 2 | 20 |
| 42 | 92 | One in the Same | 0/0/0 | 5,30 | 4 | 0 | 10 |
| 43 | 93 | Clairvoyance | 0/0/0 | 22,25 | 2 | 3 | 20 |
| 44 | 94 | Loyal Henchmen | 0/0/0 | 7,16 | 2 | 0 | 0 |
| 45 | 95 | Treacherous Wizard | 0/0/0 | 19,36 | 5 | 0 | 20 |
| 46 | 96 | Precision Control | 0/0/0 | 14,17 | 1 | 1 | 0 |
| 47 | 97 | Innocence | 0/0/0 | 19,38 | 2 | 3 | 0 |
| 48 | 98 | Vast Potential | 0/0/0 | 33,4 | 4 | 0 | 10 |
| 49 | 99 | Fusion | 0/0/0 | 5,15 | 1 | 1 | 0 |
| 50 | 100 | Trial of Korin's Tower | 0/0/0 | 2,27 | 2 | 2 | 10 |
| 51 | 101 | Mentor | 0/0/0 | 21,5 | 2 | 1 | 10 |
| 52 | 102 | Legend of the Super Saiyan | 0/0/0 | 6,7 | 2 | 0 | 0 |
| 53 | 103 | Pluck of a Low-Class Warrior | 0/0/0 | 22,7 | 3 | 0 | 10 |
| 54 | 104 | It's a Trick! | 0/0/0 | 38,8 | 0 | 4 | 15 |
| 55 | 105 | Ties Across Time | 0/0/0 | 18,6 | 0 | 3 | 10 |
| 56 | 106 | Training in Otherworld | 0/0/0 | 20,2 | 3 | 0 | 10 |
| 57 | 107 | Lazy Samurai | 0/0/0 | 11,26 | 0 | 2 | 10 |
| 58 | 108 | Father and Son | 0/0/0 | 2,4 | 2 | 0 | 0 |
| 59 | 109 | Master and Pupil | 0/0/0 | 4,5 | 0 | 2 | 0 |
| 60 | 110 | True Friends | 0/0/0 | 2,3 | 1 | 1 | 0 |
| 61 | 111 | Iron Guard | 0/0/0 | 6,11 | 0 | 2 | 0 |

### HDAT 136 — loja de cartas  (8 bits, 3 × 90)  **[C/~]**

Linha = índice do pacote/carta. Coluna **2** = **preço** (`AddTicket(-valor)`); colunas **0 e 1** = disponibilidade/condição (`== 1`).

**No dump:** `[0, 0, 0]` × 73; `[1, 0, 0]` × 7; `[1, 1, 30]` × 4; `[1, 1, 7]` × 3; `[1, 1, 15]` × 3. Ou seja: 73 linhas fechadas `[0,0,0]`, 7 gratuitas `[1,0,0]` e 10 pagas (`7`, `15` ou `30`).

### HDAT 137 e 138 — nome e descrição das formações  (texto)  **[D]**

Índice 0 = marcador (`""` / `ダミー`); `1…61` = formações. Exemplos:

```
137[1] Heart of Justice (Max)
137[4] Heart of Justice
137[7] Combo (Good, Evil)
137[10] Heart of Good
138[1] Req: 8 cards aligned with good._Effects: None.__
138[4] Req: 6 to 7 ability cards aligned with good._Effects: None.__
138[7] Req: 4 good cards and 4 evil cards._Effects: None.__
```

### HDAT 155, 157, 158, 160, 162, 163  **[C/~]**

| HDAT | Real | Significado |
|---:|---|---|
| 155 | `[200]` | tipo “curinga” de carta (`var8`): cartas desse tipo contam para qualquer personagem **[~]** |
| 157 | `[10, 11, 12, 13, 0, 0, 0, 0, 4, 4, 4, 4, 0, 0, 0, 0]` … | **deck inicial** por linha: colunas 0–7 = **ids** das cartas, 8–15 = **nível** de cada uma. A linha 0 dá as cartas 10–13 no nível 4 **[C]** |
| 158 | `[[0, 1], [1, 1], [2, 1], [3, 1], [4, 1], [5, 1]]…` | personagens abertos no início: pares `(índice, aberto)`. Todos `1` (todos liberados neste bin) **[C]** |
| 160 | `[[9, 1], [10, 1], [11, 1], [12, 1], [13, 1], [14, 1], []]` | `AddCard(id, quantidade)`: cartas 9–14, uma de cada, na instalação nova **[C]** |
| 162 | `10` | **tickets iniciais** (`InitTicket`) **[C]** |
| 163 | `[1, 0, 0, 0, 0, 0, 0, 0, 0, 0]` × 19 | por personagem (19 linhas): `nível`, `exp`, `carta1…carta8`. Todos `[1,0,0…0]` (nível 1, sem deck) **[C]** |

## 8. Texto

| HDAT | Frases | Conteúdo |
|---:|--:|---|
| 7 | 490 | textos do sistema (UI) em inglês: `LV, BATTLE, FINAL ROUND, READY, FIGHT!!, KO!, DRAW, TIME OVER, YOU WIN, YOU LOSE, VS, STAGE…`, dígitos `0–9` (13–22) e créditos. **Linhas 26–31** guardam fragmentos de uma **chave pública RSA** em base64 (verificação de compra); **não edite**. |
| 44 | 72 | japonês: **nomes (0–31)** dos cartões de estratégia (“果敢な攻撃” = *ataque ousado*, “空中からの攻撃” = *ataque aéreo*, “亀仙流の教え” = *ensinamentos da escola Kame*, “ｽｰﾊﾟｰｻｲﾔ人3”…), **descrições (33–48)** e linhas de teste `AI混合テスト` (49–63) |
| 137 | 62 | nomes das formações de cartas |
| 138 | 62 | descrições das formações |
| 154 | 77 | descrição de cada condição de esfera (HDAT 153) |

Exemplos: `7[1] = BATTLE`, `7[4] = FIGHT!!`, `44[1] = 果敢な攻撃`, `154[0] = ミッション1をクリア_基本攻撃をマスターする`.

### HDAT 8 — caractere → ANO (8 bits, 128 × 1)  **[C]**

Ao criar o texto na tela (estado 8), cada **byte** (código ASCII) vira um objeto com `ANO = H8[0][byte] + base`: é o mapa de glifos da fonte.

| Códigos ASCII | Glifo |
|---|---|
| `0`–`9` (48–57) | glifos `0`–`9` |
| `A`–`Z` (65–90) e `a`–`z` (97–122) | glifos `10`–`35` (maiúscula e minúscula usam o mesmo desenho) |
| `!` (33) e `#` (35) | glifo `36` |
| `"` (34), `-` (45) | glifo `37` |
| `?` (63) | glifo `234` |
| demais códigos | `0` |


### HDAT 145 — códigos especiais do texto  **[C]**

Real `[5, 6]`: os códigos de caractere **5 e 6** recebem tratamento à parte no desenhador de texto (`H145[0][0] / [0][1]`).

## 9. BGM, demos, UI e esferas

### HDAT 161 — tabela de BGM  (8 bits, 2 × 96)  **[C/D]**

Linha = **índice da música do jogo** (usado por `GdtBGM`). Coluna 0 = **`id + 1`** do arquivo `bgm_NN.ogg` (`0` = nenhuma); coluna 1 = **loop** (`0`/`1`). O dump do extractor mostra `id = byte − 1`.

| Índice | bgm | loop | Índice | bgm | loop | Índice | bgm | loop |
|--:|:--:|:--:|--:|:--:|:--:|--:|:--:|:--:|
| 0 | — | 0 | 1 | 0 | 1 | 2 | 0 | 1 |
| 3 | 1 | 1 | 4 | 1 | 1 | 5 | 1 | 1 |
| 6 | 1 | 1 | 7 | 1 | 1 | 8 | 1 | 1 |
| 9 | 1 | 1 | 10 | 1 | 1 | 11 | 1 | 1 |
| 12 | 1 | 1 | 13 | 1 | 1 | 14 | 1 | 1 |
| 15 | 1 | 1 | 16 | 1 | 1 | 17 | 1 | 1 |
| 18 | 9 | 0 | 19 | 3 | 1 | 20 | 12 | 1 |
| 21 | — | 0 | 22 | 2 | 1 | 23 | 1 | 1 |
| 24 | 10 | 0 | 25 | 11 | 0 | 26 | 12 | 0 |
| 27 | 13 | 0 | 28 | 3 | 1 | 29 | 4 | 1 |
| 30 | 5 | 1 | 31 | 14 | 1 | 32 | 15 | 1 |
| 33 | 6 | 1 | 34 | 7 | 1 | 35 | — | 0 |
| 36 | — | 0 | 37 | — | 0 | 38 | — | 0 |
| 39 | — | 0 | 40 | — | 0 | 41 | — | 0 |
| 42 | — | 0 | 43 | 8 | 1 | 44 | 8 | 1 |
| 45 | 1 | 1 | 46 | 14 | 1 | 47 | 16 | 0 |
| 48 | — | 0 | 49 | — | 0 | 50 | — | 0 |
| 51 | — | 0 | 52 | — | 0 | 53 | 4 | 1 |
| 54 | 5 | 1 | 55 | 3 | 1 | 56 | 4 | 1 |
| 57 | 5 | 1 | 58 | 6 | 1 | 59 | 7 | 1 |
| 60 | 14 | 1 | 61 | 5 | 1 | 62 | 7 | 1 |
| 63 | 4 | 1 | 64 | 15 | 1 | 65 | 3 | 1 |
| 66 | 4 | 1 | 67 | 5 | 1 | 68 | 6 | 1 |
| 69 | 7 | 1 | 70 | 4 | 1 | 71 | 3 | 1 |
| 72 | 14 | 1 | 73 | 15 | 1 | 74 | 6 | 1 |
| 75 | 7 | 1 | 76 | 14 | 1 | 77 | 5 | 1 |
| 78 | 4 | 1 | 79 | 3 | 1 | 80 | 7 | 1 |
| 81 | 6 | 1 | 82 | 14 | 1 | 83 | 15 | 1 |
| 84 | 3 | 1 | 85 | 4 | 1 | 86 | 5 | 1 |
| 87 | 6 | 1 | 88 | 2 | 1 | 89 | 7 | 1 |
| 90 | 14 | 1 | 91 | 15 | 1 | 92 | 6 | 1 |
| 93 | 5 | 1 | 94 | 14 | 1 | 95 | 15 | 1 |

### HDAT 9 — demos e finais  (16 bits, 67 × 18)  **[C/~]**

Linha = sequência de cena (`var5`, 0–17), usada pelos estados **808, 809 e 816**. Colunas (valor 16 bits `k`):

| k | Uso | Conf. |
|:--:|---|:--:|
| 0 | nº do demo (`LoadData[5] = valor + 1`); `0` = linha desativada | C |
| 1 | parâmetro da cena (`var34`); `-1` = nenhum | C |
| 2 | **BGM + 1** (`-1` = não trocar); toca em loop se for `0`, `2` ou `8` | C |
| 3, 4 | ANOs/ids dos dois painéis da cena | ~ |
| 5 | tempo final (`_work[2]`) | C |
| 6 … 66 | script de eventos em **pares** (tempo, valor) lidos pelo estado 816 | ~ |

**Valores reais** (k = 0…12):
```
H9[ 0] [1, -1, 9, 3, 3, 30, 43, 0, 0, 120, 80, 120, 160]
H9[ 1] [1, -1, 1, 4, 5, 50, 12, 0, 120, -32, 640, 272, 640]
H9[ 2] [1, 0, 0, 6, 0, 70, 0, -40, 40, 0, 240, 0, -50]
H9[ 3] [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H9[ 4] [0, 0, 11, 11, 0, 50, 51, 0, 0, 240, 147, 0, -50]
H9[ 5] [0, 0, 11, 0, 12, 60, 71, 0, 0, 0, -50, 240, 147]
H9[ 6] [1, -1, -1, 0, 0, 110, 0, 0, 0, -200, -200, -200, -200]
H9[ 7] [0, -1, 10, 2, 3, 30, 0, 0, 0, -56, 102, 424, 222]
H9[ 8] [0, -1, 10, 4, 5, 38, 0, 0, 0, -176, 102, 424, 222]
H9[ 9] [0, 0, 3, 11, 0, 70, 0, -100, 200, 160, 147, 0, -100]
H9[10] [0, -1, 14, 0, 12, 90, 0, 0, 0, 0, -50, 360, 147]
H9[11] [0, 0, 9, 11, 0, 80, 90, 0, 0, 240, 147, 0, -50]
H9[12] [0, 0, 9, 4, 0, 100, 0, -40, 40, 120, 200, 0, -50]
H9[13] [0, 0, 11, 0, 0, 110, 0, 0, 0, 0, -50, 0, -50]
H9[14] [0, 0, 11, 11, 0, 64, 51, 0, 0, -16, 147, 0, -100]
H9[15] [0, 0, 3, 11, 0, 70, 0, -100, 200, 64, 147, 0, -100]
H9[16] [0, 0, 11, 0, 12, 64, 71, 0, 0, 0, -100, 4, 147]
H9[17] [0, 0, 3, 0, 12, 70, 0, -100, 200, 0, -100, 84, 147]
```

### HDAT 146, 148, 156 e 149 — tutorial e posições de UI  **[C/~]**

| HDAT | Forma | Uso |
|---:|---|---|
| 146 | 10 × 4 (16b) | `k0 = 0`, `k1 = 4` (quantidade de itens), depois **4 pares (x, y)**: `(72,144) (162,144) (252,144) (342,144)`. A linha varia a ordem dos itens (linha 2 troca a ordem, linha 3 a inverte) **[C]** |
| 148 | 8 × 100 (8b) | flags “one-hot” por **passo de tutorial** (linha) e **elemento** (coluna 0–7): `H148[passo][elemento] > 0` destaca o elemento (estado 621). 86 das 100 linhas têm algum flag **[~]** |
| 156 | 29 × 64 (16b) | 64 layouts; `k0 = 7` (nº de blocos) + **7 blocos de 4 valores** `(x, y, a, b)` que viram `_work[2..5]` (estado 621) **[~]** |
| 149 | 1 × 5 (8b) | `[0, 5, 10, 12, 14]`; a tela de resultado (`TCBManajer` ~17335) cria a tarefa 839 com `_work[0] = 49`, que lê `HDAT 100+49 = 149`; além disso o código usa `H149[linha][0] × 1000` como limiar de XP **[~]** |

> Em 839–841 o código lê `piGameDataYSize[var10 + 100]` com `var10 = 49` e usa o `ROW` como contagem; aqui `ROW = 5`. Como o dado real do 149 tem só 5 bytes, a leitura em 16 bits avança para o bloco seguinte: possível leitura imprecisa deste trecho do engine **[?]**.

### HDAT 153 e 154 — esferas do dragão  (16 bits, 11 × 77 + 77 textos)  **[C/D]**

São **11 conjuntos × 7 esferas = 77 linhas**. A linha = `BallLine × 7 + esfera`. O HDAT 154 traz a descrição de cada condição (japonês). Colunas (valor 16 bits `k`, lidas por `CheckBall`):

| k | Significado | Conf. |
|:--:|---|:--:|
| 0 | **personagem exigido** (`id + 1`); `1` nas 7 primeiras linhas (missões) | D |
| 1 | **dificuldade exigida** (`0` qualquer, `1` = fácil, `2`, `3`) | D |
| 2 | **score mínimo ÷ 100** (`1000` = 100.000 pontos, `1100` = 110.000…) | D |
| 3 | **combo mínimo** (`12`); os valores `6`, `7`, `8` seguem a mesma regra de contagem | D/~ |
| 4 | `1` = **sem sofrer dano** (“ノーミス”) | D |
| 5 | **tempo máximo em segundos** (`300` = 5:00, `360` = 6:00, `420` = 7:00) | D |
| 6, 7, 9 | sempre `0` | — |
| 8 | `1` em algumas linhas (condição extra), sem leitura nominal | ~ |
| 10 | **nº da esfera** (1–7) concedida pelas missões 1–7 (linhas 0–6) | D |

**Exemplos reais (linha → condição → texto do HDAT 154):**
```
linha  0: [1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]  →  ミッション1をクリア_基本攻撃をマスターする
linha  6: [1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7]  →  ミッション7をクリア_[孫悟飯:超サイヤ人]に勝利する
linha  7: [1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [孫悟空:超サイヤ人]_バトルを[かんたん]でクリア
linha  8: [2, 0, 1000, 0, 0, 0, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [クリリン]_バトルをスコア100000以上でクリア
linha  9: [3, 1, 0, 0, 0, 420, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [孫悟飯:超サイヤ人]_バトルを[かんたん]7分00秒以内でクリア
linha 10: [4, 0, 0, 12, 0, 0, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [ピッコロ]_バトルをコンボ数12以上でクリア
linha 11: [5, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [ベジータ:超サイヤ人]_バトルを[かんたん]ノーミスでクリア
linha 13: [7, 1, 0, 0, 0, 360, 0, 0, 0, 0, 0]  →  DB1回コンプリート時 [セル:完全体]_バトルを[かんたん]6分00秒以内にクリア
```

## 10. Tabelas pequenas e sem uso

- **HDAT 135** (17 bytes): todos `0` — sem leitura.
- **HDAT 159** (1 byte, `120`) e **152** (`2,4,6,8,10`), **151** (`[1,1,1,1]`,`[0,1,1,1]`) — sem leitura no engine.
- **HDAT 164** (7 × 11, zeros), **165** (`[1,1]×4`, `[0,0]`), **166** (`[0,0]`), **167** (`[0]`): flags; só 164, 165 e 166 aparecem no código (estados 119, 683, 718 e `Run`) e valem `0/1`. O 167 só aparece em código comentado.
- **HDAT 251–270**: 20 tabelas 1 × 1 com `0`, sem leitura.
- **HDAT 112–134**: registros de formação vazios (reservados para novas formações).
- **HDAT 40, 139, 168, 169**: vazios.

## 11. Armadilhas

1. **`001_dac.txt` é um bin.** Não rode o `DacBuilder` nele.
2. Os HDAT especiais (7, 43, 44, 137, 138, 154, 158, 161, 163) têm formato de texto no dump; ao editar mantenha o formato (`$T_n`, `$LVL_n`, `$SND_n: {$id, $loop}`…), senão o `BinBuilder` grava bytes errados.
3. As tabelas de **carta** (170–250) usam `L = 2 × linha`: ao editar, mexa nas linhas **22, 24, 25, 26** e nos **níveis 0–10** (colunas).
4. Os registros de formação **51–111** têm 22 bytes; só os bytes 3, 6, 7 (e 8, 16, 20) são lidos.
5. A **chave RSA** do HDAT 7 (linhas 26–31) deve permanecer íntegra.
6. `HDAT 161` guarda **`id + 1`** (e o dump mostra `id`); não confunda ao editar o `.bin` diretamente.
7. `HDAT 153`/`154` têm o **mesmo número de linhas (77)**; ao adicionar uma condição, atualize os dois.
8. Dois trechos do engine usam índices que parecem do jogo original: `HDAT 53` (estado 745) e `HDAT 100+49` (estados 839–841). Veja as notas nas seções 5 e 9.

