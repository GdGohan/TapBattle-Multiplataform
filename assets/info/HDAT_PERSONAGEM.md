# HDAT do personagem — `charNN.pac` (bloco BIN)

> Documento baseado em **dados reais**: o dump `019_bin.txt` (o seu personagem **customizado `char13`**, baseado no Goku SSJ) e os **13 personagens originais** (`char00`–`char12`, do `CHARS.zip`), cruzados com o código (`TCBManajer.java`) e com a documentação anterior (`Chars_CNV_BIN_DAC_Documentacao.md`).
> Os valores “reais” citados nas seções abaixo são do **`char13` (customizado)**, salvo quando a seção disser “originais”. O **Apêndice A** compara os 13 originais. Este é o documento **do personagem**; o do bin do jogo está em `HDAT_JOGO.md`.

**Legenda de confiança**

| Marca | Significa |
|---|---|
| **[C]** | confirmado lendo o código do engine |
| **[D]** | confirmado/consistente com os valores do dump real |
| **[~]** | provável (deduzido do uso); validar editando um valor por vez |
| **[?]** | o engine atual não lê este dado (ou não consegui descobrir o que faz) |

---

## 1. Como o engine lê um HDAT

- O bin do personagem fica no slot **`ChrGameData[jogador + 3]`** (jogador 0 = P1, 1 = P2). Os recursos `chardemoNN` usam `+6`.
- Cada HDAT `N` tem `COL` (= `piGameDataXSize[N]`), `ROW` (= `piGameDataYSize[N]`) e a posição `piGameDataPos[N]`. `piGameData` guarda **bytes sem sinal (0–255)**.
- **Tabela de 8 bits:** `valor = piGameData[Pos + COL*linha + coluna]`.
- **Tabela de 16 bits (little-endian):** `valor = b[Pos + linha*2*COL + 2*coluna] | b[… + 1] << 8`. Em C o engine faz `(short)`, ou seja, **com sinal**. Nestas tabelas `SZ = COL × ROW × 2`.
- Algumas leituras fazem `(byte)` para obter **valor com sinal em tabela de 8 bits** (tabelas de dano 14–24): `156` vira `-100`, `206` vira `-50`, `255` vira `-1`.
- Como saber se uma tabela é de 8 ou 16 bits: compare `SZ` com `COL × ROW`. Igual → 8 bits; o dobro → 16 bits.
- No `.bin.txt` as linhas do dump têm `COL` **bytes** por linha. Numa tabela de 16 bits cada linha lógica ocupa **2 linhas** do dump.
- Quando `COL=0, ROW=0` o dump mostra `$RAW:null`: HDAT vazio (reservado).

## 2. Visão geral — os 43 HDATs deste personagem

| HDAT | COL × ROW | Bits | Para que serve | Lido por |
|---:|---:|:--:|---|---|
| 0 | 16 × 45 | 8 | IA: tabela *situação × nível* → número da sequência | IA (estado 951) |
| 1 | 8 × 1 | 8 | Ganho de sincronia (4 pares den/num) | `DamageChange` |
| 2 | 1 × 200 | texto | Falas e textos do personagem | `CharGDTString` / `SetString` |
| 3 | 18 × 1 | 8 | Atributos base (HP, ataque, defesa, custo, tamanho, tipo…) | muitos |
| 4 | 24 × 19 | 16 | Golpes especiais (linha = `SpecialType`) | `StartPlayerAttack`, projéteis |
| 5 | 40 × 1 | 16 | Pontos de score por tipo de golpe (27–66) | `DamageChange` |
| 6 | 10 × 180 | 8 | Scripts da IA (sequências de comandos) | IA (estados 953–960) |
| 7 | 22 × 99 | 8 | Crescimento por nível (0–98) | `GetHP/Attack/Deffence/Synchro/Cost` |
| 8 | 1 × 48 | 8 | **não lido** pelo engine atual | — |
| 9 | 1 × 9 | 8 | **não lido** pelo engine atual | — |
| 10 | 16 × 1 | 8 | **não lido** pelo engine atual | — |
| 11 | 0 × 0 | — | vazio (reservado) | — |
| 12 | 1 × 4 | 8 | **não lido** pelo engine atual | — |
| 13 | 8 × 28 | 16 | Cinemática do golpe especial (tarefa 996) | hitbox tipo 20 |
| 14 | 14 × 4 | 8 | Dano: tipo 0 | `DamageChange`, estados 876/877 |
| 15 | 14 × 5 | 8 | Dano: tipo 1 | idem |
| 16 | 14 × 2 | 8 | Dano: tipo 2 (queda/derrubado) | idem |
| 17 | 14 × 2 | 8 | Dano: tipo 3 | idem |
| 18 | 14 × 2 | 8 | Dano: tipo 4 | idem |
| 19 | 14 × 2 | 8 | Dano: tipo 5 | idem |
| 20 | 14 × 1 | 8 | Dano: tipo 6 | idem |
| 21 | 14 × 1 | 8 | Dano: tipo 7 (golpes de evento) | idem |
| 22 | 14 × 2 | 8 | Dano: tipo 8 | idem |
| 23 | 14 × 2 | 8 | Dano: tipo 9 | idem |
| 24 | 14 × 1 | 8 | Dano: tipo 10 | idem |
| 25 | 0 × 0 | — | dano (tipo 11); vazio no `char13`, preenchido em vários originais | estado 877 |
| 26 | 0 × 0 | — | dano (tipo 12); vazio no `char13`, preenchido em vários originais | estado 877 |
| 27 | 0 × 0 | — | dano (tipo 13); vazio no `char13`, preenchido em vários originais | estado 877 |
| 28 | 0 × 0 | — | dano (tipo 14); vazio no `char13`, preenchido em vários originais | estado 877 |
| 29 | 0 × 0 | — | dano (tipo 15); vazio no `char13`, preenchido em vários originais | estado 877 |
| 30 | 0 × 0 | — | dano (tipo 16); vazio no `char13`, preenchido em vários originais | estado 877 |
| 31 | 0 × 0 | — | dano (tipo 17); vazio no `char13`, preenchido em vários originais | estado 877 |
| 32 | 0 × 0 | — | dano (tipo 18); vazio no `char13`, preenchido em vários originais | estado 877 |
| 33 | 0 × 0 | — | dano (tipo 19); vazio no `char13`, preenchido em vários originais | estado 877 |
| 34 | 1 × 2 | 8 | Push/clash especial | estados de clash |
| 35 | 2 × 7 | 16 | Dano de evento + painel de cutscene | `EventDamage` |
| 36 | 1 × 16 | 8 | Vozes (ids de SE) | `Voice` |
| 37 | 1 × 1 | 8 | Multiplicador de ataque no modo Angry | `DamageChange`, `GetAttack` |
| 38 | 1 × 1 | 16 | Carta do personagem | `iGetCardNo` |
| 39 | 1 × 1 | 8 | Cenário padrão | seleção de cenário |
| 40 | 14 × 4 | 8 | Oponentes CPU (arcade e missão) | `GetCPU`, `GetBOSS` |
| 41 | 3 × 3 | 8 | Final do arcade por dificuldade | estado do fim do arcade |
| 42 | 3 × 120 | 16 | Comandos por toque (custo de sincronia) | `CommonNormal` (toque) |

> **Atenção ao `COUNT`:** o dump diz `$COUNT: 43` (HDAT 0–42). Os HDATs 25–33 existem **mas vazios**; mantê-los vazios preserva a numeração dos seguintes.

---

## 3. Detalhe de cada HDAT

### HDAT 0 — IA: situação × nível → sequência  (8 bits, 16 × 45)

**Quem lê:** estado **951** da IA (`TCBManajer` ~25440). A IA (CPU) sorteia uma *sequência* (número de linha do HDAT 6) olhando a situação da luta.

**Linhas 0–43 = 11 situações × 4 variações.** O engine calcula uma situação `s` (0–10) e usa a linha `s*4 + (rand % 4)`:

| `s` | Linhas | Situação **[C]** |
|:--:|:--:|---|
| 0 | 0–3 | oponente **perto** (`dist < iDistNear`), oponente **no chão** |
| 1 | 4–7 | oponente a **média** distância (`< iDistMiddle`), no chão |
| 2 | 8–11 | oponente **longe**, no chão |
| 3 | 12–15 | oponente **perto**, **no ar** (nem no chão nem muito alto) |
| 4 | 16–19 | oponente a média distância, no ar |
| 5 | 20–23 | oponente longe, no ar |
| 6 | 24–27 | oponente **disparou projétil** perto (`dist < iRangeBulletGuard`) → situação de defesa contra projétil |
| 7 | 28–31 | oponente **está atacando** (`iHitFlag & 4` ou `PlayerAttack`) → situação de defesa |
| 8 | 32–35 | oponente **perto e muito alto** (`y ≤ 160`) |
| 9 | 36–39 | oponente a média distância e muito alto |
| 10 | 40–43 | oponente longe e muito alto |

As distâncias `iRangeBulletGuard`, `iDistNear`, `iDistMiddle` (chão/ar) vêm do **HDAT 2 do bin do jogo** (ver `HDAT_JOGO.md`).

**Colunas 0–15:** `CPULevel` (0–7) quando a CPU está **no chão**; `+8` (colunas 8–15) quando a CPU está **no ar**. **Valor = número da sequência** (linha do HDAT 6). `0` costuma significar “não fazer nada especial”.

**Linha 44 = tempo de espera da IA** (mesma indexação de coluna): `espera = rand % valor` (valor ≤ 0 → 0). Valores altos = IA lenta, baixos = IA rápida. **[C]**

**Substituições feitas pelo engine depois de sortear a sequência [C]:**

- P2 com Angry cheio (`Angry ≥ 100`, ainda sem `AngryOn`) → sequência **55**.
- Sequência **7** ou **20** sem `AngryOn` → **8**.
- Modo extremo (`iExtOn`) com `Synchro ≥ 100` → sequência **36**.
- Número maior que as linhas do HDAT 6 → **8**.

**Valores reais** (linhas 0–7 e 44; colunas 0–7 = chão, 8–15 = ar):
```
H0[  0] [0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 12, 12, 12, 12, 14]
H0[  1] [0, 0, 1, 1, 1, 1, 1, 3, 9, 9, 9, 9, 9, 9, 9, 3]
H0[  2] [1, 1, 2, 3, 3, 3, 3, 38, 12, 12, 12, 12, 12, 12, 12, 19]
H0[  3] [2, 2, 3, 17, 17, 17, 17, 19, 19, 19, 19, 19, 19, 19, 19, 18]
H0[  4] [0, 0, 0, 4, 14, 14, 14, 35, 0, 0, 0, 12, 12, 12, 12, 19]
H0[  5] [0, 0, 5, 7, 7, 7, 7, 4, 9, 9, 9, 9, 9, 9, 9, 35]
H0[  6] [5, 5, 6, 13, 13, 13, 13, 48, 12, 12, 12, 12, 12, 12, 12, 48]
H0[  7] [6, 6, 7, 15, 15, 15, 15, 30, 19, 19, 19, 19, 19, 19, 19, 4]
H0[ 44] [30, 24, 20, 16, 12, 8, 5, 3, 24, 20, 18, 16, 12, 8, 5, 3]
```
Leitura: na situação 0 (perto, chão) só o **nível 7** (col 7) usa a sequência **37**, e no ar (cols 11–14) usa a **12** para níveis 3–6; linha 44: nível 0 espera `rand%30` quadros, nível 7 espera `rand%3`.

> Há ainda uma leitura da linha **0** em `TCBManajer` ~15927 (`H0[0][nível] * 3` no P2). **[~]** parece um atraso inicial por nível.

### HDAT 1 — ganho de sincronia  (8 bits, 8 × 1)

Quatro **pares `(den, num)`**. Ganho = `num × dano / den` (se `den = 0`, ganho 0). **[C]** (`DamageChange` ~4177–4250)

| Bytes | Quem ganha | Quando |
|:--:|---|---|
| 0–1 | **atacante** | acertou o golpe |
| 2–3 | **defensor** | levou dano |
| 4–5 | **defensor** | guardou o golpe |
| 6–7 | **atacante** | teve o golpe guardado |

**Valores reais:** `[1, 1, 1, 1, 2, 1, 2, 1]` → todos os pares valem 1/1 (ganha 100 % do dano em sincronia), exceto os de **guarda**: `2,1` ⇒ 50 %.

Detalhe: nos golpes de tipo **28–39** o ganho do atacante ainda é multiplicado por `SynchroAttackPer / 100`. **[C]**

### HDAT 2 — textos do personagem  (texto UTF-8, 1 × 200)

Formato: `u16 big-endian` (tamanho) + bytes UTF-8 (fallback Shift_JIS), um por índice. O cabeçalho diz `ROW = 200`, mas o dump real tem **203** entradas (índices até 202) — vale o que o extractor encontrou.

**Quem escolhe o índice [C]** (`TCBManajer` 10396–10575, 13814, 18154):

| Índice | Quando aparece |
|---|---|
| `0` | descrição do personagem (tela de seleção) |
| `1` | mensagem de desbloqueio (“*[Super Saiyan] is now available!*”) |
| `iStage + 1` (2–16) **[~]** | fala/mensagem do estágio atual (no dump: “aprendi o golpe X”) |
| `19` | fala padrão **antes** da luta (usada se a específica estiver vazia) |
| `20` | fala contra o **último** oponente |
| `21 + id` (id ≤ 15) ou `200 + id` | fala **antes** da luta contra o personagem `id` |
| `99`, `100` **[~]** | falas genéricas pós-luta (“I win!”, “What’s wrong?!…”); não achei no código um índice fixo que as peça |
| `101 + id` (id ≤ 14) ou `200 + id + totalchars + 1` | fala **depois** da luta contra o personagem `id` |

Ou seja, a fala pós-luta de um oponente fica **80 linhas depois** da fala pré-luta (`21 + id` → `101 + id`).

**Exemplos reais:** `22` = “Krillin, let’s fight seriously!” (id 1) → `102` = “Good job, Krillin!…”. `25` = Vegeta (id 4) → `105`. `35` = Mr. Bills (id 14) → `115`. `200`/`202` = falas para personagens de id > 15 (ex.: outro Super Saiyan).

Linhas vazias (`""`) são permitidas: o engine cai na fala padrão (19).

### HDAT 3 — atributos base  (8 bits, 18 × 1)

**Valores reais:** `[5, 5, 25, 56, 64, 80, 1, 10, 1, 0, 3, 100, 100, 0, 0, 48, 211, 10]`

| Col | Real | Significado | Conf. |
|:--:|:--:|---|:--:|
| 0 | 5 | velocidade de deslocamento (voo/investida) em direção ao alvo; `<<16` | [~] |
| 1 | 5 | segunda velocidade de movimento (usada junto com a col 0) | [~] |
| 2 | 25 | sem leitura encontrada | [?] |
| 3 | 56 | **largura** do corpo. O engine usa `/2` para limites de tela, parede e posição inicial | [C] |
| 4 | 64 | **altura/limite vertical** (`PlayerYLimit`, teste de pulo) | [C] |
| 5 | 80 | deslocamento lido no estado de golpe especial (`<<16`) | [~] |
| 6 | 1 | `≠ 0` → personagem **aéreo** (`AirType`) | [C] |
| 7 | 10 | deslocamento usado no estado 897 (`<<16`) | [~] |
| 8 | 1 | **base da sincronia máxima**: `col8 × 100` + soma da col 2 do HDAT 7 | [C] |
| 9 | 0 | **alinhamento** do personagem: `0` = bem, `1` = mal, `2` = neutro. É comparado com o tipo da carta (HDAT 170+n do jogo, linha 22) e define o bônus; também desloca o painel (`+6`) | [C/D] |
| 10 | 3 | ganho de sincronia por ação de carga (× `SynchroTamePer/100`) | [C] |
| 11 | 100 | **HP base** (`GetHP`) | [C] |
| 12 | 100 | **ataque base** (`GetAttack`) | [C] |
| 13 | 0 | `DamageType` do golpe básico. `≥ 30` → estado 877 (arremesso) com tipo `valor−30`; senão estado 876 | [C] |
| 14 | 0 | **defesa base** (`GetDeffence`) | [C] |
| 15 | 48 | sem leitura encontrada | [?] |
| 16 | 211 | ANO tocado em `CommonNormal` quando o estado interno vale 22 | [~] |
| 17 | 10 | **custo base** (`GetCost`) | [C] |

**Fórmulas confirmadas no código** (`nível` = `Level + AddLevel`, limitado a 98; somas em HDAT 7 de 0 até o nível):

```
HP         = HDAT3[11] + Σ HDAT7[n][0]
Ataque     = HDAT3[12] + Σ HDAT7[n][1]
Sincronia  = HDAT3[8]*100 + Σ HDAT7[n][2]     (mínimo 1)
Defesa     = HDAT3[14] + Σ HDAT7[n][3]
Custo      = HDAT3[17] + Σ HDAT7[n][21]
```

**Exemplo com os valores reais:**

| Nível | HP | Ataque | Sincronia máx | Defesa | Custo |
|--:|--:|--:|--:|--:|--:|
| 0 | 100 | 105 | 300 | 4 | 10 |
| 1 | 100 | 107 | 300 | 4 | 16 |
| 10 | 100 | 120 | 300 | 8 | 30 |
| 50 | 100 | 174 | 400 | 24 | 50 |
| 98 | 100 | 218 | 500 | 38 | 60 |

(HP não cresce porque a coluna 0 do HDAT 7 é toda zero; isso vale para **os 13 originais**: HP final sempre 100.)

**Nos 13 originais** as colunas 0–4, 6–8, 10–16 são **iguais para todos** (`5,5,25,56,64 | 1,10,1 | 2,100,100,0,0,48,211`). Só variam a col 5 (`80`, ou `50` no `char11`), a col 9 (alinhamento 0/1/2) e a col 17 (custo base 10–15). O `char13` usa `col 10 = 3`.

### HDAT 4 — golpes especiais  (16 bits, 24 × 19)

Cada **linha** é um golpe (`SpecialType`, 0–18) e cada **coluna** um parâmetro (1 *short*). **Valores reais:**

```
H4[  0] [0, 40, 47, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 47, 47, 0, 0, 0, 0, 0]
H4[  1] [64, 94, 238, 239, 0, 43, 240, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 238, 238, 0, 0, 0, 0, 0]
H4[  2] [0, 45, 0, 0, 48, 46, 0, 46, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[  3] [0, 56, 60, 212, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 60, 60, 0, 58, 0, 0, 0]
H4[  4] [0, 44, 0, 0, 48, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[  5] [0, 55, 0, 0, 48, 54, 0, 54, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[  6] [0, 40, 47, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 47, 47, 0, 0, 0, 0, 0]
H4[  7] [0, 44, 0, 0, 48, 0, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[  8] [0, 59, 0, 0, 48, 54, 0, 54, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[  9] [0, 51, 49, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 49, 49, 0, 0, 0, 260, 0]
H4[ 10] [0, 57, 49, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 49, 49, 0, 0, 0, 260, 0]
H4[ 11] [0, 61, 52, 146, 48, 0, 0, 0, 0, 53, 0, 48, 219, 0, 4, 0, 66, 52, 52, 0, 0, 0, 0, 0]
H4[ 12] [0, 62, 52, 146, 48, 0, 0, 0, 0, 53, 0, 48, 219, 0, 4, 0, 66, 52, 52, 0, 0, 0, 0, 0]
H4[ 13] [0, 59, 94, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 94, 94, 0, 0, 0, 0, 0]
H4[ 14] [0, 310, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[ 15] [0, 312, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H4[ 16] [0, 340, 47, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 47, 47, 0, 0, 0, 0, 0]
H4[ 17] [0, 340, 47, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 47, 47, 0, 0, 0, 0, 0]
H4[ 18] [0, 340, 47, 211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 47, 47, 0, 0, 0, 0, 0]
```

| Col | Significado | Conf. |
|:--:|---|:--:|
| 0 | `SpecialKind` (flags; bits 1, 8, 16, 128 são testados). Real: `0` ou `64` | [C] |
| 1 | **ANO do golpe** (`_SetAct` em `StartPlayerAttack`) | [C] |
| 2 | **ANO do projétil** quando o alvo está na mesma altura | [C] |
| 3 | 2º ANO de projétil (`BulletAction[1]`) | [C] |
| 4 | sem leitura confirmada (real: `0` ou `48`) | [~] |
| 5, 6 | ANOs de reação no **chão** | [~] |
| 7, 8 | ANOs de reação no **ar** | [~] |
| 9 | ANO do projétil criado por hitbox **tipo 0**; `0` = não cria | [C] |
| 10 | ANO do impacto/explosão do projétil | [C] |
| 11 | sem leitura confirmada (real: `0` ou `48`, igual à col 4) | [~] |
| 12 | usado em `DamageHitSpecialType` (real: `219` na linha 11/12) | [~] |
| 13 | flag (real: `1` em vários golpes) | [~] |
| 14 | real: `4` nas linhas 11–12 | [~] |
| 15 | usado no fim do golpe (`≠ 0`) | [~] |
| 16 | ANO alternativo se o golpe for interrompido | [~] |
| 17 | ANO do projétil quando o alvo está **abaixo** | [C] |
| 18 | ANO do projétil quando o alvo está **acima** | [C] |
| 19–21 | parâmetros de trabalho do projétil (`_work[12]`, `_work[13]`) | [~] |
| 22 | real: `260` nas linhas 9–10 | [?] |
| 23 | sem uso | [?] |

Leitura dos valores reais: as linhas **0 e 6** são idênticas (ANO 40, projétil 47/211); as linhas **16, 17, 18** repetem o mesmo golpe com ANO 340. As linhas **2, 4, 5, 7, 8** têm `col 4 = col 11 = 48` e a col 1 (ANO do golpe) vale 45/44/55/44/59, sem projétil na col 2.

### HDAT 5 — pontuação por tipo de golpe  (16 bits, 40 × 1)

Ao acertar um golpe cujo tipo de hitbox `t` está entre **27 e 66**, o jogador ganha o score `HDAT5[t − 27]`. **[C]** (`DamageChange` ~4166)

**Valores reais:**

```
tipo 27: 100
tipo 28: 500
tipo 29: 300
tipo 30: 100
tipo 31: 200
tipo 32: 100
tipo 33: 100
tipo 34: 100
tipo 35: 200
tipo 36: 200
tipo 37: 200
tipo 38: 200
tipo 39: 200
tipo 40: 0
tipo 41: 0
tipo 42: 0
tipo 43: 600
tipo 44: 600
tipo 45: 200
tipo 46: 100
tipo 47: 300
tipo 48: 0
tipo 49: 100
tipo 50: 0
tipo 51: 0
tipo 52: 600
tipo 53: 100
tipo 54: 100
tipo 55: 300
tipo 56: 0
tipo 57: 0
tipo 58: 0
tipo 59: 300
tipo 60: 300
tipo 61: 100
tipo 62: 100
tipo 63: 0
tipo 64: 0
tipo 65: 200
tipo 66: 200
```
Por isso o dump do DAC tem tantos hitboxes de tipos 27+: o tipo do hitbox define **quanto de score** o acerto vale (e, em 28–39 e ≥ 40, regras extras: ver HDAT 1 e a seção “Tipos de hitbox”).

### HDAT 6 — scripts da IA  (8 bits, 10 × 180)

Cada **linha** é uma *sequência* (o número vem do HDAT 0). **[C]** (estados 953–960)

| Bytes | Significado |
|:--:|---|
| 0–1, 2–3, 4–5, 6–7 | **4 passos** `(comando+1, contagem)`. `comando+1 == 0` encerra a sequência |
| 8 | número da **próxima sequência** (`0` = não encadeia) |
| 9 | flag (`== 1` junto de comandos de fim) |

Regras: o comando real é `byte − 1`. Se `comando ≥ 2` e `contagem == 0` o engine usa **1 quadro**. Comando `1` = **guardar** (liga `CPUGuard`), comando `24` = estado 959 (ação especial). `comando 0` = esperar.

**Tabela de comandos** (`SeqKey[comando] = {teclas virado p/ direita, teclas virado p/ esquerda}`; máscara de bits de `PlayerKey`) **[C]**:

| Cmd | Máscara (dir / esq) | Cmd | Máscara (dir / esq) | Cmd | Máscara (dir / esq) |
|:--:|---|:--:|---|:--:|---|
| 0 | 0 | 1 | 0 (guarda) | 2 | 16384 |
| 3 | 32768 | 4 | 512 / 128 | 5 | 128 / 512 |
| 6 | 256 | 7 | 65536 | 8 | 64 / 16 |
| 9 | 32 | 10 | 16 / 64 | 11 | 131072 |
| 12 | 262144 | 13 | 16392 / 16388 | 14 | 16386 |
| 15 | 524288 | 16 | 2048 | 17 | 16388 / 16392 |
| 18 | 1073741824 | 19 | 24576 | 20 | 8196 / 8200 |
| 21 | 8200 / 8196 | 22 | 32776 / 32772 | 23 | 32772 / 32776 |
| 24 | 0 (estado 959) | 25 | 32769 | 26 | 32770 |
| 27 | 65544 | 28 | 65537 | 29 | 65538 |

Pares “dir / esq” são comandos **dependentes do lado** (frente/trás, já espelhados pelo `wObjFlag & 16`). Os bits de `PlayerKey` seguem o mapa de botões do jogo; os nomes dos botões **[~]**: bits 4/8 = esquerda/direita, 16/64 = direção alta/baixa, 16384/32768/65536… = botões de ataque/especial.

**Exemplo real — sequência 2** `[5, 6, 3, 0, 14, 0, 0, 0, 0, 0]`:

1. `(5, 6)` → comando 4 (`512/128`) por 6 quadros;
2. `(3, 0)` → comando 2 (`16384`) por 1 quadro;
3. `(14, 0)` → comando 13 (`16392/16388`) por 1 quadro;
4. `(0, 0)` → fim; próxima sequência `0`.

Sequência **0** = `[1, 15, …]` → comando 0 (esperar) por 15 quadros. Sequência **7** = `[28, 0, …]` → comando 27 por 1 quadro.

### HDAT 7 — crescimento por nível  (8 bits, 22 × 99)

Linha = nível (0–98). O engine soma **todas as linhas de 0 até o nível atual**. **[C]**

| Col | Soma em | Conf. |
|:--:|---|:--:|
| 0 | HP | [C] |
| 1 | ataque | [C] |
| 2 | sincronia máxima | [C] |
| 3 | defesa | [C] |
| 4–20 | sem leitura encontrada (real: coluna 4 só tem zeros; colunas 5–20 têm `1` apenas na linha 0) | [?] |
| 21 | custo | [C] |

**Valores reais** (linhas 0–5, 10, 50, 98):
```
H7[  0] [0, 5, 200, 4, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0]
H7[  1] [0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6]
H7[  2] [0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4]
H7[  3] [0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4]
H7[  4] [0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2]
H7[  5] [0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2]
H7[ 10] [0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H7[ 50] [0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H7[ 98] [0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]
```
A linha 0 traz o “bônus de nível 0” (ataque +5, sincronia +200, defesa +4).

### HDAT 8, 9, 10, 11, 12 — sem leitura no engine atual  **[?]**

Busquei no código inteiro por acessos a estes índices no bin de **personagem** (`ChrGameData[...]`) e **não há nenhum**. (Os HDAT 8 e 9 que o `TCBManajer` lê são do **bin do jogo**.) Provavelmente são restos do formato original do jogo. Os valores reais:

| HDAT | Forma | Valores reais | Observação |
|---:|:--:|---|---|
| 8 | 1 × 48 | `[0, 28, 39, 9, 8, 2, 10, 4, 14, 1, 24, 1, 24, 6, 5, 10, 26, 56, 11, 44, 26, 17, 40, 41, 29, 24, 43, 12, 2, 19, 3, 21, 0, 19, 30, 0, 3, 21, 19, 21, 10, 11, 57, 22, 27, 27, 7, 20]` | 48 bytes; parecem ids/índices (0–57) |
| 9 | 1 × 9 | `[129, 139, 140, 141, 142, 145, 146, 147, 148]` | 9 ids entre 129 e 148 |
| 10 | 16 × 1 | `[1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0]` | 16 flags com o mesmo formato das colunas do HDAT 0 (níveis 0–7 chão + 8–15 ar): `1` nos níveis 0–3 |
| 11 | vazio | — | reservado |
| 12 | 1 × 4 | `[0, 0, 0, 0]` | quatro zeros |

**Nos 13 originais:** HDAT 10 e 12 são idênticos; HDAT 9 é `129,139,140,141,142,145,146,147,148` (o `char01` tem 11 valores, com 143 e 144 a mais); HDAT 8 é igual em todos exceto 3–6 posições. Isso confirma que são **constantes do formato**, sem uso hoje.

**Recomendação:** mantenha estes HDATs como estão (o `BinBuilder` precisa deles para preservar a numeração). Se algum dia o engine passar a usá-los, o formato já está aí.

### HDAT 13 — cinemática do golpe especial  (16 bits, 8 × 28)

Disparada por um hitbox **tipo 20** no DAC; **a linha usada é o 3º valor das `COORDS` (`w`)**. Ex.: `$HT_x:{$FLAG: 20, $COORDS: [0,0,27,0]}` usa a **linha 27**. A tarefa **996** lê a linha, cria o objeto/efeito e controla zoom, congelamento do oponente etc. **[C]**

| Col | Significado | Conf. |
|:--:|---|:--:|
| 0 | **de onde vem o ANO**: `0` = pac `effect` (slot 5); `1` = o próprio personagem (slot `jogador+3`); outro valor = pac `bobj` (slot 2) | [C] |
| 1 | condição de fim por quadro: a cinemática termina quando `pat ≥ _work[3] + col1` (se `col1 > 0`) | [~] |
| 2 | **camada/prioridade**: `0` → 200 (10 nas linhas 8 e 9); `1` → 17 (19 na linha 8, 21 na 9); outro → 400 | [C] |
| 3 | **ANO** (personagem virado para a **direita**); `≠ 0` cria o objeto | [C] |
| 4 | **ANO** (virado para a **esquerda**, `wObjFlag & 16`) | [C] |
| 5 | modo de zoom/foco; `1` liga `bEffectFullScreen` (efeito em tela cheia) | [C] |
| 6 | `≠ 0` **congela o oponente** (guarda o estado e põe `md = 925`) | [C] |
| 7 | **modo de posição**; `3` = relativo ao personagem. Valores reais: 0–9 e 13 | [~] |

**Valores reais:**
```
H13[  0] [0, 1, 1, 145, 145, 1, 0, 0]
H13[  1] [0, 0, 1, 146, 146, 2, 0, 1]
H13[  2] [0, 1, 2, 148, 148, 1, 1, 0]
H13[  3] [1, 1, 2, 242, 242, 1, 1, 0]
H13[  4] [1, 0, 0, 0, 0, 0, 0, 2]
H13[  5] [0, 0, 1, 67, 68, 0, 0, 0]
H13[  6] [2, 0, 1, 40, 40, 0, 0, 0]
H13[  7] [2, 0, 2, 42, 41, 0, 0, 0]
H13[  8] [0, 0, 1, 143, 144, 1, 0, 0]
H13[  9] [0, 0, 1, 355, 355, 1, 0, 0]
H13[ 10] [0, 0, 0, 0, 0, 0, 0, 3]
H13[ 11] [0, 0, 0, 0, 0, 0, 0, 7]
H13[ 12] [0, 0, 0, 0, 0, 0, 0, 6]
H13[ 13] [0, 0, 0, 0, 0, 0, 0, 4]
H13[ 14] [0, 0, 0, 0, 0, 0, 0, 9]
H13[ 15] [0, 0, 0, 0, 0, 0, 0, 5]
H13[ 16] [0, 0, 0, 0, 0, 0, 0, 8]
H13[ 17] [0, 0, 0, 0, 0, 0, 0, 3]
H13[ 18] [0, 0, 0, 9, 9, 2, 0, 0]
H13[ 19] [0, 0, 0, 0, 0, 0, 0, 13]
H13[ 20] [0, 0, 1, 136, 136, 1, 0, 0]
H13[ 21] [0, 1, 1, 290, 290, 1, 0, 0]
H13[ 22] [1, 1, 2, 338, 338, 2, 1, 0]
H13[ 23] [0, 0, 1, 127, 127, 2, 0, 0]
H13[ 24] [0, 0, 1, 118, 120, 2, 0, 0]
H13[ 25] [0, 0, 1, 120, 118, 2, 0, 0]
H13[ 26] [0, 0, 1, 122, 122, 2, 0, 0]
H13[ 27] [0, 0, 0, 422, 423, 0, 0, 0]
```
As linhas com `col3 = col4 = 0` (4, 10–17, 19) **não criam sprite**: só usam o *modo de posição* da col 7 (foco/câmera). As linhas com ANO (ex.: 27 → ANOs 422/423; 9 → 355; 21 → 290) são cinemáticas de verdade.

Linhas usadas pelo DAC deste personagem (hitbox tipo 20): **1, 2, 5, 6, 7, 8, 9, 10, 13, 14, 15, 16, 18, 20, 22, 27**.

### HDAT 14–24 — reação de dano  (8 bits, 14 colunas, linhas = fases)

**HDAT = 14 + `DamageType`**, mas **só para agarrões/arremessos**: o estado **877** (`ThrowDamage`) lê a tabela do **atacante** (`ChrGameData[atacante+3]`). A reação normal a um golpe (estado **876**) lê as 30 tabelas do **bin do jogo** (`HDAT 10 + DamageType`, ver `HDAT_JOGO.md`). **[C]** (`TCBManajer` 22189 e 22465)

Cada **linha** é uma *fase* do knockback (`DamageIndex`); quando o tempo da fase acaba o engine vai para a próxima linha; passando da última, o defensor se recupera (ou cai). O formato é **idêntico** ao das tabelas 10–39 do jogo.

| Col | Significado | Conf. |
|:--:|---|:--:|
| 0 | **duração da fase (quadros) com o defensor no chão**. `255` = até aterrissar (vira `DamageType 2`, queda) | [C] |
| 1 | **duração da fase (quadros) com o defensor no ar** (mesma regra do 255) | [C] |
| 2 | **ANO** de reação do defensor (byte com sinal: `255` = −1 mantém a animação) | [C] |
| 3 | velocidade **X** no **chão** (byte com sinal) | [C] |
| 4 | velocidade **Y** no chão (negativo = sobe) | [C] |
| 5 | aceleração **X** no chão | [C] |
| 6 | aceleração **Y** no chão | [C] |
| 7 | velocidade X no **ar** (em **agarrão**: **offset X** do defensor em relação ao atacante) | [C] |
| 8 | velocidade Y no ar (em agarrão: **offset Y** do defensor) | [C] |
| 9 | aceleração X no ar | [C] |
| 10 | aceleração Y no ar | [C] |
| 11 | **efeito** (1–49): `11` = quique no chão, `12` = pode amortecer a queda (se botão apertado), demais = tremor/efeito | [~] |
| 12 | **modo de parede/quique**: `2` ou `3` desligam a reação de parede; outros valores ativam | [~] |
| 13 | **SE de voz** do defensor (`Voice`); `> 0` toca ao iniciar a fase | [C] |

Convenções **[C]** (estado 877): na **velocidade** `-1` (byte 255) = *mantém a atual* e `-2` (byte 254) = *usa a velocidade da fase anterior* (`DamageOldType/Index`); na **aceleração X** `-2` = *metade da aceleração atual* e `-1` = *mantém*. Qualquer outro valor: `valor × 128 / 10` (unidades 16.16).

**Valores reais** (`char13`; colunas 3–10 como bytes com sinal):
*HDAT 14  (DamageType 0)*
```
  [8, 8, 21] [-100, -50, 0, 5] [-100, -50, 0, 5] [17, 2, 0]
  [8, 8, 21] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
  [8, 8, 21] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
  [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
```
*HDAT 15  (DamageType 1)*
```
  [8, 8, 20] [0, 0, 0, 0] [0, 0, 0, 0] [255, 0, 0]
  [8, 8, 20] [-100, -50, 0, 5] [-100, -50, 0, 5] [17, 2, 0]
  [8, 8, 20] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
  [8, 8, 20] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
  [255, 255, 68] [-1, -1, 0, 5] [-1, -1, 0, 5] [17, 2, 0]
```
*HDAT 16  (DamageType 2)*
```
  [4, 4, 20] [-120, -20, -20, 0] [-120, -20, -20, 0] [0, 0, 0]
  [255, 255, 72] [-1, 0, 0, 0] [-1, 0, 0, 0] [33, 0, 0]
```
*HDAT 17  (DamageType 3)*
```
  [4, 4, 72] [-120, 0, 0, 0] [-120, 0, 0, 0] [0, 0, 0]
  [60, 60, 72] [-1, 0, 0, 0] [-1, 0, 0, 0] [255, 0, 0]
```
*HDAT 18  (DamageType 4)*
```
  [48, 48, 72] [-120, 0, 0, 0] [-120, 0, 0, 0] [255, 0, 0]
  [255, 255, 72] [-1, 0, 0, 4] [-1, 0, 0, 4] [24, 0, 0]
```
*HDAT 19  (DamageType 5)*
```
  [4, 4, 20] [-50, 0, 3, 0] [-50, 0, 3, 0] [255, 4, 0]
  [20, 20, 20] [-30, 0, 3, 0] [-30, 0, 3, 0] [255, 0, 0]
```
*HDAT 20  (DamageType 6)*
```
  [255, 255, 20] [-120, 120, 0, 10] [-120, 120, 0, 10] [18, 4, 0]
```
*HDAT 21  (DamageType 7)*
```
  [26, 26, 20] [-120, -30, 0, 3] [-120, -30, 0, 3] [17, 3, 0]
```
*HDAT 22  (DamageType 8)*
```
  [1, 1, 72] [0, 0, 0, 0] [0, 0, 0, 0] [0, 4, 0]
  [255, 255, 72] [-120, -10, 0, 0] [-120, -10, 0, 0] [39, 3, 0]
```
*HDAT 23  (DamageType 9)*
```
  [4, 8, 68] [-120, -10, 0, 0] [-120, -10, 0, 0] [0, 1, 0]
  [255, 255, 20] [-1, -1, 0, 0] [-1, -1, 0, 0] [0, 1, 0]
```
*HDAT 24  (DamageType 10)*
```
  [255, 255, 20] [-120, -30, 0, 3] [-120, -30, 0, 3] [17, 3, 0]
```
**Quantos tipos cada personagem define:** o `char13` define só os tipos 0–10 (HDAT 14–24). Os originais variam entre 7 tipos (`char01`: 14–20) e 20 tipos (`char08`, `char10`, `char12`: 14–33). Veja a matriz no Apêndice A. Quando um agarrão pede um tipo que o personagem não definiu, o engine lê um HDAT vazio (`COL = 0`): evite criar golpes de agarrão com tipo maior que o último HDAT preenchido.

A coluna `3/4` da tabela da fase anterior (`DamageOldType/Index`) ainda é usada (`÷2`) como velocidade herdada na recuperação. **[C]**

### HDAT 25–33 — tabelas de dano extras (tipos 11–19)

No `char13` estão **vazios** (`COL = 0`, `ROW = 0`, `$RAW:null`). Nos originais podem estar preenchidos com o mesmo formato dos HDAT 14–24 (14 colunas, 1–7 fases). **Não remova**: o `BinBuilder` precisa deles para manter a numeração de 34–42.

### HDAT 34 — push / clash  (8 bits, 1 × 2)

| Posição | Uso | Conf. |
|:--:|---|:--:|
| `[0][0]` | **ANO do push especial** (`SpecialPushAno`) quando os dois colidem | C |
| `[1][0]` | `0` → fluxo normal do fim do clash; `≠ 0` → altera o fluxo (estado de clash) | C |

**Valor real:** `[0][0] = 51` (ANO 51) e `[1][0] = 0`.

### HDAT 35 — eventos  (16 bits, 2 × 7)

| Col | Uso | Conf. |
|:--:|---|:--:|
| 0 | **dano de evento** (`EventDamage`: `valor × AttackMul × (100 − DeffenceMul)`) | C |
| 1 | **id de painel de cutscene** (lido em `[linha+2][1]`) | ~ |

**Valores reais:**
```
H35[  0] [30, 0]
H35[  1] [10, 0]
H35[  2] [5, 301]
H35[  3] [5, 314]
H35[  4] [5, 316]
H35[  5] [8, 318]
H35[  6] [10, 0]
```
Linhas 2–5 têm painel de cutscene (301, 314, 316, 318); linhas 0, 1, 6 são só dano (30, 10, 10). **Igual nos 13 originais** (constante global).

### HDAT 36 — vozes  (8 bits, 1 × 16)

Linha = índice da voz. Valor `> 0` = **id do SE** da voz (`Voice`); faixa **80–1000** = som próprio do personagem (tocado por `ChrSePlay`/`playAudio`). **[C]**

**Valores reais:** `[92, 90, 81, 87, 88, 88, 89, 88, 94, 94, 93, 0, 0, 0, 0, 0]` → vozes 0–10 apontam para SE 81–94; 11–15 vazias.

### HDAT 37 — modo Angry  (8 bits, 1 × 1)

Multiplicador (%) de dano/ataque quando `AngryOn`: `dano = valor × dano_base / 100`. **[C]**

**Valores:** `150` no `char13` (o dump mostra `$96,` — hexa `96` = **150**; o `$` no lugar do `&` é um erro do extractor/da edição, corrija ao reconstruir) e **`120` em todos os 13 originais**.

### HDAT 38 — carta do personagem  (16 bits, 1 × 1)

Número da carta (`iGetCardNo`) associada ao personagem. **`char13`: `46`.** Originais (`char00`–`char12`): `2, 3, 4, 5, 6, 7, 8, 18, 19, 20, 21, 22, 23`. **[~]**

### HDAT 39 — cenário padrão  (8 bits, 1 × 1)

Id do cenário usado quando nenhum é escolhido (`iBackNo`). No dump aparece como `$DEF_BACKGROUND:4`. Originais: `0,0,1,2,1,2,1,3,1,0,3,1,0` (`char00`…`char12`). **[C]**

### HDAT 40 — oponentes CPU  (8 bits, 14 × 4)

Os valores são **id do personagem + 1** (`0` = fim da lista). Por linha **[C]** (`GetCPU`, `GetBOSS`):

| Linha | Uso |
|:--:|---|
| 0 | **escada do arcade** (cada coluna = um combate; termina em `0`; na dificuldade 0 o arcade acaba no estágio 6) |
| 1 | **candidatos a chefe**: o primeiro personagem desta lista que o jogador **já desbloqueou** e tem arquivos é o chefe (`GetBOSS`) |
| 2 | sem leitura encontrada |
| 3 | **oponentes do modo Missão** (8 estágios: `iStageMax = 8`) |

> A documentação anterior dizia o contrário (linha 3 = arcade). Pelo código: `if (isMission() == 0)` usa a **linha 3** com `iStageMax = 8` (Missão); o `else` percorre a **linha 0** (arcade).

**Valores reais:**
```
H40[  0] [2, 4, 3, 5, 6, 8, 12, 1, 11, 10, 13, 14, 15, 0]
H40[  1] [9, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H40[  2] [2, 4, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
H40[  3] [2, 2, 2, 2, 4, 6, 3, 7, 0, 0, 0, 0, 0, 0]
```
Linha 3: `[2,2,2,2,4,6,3,7]` → ids **1,1,1,1,3,5,2,6** (Krillin ×4, Piccolo, Frieza, Gohan, Cell). Linha 0: ids `1,3,2,4,5,7,11,0,10,9,12,13,14`. Linha 1: ids `8` e `6`.

### HDAT 41 — final do arcade por dificuldade  (8 bits, 3 × 3)

Linha = dificuldade (0, 1, 2). `[d][0] ≠ 0` ativa a sequência final extra; depois cada coluna `n` dá o personagem da etapa (`valor − 1`). **O número de colunas varia por personagem (1, 2 ou 3)**; em vários originais todas as linhas são `0`. **[C]**

**Valores reais:** as 3 linhas são `[5, 2, 0]` → final ativo, etapa 1 = personagem 4, etapa 2 = personagem 1, fim.

### HDAT 42 — comandos por toque  (16 bits, 3 × 120)

Linha = **botão/comando de toque** (`_commandButton`, 0–119). Lido em `CommonNormal` quando o jogador toca em cima do personagem. **[C/~]**

| Col | Uso | Conf. |
|:--:|---|:--:|
| 0 | **habilitado/identificador** (`> 0` → o comando existe; vira `_commandButtonTmp2[0] = linha+1`) | C |
| 1 | **custo em sincronia**: o comando só vale se `valor × 100 ≤ Synchro` | C |
| 2 | sem leitura (no dump é cópia da col 1) | ? |

**Valores reais:** 54 linhas não vazias. A coluna 0 vale `60 + linha` em todas (60, 61, 62, 65, 70 …) e a coluna 1 vale **1** (custo de 1 barra) nas linhas `24, 27, 32, 36, 62, 67, 72, 76, 104, 107, 112, 116` (golpes mais fortes); as demais custam 0.

---

## 4. Tipos de hitbox que aparecem no DAC real

Os hitboxes do DAC têm um **tipo** (`$FLAG` do `$HT_n`). O dump real usa os tipos abaixo (contagem entre parênteses). Os significados já confirmados:

| Tipo | Efeito |
|---|---|
| 0 (78) | ponto de spawn de projétil (usa HDAT 4 col 9) |
| 1 (416) | **hurtbox** (recebe dano) |
| 2 (130) | **hitbox de ataque** (tipo 2 × tipo 2 = clash) |
| 3, 5 | tremor de tela (`iBackShakeType = tipo−3`) |
| 20 (45) | cinemática → **HDAT 13**, linha = 3º valor das coords |
| 27–66 | ataque “pontuável”: score = **HDAT 5**`[tipo−27]`; `28–39` escalam o ganho de sincronia (`SynchroAttackPer`); `≥ 40` causam dano na guarda |
| 30, 31 | zoom de ação |
| 37, 38, 39, 40 | ligam bits de `PlayerState`; 39 prende o char no oponente; 40 move o oponente (agarrão) |
| 92 | acerto **sem dano** (o engine zera o dano) |
| 71–125 | tipos altos usados por este personagem (ex.: 107 ×37, 71 ×26, 79 ×22, 121 ×24, 77 ×19). **[?]** não encontrei tratamento específico no código: valem como “tipo de golpe” genérico (≥ 66: sem score) |

Distribuição completa no dump: `0:78, 1:416, 2:130, 3:3, 5:13, 6:6, 7:2, 8:2, 11:12, 12:2, 14:9, 16:8, 20:45, 27:66, 30:16, 37:15, 38:24, 39:6, 40:6, 41:5, 43:9, 44:10, 49:4, 50:12, 51:10, 52:2, 71:26, 73:8, 76:3, 77:19, 78:6, 79:22, 80:3, 83:3, 84:3, 85:11, 86:3, 90:8, 91:2, 93:1, 94:1, 107:37, 119:8, 121:24, 123:8, 125:2`.

Outros números do dump: **347 ANOs**; `OPT FLAG` mais comuns: `0 (181)`, `512 (27)`, `4096 (8)`, `24576/16384 (4)`; **SE** de 1 a 98 (nenhum ≥ 128, então o bug de “SE de 2 bytes” do `DacExtractor` não aparece neste char).

---

## 5. Receitas rápidas

| Quero… | Mexa em |
|---|---|
| mais vida | **HDAT 3 col 11** (base) e/ou **HDAT 7 col 0** (por nível) |
| mais dano | **HDAT 3 col 12** e **HDAT 7 col 1**; ou o `Angry` em **HDAT 37** |
| mais resistência | **HDAT 3 col 14** e **HDAT 7 col 3** |
| barra de ki maior | **HDAT 3 col 8** (×100) e **HDAT 7 col 2** |
| golpe mais barato | **HDAT 3 col 17**, **HDAT 7 col 21**, **HDAT 42 col 1** (custo do toque) |
| IA mais fraca/forte | **HDAT 0** (sequências por nível) e linha 44 (tempo de espera); sequências em **HDAT 6** |
| trocar o ANO de um especial | **HDAT 4 col 1** (golpe) e **col 2/3/9/10** (projétil/impacto) |
| ligar uma cinemática | hitbox tipo 20 no DAC + linha do **HDAT 13** |
| mudar o reflexo do golpe no oponente | **HDAT 14–24** (tabela do tipo apontado por **HDAT 3 col 13**) |
| mudar quem enfrenta no arcade | **HDAT 40 linha 0** (ids+1, terminando em 0) |
| mudar falas | **HDAT 2** (`21+id` pré, `101+id` pós) |
| cenário inicial | **HDAT 39** |

## 6. Armadilhas

1. **Nunca mude `COL`/`ROW`** sem refazer os dados: em tabelas de 16 bits o stride é `COL*2`.
2. **8 vs 16 bits:** confira `SZ = COL×ROW` (8 bits) ou `×2` (16 bits). Errar corrompe tudo depois.
3. Bytes de tabelas de dano (14–24) são **com sinal**; `255` = −1 (manter).
4. `HDAT 34`: a tabela tem **2 linhas de 1 byte** (não 1 *short*). `[0][0] = 51` e `[1][0] = 0`.
5. `HDAT 37` aparece como `$96` no dump (erro de caractere do extractor): é `&96`.
6. Não apague HDAT vazios (11, 25–33): os números seguintes dependem deles.
7. O texto **HDAT 2** tem mais entradas (203) do que o `ROW` (200) declara.
8. Agarrões usam as tabelas **do personagem** (HDAT 14+tipo); a reação normal usa as do **jogo** (10+tipo). Defina nas do personagem todos os tipos que seus agarrões usarem.

---

## Apêndice A — os 13 personagens originais (`CHARS.zip`)

Todos têm `COUNT = 43` (HDAT 0–42). Os dados abaixo vêm dos bins dos `char00.pac`…`char12.pac`.

### A.1 Dimensões que variam entre personagens

| HDAT | Variação |
|---:|---|
| 2 | 1×200 (7); 1×119 (1); 1×170 (1); 1×122 (1); 1×128 (1); 1×139 (1); 1×144 (1) |
| 4 | 24×19 (11); 23×19 (2) |
| 9 | 1×9 (12); 1×11 (1) |
| 13 | 8×27 (4); 8×22 (4); 8×26 (3); 8×28 (1); 8×23 (1) |
| 14 | 14×4 (6); 14×2 (3); 14×1 (3); 14×3 (1) |
| 15 | 14×5 (6); 14×2 (4); 14×4 (2); 14×3 (1) |
| 16 | 14×2 (8); 14×1 (3); 14×4 (1); 14×3 (1) |
| 36 | 1×16 (12); 1×15 (1) |
| 41 | 2×3 (10); 1×3 (2); 3×3 (1) |
| 14–33 | número de **fases** (linhas) por tabela de dano varia de 0 (vazio) a 7 |

Significado: o **HDAT 2** (textos) varia de 119 a 200 linhas; o **HDAT 4** pode ter 23 colunas (2 personagens); o **HDAT 13** tem de 22 a 28 linhas (cinemáticas); o **HDAT 36** tem 15 ou 16 vozes; o **HDAT 41** tem 1–3 colunas. O engine lê por índice, então **o número de linhas só precisa cobrir os índices usados pelo DAC/golpes**.

### A.2 Atributos e alinhamento (HDAT 3, 7, 37, 38, 39)

| Char | Alinh. (col 9) | Custo base (col 17) | col 5 | HP / ATQ / DEF / Sinc / Custo no nível 98 | Angry (37) | Carta (38) | Cenário (39) |
|---|:--:|:--:|:--:|---|:--:|:--:|:--:|
| char00 | 0 | 10 | 80 | 100 / 213 / 34 / 500 / 60 | 120 | 2 | 0 |
| char01 | 0 | 13 | 80 | 100 / 210 / 34 / 500 / 65 | 120 | 3 | 0 |
| char02 | 0 | 10 | 80 | 100 / 215 / 34 / 500 / 58 | 120 | 4 | 1 |
| char03 | 2 | 12 | 80 | 100 / 211 / 34 / 500 / 64 | 120 | 5 | 2 |
| char04 | 2 | 11 | 80 | 100 / 212 / 34 / 500 / 62 | 120 | 6 | 1 |
| char05 | 1 | 15 | 80 | 100 / 220 / 35 / 500 / 64 | 120 | 7 | 2 |
| char06 | 1 | 12 | 80 | 100 / 222 / 36 / 500 / 65 | 120 | 8 | 1 |
| char07 | 0 | 13 | 80 | 100 / 232 / 35 / 500 / 67 | 120 | 18 | 3 |
| char08 | 2 | 11 | 80 | 100 / 235 / 36 / 500 / 66 | 120 | 19 | 1 |
| char09 | 0 | 13 | 80 | 100 / 236 / 35 / 500 / 67 | 120 | 20 | 0 |
| char10 | 0 | 14 | 80 | 100 / 234 / 33 / 500 / 70 | 120 | 21 | 3 |
| char11 | 2 | 12 | 50 | 100 / 233 / 34 / 500 / 66 | 120 | 22 | 1 |
| char12 | 2 | 14 | 80 | 100 / 240 / 35 / 500 / 69 | 120 | 23 | 0 |

(O cálculo usa as fórmulas da seção HDAT 3. Todos os originais têm **HP 100 e Sincronia 500** no nível 98; o ataque vai de 210 a 240.)

### A.3 Matriz de tabelas de dano do personagem (HDAT 14–33)

`■` = tabela preenchida, `·` = vazia (`COL = 0`).

| Char | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33 |
|---|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| char00 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · | · | · | · | · | · | · |
| char01 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · | · | · | · | · | · | · | · | · | · | · |
| char02 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · | · | · | · | ■ | ■ | ■ | ■ | ■ | ■ | ■ |
| char03 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · | · | · | · | · |
| char04 | ■ | ■ | ■ | · | ■ | ■ | ■ | · | · | ■ | ■ | ■ | · | ■ | ■ | ■ | ■ | ■ | ■ | ■ |
| char05 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | ■ | ■ | ■ | · | · | ■ | ■ | · | · | · |
| char06 | ■ | ■ | ■ | · | · | ■ | · | · | · | ■ | · | · | · | ■ | ■ | ■ | ■ | ■ | ■ | ■ |
| char07 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · |
| char08 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ |
| char09 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · |
| char10 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ |
| char11 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | · | · | · | · | · | · | · |
| char12 | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ | ■ |

### A.4 Tabelas idênticas em todos os originais

- **HDAT 35** (dano de evento + painel): `[30,0] [10,0] [5,301] [5,314] [5,316] [8,318] [10,0]`.
- **HDAT 42** (comandos por toque): 54 linhas não vazias; custo de 1 barra nas linhas `24, 27, 32, 36, 62, 67, 72, 76, 104, 107, 112, 116`.
- **HDAT 10** (16 flags `1,1,1,1,0,0,0,0,1,1,1,1,0,0,0,0`) e **HDAT 12** (`0,0,0,0`).
- **HDAT 5**: igual em 12 dos 13 (o `char00` tem `100` no 1º valor, os demais `500`).

### A.5 Oponentes (HDAT 40) e finais (HDAT 41)

Linha 0 (escada do arcade, ids+1) é uma **permutação diferente por personagem**, sempre terminando em `…, 14, 15, 0`. Linha 1 (candidatos a chefe) é `[9, 7]`, `[9, 1]` ou `[9, 3]`. A linha 3 (modo Missão) é `[2,2,2,2,4,6,3,7]` em `char00`, `char07`–`char12` e **zero** nos demais.

| Char | Linha 0 (arcade) | Linha 3 (missão) |
|---|---|---|
| char00 | `[2, 4, 3, 5, 6, 8, 12, 1, 11, 10, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char01 | `[1, 3, 4, 8, 2, 5, 6, 12, 11, 10, 13, 14, 15]` | `—` |
| char02 | `[4, 1, 12, 2, 8, 5, 6, 3, 11, 10, 13, 14, 15]` | `—` |
| char03 | `[3, 2, 4, 1, 5, 6, 8, 12, 11, 10, 13, 14, 15]` | `—` |
| char04 | `[5, 6, 12, 2, 4, 3, 7, 8, 11, 10, 13, 14, 15]` | `—` |
| char05 | `[12, 5, 3, 4, 2, 6, 11, 7, 10, 13, 8, 14, 15]` | `—` |
| char06 | `[4, 2, 6, 5, 12, 8, 7, 1, 11, 10, 13, 14, 15]` | `—` |
| char07 | `[6, 1, 3, 2, 4, 8, 12, 11, 10, 13, 5, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char08 | `[3, 5, 2, 4, 8, 12, 6, 1, 10, 11, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char09 | `[1, 3, 2, 4, 8, 5, 6, 12, 11, 10, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char10 | `[2, 4, 3, 8, 6, 1, 5, 12, 11, 10, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char11 | `[2, 4, 8, 5, 12, 3, 1, 10, 11, 6, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |
| char12 | `[4, 3, 2, 8, 6, 12, 11, 5, 1, 10, 13, 14, 15]` | `[2, 2, 2, 2, 4, 6, 3, 7]` |

