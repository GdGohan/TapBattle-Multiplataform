# ERRORS
| # | Descrição | Solução |
|---|---|---|
| E-001 | `mkdir -p dir/{a,b}` em `/bin/sh` criou pasta literal `{...}` | usar `bash -c`; pasta removida |
| E-002 | `psp-gcc`/PSPDEV ausentes no ambiente de trabalho | **resolvido v023**: pspdev v20261101 instalado em `/home/ubuntu/pspdev`; `Tools/build_psp.sh` baixa se faltar |
| E-003 | (v006) `Makefile`/CI geravam `AndroidPSP_Demo` **sem `main()`** em nenhum objeto → o link falharia | **resolvido v023**: compila e linka; EBOOT executa no PPSSPP |
| E-004 | (v006) `AUDIT_PHASE1.md` §8 ainda pedia confirmação sobre `tmptmptmp.data` e sugeria dividir `ConfigData` | respondido pelo usuário (D-003): áudio permanece em `save.bin`; nota de correção adicionada no §8 |
| E-005 | (v007–v009) a documentação de vídeo só descrevia a rota 1 (`Video.dac`/`VideoView`) | o usuário apontou a 2ª rota (textura via loader de imagens); confirmada em `AndroidGLTexture`/`VideoTexture` | VIDEO_STRATEGY §8 corrigido; lacuna registrada (reader dos Extras ausente) |
| E-006 | (v007–v010) contagens do `selftest` ditas como "5/5", "6/6", "8/8" nos docs | contei casos de forma inconsistente (itens impressos × verificações internas) | números corrigidos: hoje o selftest imprime **6** casos + **3** verificações internas, conferido por contagem real das linhas |
| E-007 | (v010_2) `mp4_to_pmf.py` grava no cabeçalho PMF a duração por `mps2pmf` (segundos truncados × 108 000): 6 912 000 = 76,8 s para um vídeo de 64,30 s; o `ICON1.PMF` de referência usa outro valor (+2 % sobre 90 kHz) | fórmula herdada de ferramenta externa, não conferida contra uma referência do PSP | **aberto**: validar em E3; se o `sceMpeg`/PPSSPP depender do campo, ajustar para o valor medido (`ceil(dur*90000)`+offset) |

| E-008 | (v019) test_video.c tinha a duracao de 005.webm (64 s) fixa; com fhgb (108 s) o teste falhava por dado, nao por codigo | duracao esperada agora e parametro (VIDEO_MS); sem parametro so exige duracao > 0 | resolvido v020 |
| E-009 | (v020) typedefs de tipos C eram derivados por regex de 'Nome *' no C, o que pegava multiplicacoes ('X * 2') e criava typedef falso (TCBManajer_LoadingDataPos) | typedefs agora vem do AST Java (indice) | resolvido v021 |
| E-010 | (v021) J2C_TODO expande para 0, entao 'J2C_TODO(...)[i]' e 'J2C_TODO(...) |= x' geram erro de C ('subscripted value', 'lvalue') | design atual: o TODO nao compila de proposito, mas o macro silencia; trocar por erro explicito quando o porte entrar | aberto |
| E-011 | (v021) video_psp.c carregava o PMF inteiro na RAM (7,6 MB no fhgb) e nao fazia writeback de cache antes da GU/ring | streaming pack a pack (D-048) e writeback (D-049) | resolvido v022 (validacao no PPSSPP pendente) |
| E-012 | (v023) os fontes Java do jogo (`TCBManajer.java` etc.) não estavam em `AndroidToPSP/` — só o `PORT_J2C` gerado | o zip traz `java/` na raiz; `Tools/build_port.sh` usa `JAVA_DIR` (padrão `../java`) | resolvido v023 |
| E-013 | (v023) `javalang` não instalado no sistema (pip bloqueado sem venv) | venv em `/home/ubuntu/venv` (`J2C_VENV`) | resolvido v023 |
| E-014 | (v023) j2c v4 gerava concatenação de String em toda soma aninhada (`i + j*3 + 1` virava `J2C_concat`) | heurística do `+` aninhado removida; concatenação só quando um lado é String | resolvido v023 (940 erros) |
| E-015 | (v023) `J2C_TODO` expandia para `0`, então `J2C_TODO(...) = x` não compilava | virou `j2c_todo_sink` (lvalue global) | resolvido v023 (93 erros) |
| E-016 | (v023) literais hex terminados em `f` (`0x0f`) eram lidos como float | hex tratado antes do sufixo | resolvido v023 (455 erros) |
| E-017 | (v023) campos `static` acessados via instância viravam `self->campo` | emite `Classe_campo` | resolvido v023 (389 erros) |
| E-018 | (v023) APIs com `void *user` extra e sobrecargas externas (buffers/File) geravam aridade errada | `ext_call` completa com `NULL` e resolve por `OVERLOADS` | parcial: 519 erros restantes |
