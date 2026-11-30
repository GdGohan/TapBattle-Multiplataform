# PROGRESS

Concluído: Fase 1 — auditoria estática, inventário, mapa preliminar de dependências e documentação inicial.
Parcial: camada `android_psp_compat` escrita e testada no PC conforme o README; ainda não compilada com psp-gcc nem executada no PSP.
Pendente: validação PSP, conversores de imagem/áudio/vídeo, orquestrador de recursos, conversão do jogo, controles, mods, Savedata e integração.

Atualização v006:
- `tmptmptmp.data` foi confirmado pelo usuário como exclusivamente relacionado ao fluxo SMAP/`mk.bin`; não é configuração de áudio nem Savedata separado.
- O código Android reconhece MP4 e WebM; a transparência WebM VP8/VP9 deve ser preservada.
- Planejada ferramenta independente `video_converter.py`; `resource_converter.py` deverá integrá-la.
- Corrigido workflow de CI para usar a imagem PSPDEV e executar o Makefile existente em `PSP/android_psp_compat`.

Última etapa: atualização de documentação e workflow. Próxima: Fase 2 e desenho técnico do pipeline de vídeo.

Atualização v007 (sessão que recebeu v006 + prompt_1 + resources.zip + apkResources.zip):
- Estado verificado: `PSP/android_psp_compat` da v006 é idêntico ao da sessão anterior; testes no PC reexecutados: 107+57+31+55 = **250 verificações, 0 falhas** (gcc; ASan/UBSan/TSan numa sessão anterior). Os 3 zips Java enviados são idênticos entre si (mesmo `cmp`).
- Inconsistência corrigida: build PSP sem `main()` (E-003) → `src/demo_main.c` + Makefile/CI. **Escrito; não compilado com psp-gcc** (apenas checagem de sintaxe com stubs de header).
- Novo: `Tools/video_converter.py` (probe/selftest, testado no PC com amostras geradas), `VIDEO_STRATEGY.md`, `PSP_PACKAGE_ASSETS.md`, `ASSETS/PSP_PACKAGE/` (8 arquivos de `resources.zip`).
- Última etapa: análise de vídeo + correção do build. Próxima: E1 (usuário roda o probe nos vídeos) → fechar D-010 → conversor; em paralelo `media_converter.py`/`audio_converter.py`.

Atualização v008: recebido o 1º vídeo real (`005.webm`). Analisado com `video_converter.py probe` e o novo `alpha` (testados no PC: selftest OK; contagem em E-006). Resultado em VIDEO_STRATEGY.md §6 (alpha quase estático; 64 s; áudio Opus). Recomendação de vídeo revista (D-010). Nada convertido; nada de PSP validado.

Atualização v009: usuário confirmou contexto/design do `005.webm` (seleção de personagem; alpha fixo). Leitura do código confirmou: disparo por BGM (`playBgm`→`VideoBG`), áudio do vídeo audível, sem loop, regras PAUSE/STOPBGM. Docs atualizados; nenhum código alterado.

Atualização v010: confirmadas 2 rotas de vídeo no código; validado no PC o encadeamento áudio-do-vídeo → OGG Vorbis → MediaPlayer (duração/conclusão/correlação); novo `extract-audio`. Nada de PSP validado.

Atualização v011: recebido o v010_2 do usuário (pipeline `Tools/pmftools` + §11 no AUDIT). Reproduzido no PC com o `005.webm` real (PMF íntegro, md5 dos quadros = MP4; ffprobe OK). Medido o alpha em 1927 quadros (`alpha_stability.py`). Registrados E-007, D-015, D-016. **Nada de PSP validado.**

Atualizacao v019: respostas do questionario registradas (DECISIONS D-002..D-042). j2c v2: TODO de encadeamento 4096 -> 0; erros C do TCBManajer 304 -> 153; PORT_J2C regenerado. fhgb.mp4 analisado (Matroska/WebM com H.264, 854x480, 108,09 s; D-036). 002.png/003.png conferidos (512x512 e 960x324). Nada compilado com psp-gcc.

Atualizacao v020: camada android_psp_compat verificada em duas frentes: (1) host gcc: 7 suites, 307 verificacoes, 0 falhas, incluindo os arquivos REAIS fhgb (PMF 3238 quadros, mascara opaca, OGG 108 s); (2) compilacao cruzada MIPS (mipsel-linux-gnu-gcc 12, -march=mips2) com headers reais do PSPSDK: 25/25 src/*.c geram objeto sem erro (Tools/mips_syntax_check.sh). NAO linkado (faltam libs do PSP) e NAO executado em PSP/PPSSPP.

Atualizacao v021: j2c v3 — rotulos (break/continue) tratados; sobrecargas resolvidas por aridade e tipo; campo static x metodo sem clash; typedefs do AST; concatenacao via J2C_CONCAT. TCBManajer: erros C 304 (v018) -> 34; completos 113 -> 208. android_psp_compat: sem alteracao de codigo nesta versao. video_converter extract-audio: qualidade padrao 4 (aprovado pelo usuario, igual ao pmf_toolkit.bat).

Atualizacao v022 (E3 — player sceMpeg, parte escrita): PMF lido pack a pack do arquivo (vc_read_packs em video_core.c, testado no PC com o PMF sintetico e o 005.pmf real: bytes identicos a leitura inteira). Antes eram 7,6 MB na RAM no fhgb. video_psp.c: writeback de cache do trecho copiado para o ring e apos cada sceMpegAvcDecode (o Media Engine escreve na RAM, a GU le da RAM). Host: 8 suites, 318 verificacoes, 0 falhas. MIPS: 25/25 + video_psp.c compilam. Pendente: link e execucao no PPSSPP (teste final, combinado com o usuario).

Atualizacao v023 (porte do jogo, nao so o smoke test):
- **PSPDEV instalado e EBOOT compilado pela primeira vez** (pspdev v20261101, psp-gcc 15.2.0). `make` gera
  `EBOOT.PBP` (4,4 MB, com ICON0/ICON1/PIC0/PIC1/SND0 do pacote). E-002/E-003 fechados.
- **Executado no PPSSPP** (Xvfb + llvmpipe): o EBOOT sobe, o toolkit de UI desenha texto/botao/seekbar/EditText
  e o cursor virtual aparece (screenshot em `DOCUMENTATION/data/ppsspp_smoke.png`). `Tools/run_ppsspp.sh` automatiza.
- **Fontes Java completos localizados**: o zip traz `java/` (142 arquivos, 91 289 linhas) fora de `AndroidToPSP/`.
  Antes so existia o `PORT_J2C` (1 classe).
- **j2c v4** (`Tools/j2c.py`): indice global com heranca, `new`, arrays com comprimento, String, colecoes
  genericas, APIs Android resolvidas pelos headers da compatibilidade, `instanceof`, estaticos.
- **PORT_C/** (novo): 268 classes, 2 772 metodos, 74 074 linhas de C; 173 classes compilam sem erro;
  519 erros de C restantes (eram 2 503 na primeira rodada da v4). `jdk_shim.h` cobre java.io/nio/util usado.
- Nada do jogo roda ainda: falta fechar os 519 erros, closures (classes anonimas) e a entrada `game_main.c`.
