# Histórico consolidado do port AndroidToPSP (Tap Battle / GdGohan)

Rodadas em ordem do mais novo para o mais antigo. Substitui os `CHANGES_v007..v022.md`, `CHANGES_rodada5/6.md` e `CHANGES_historico_sessao.md` (conteúdo preservado abaixo).

---
## Rodada 7 — I/O de arquivos (save.bin zerado) e limpeza

Reproduzido no PC (`Makefile.game_host`): `base/assets/save.bin` ficava com **0 bytes** (padrão do asset: 12.906).

Causas e correções:
1. `OutputStream_write` escolhe socket ou arquivo por `s->fd >= 0`, mas `FileOutputStream_new/newPath/newAppend` usavam `calloc` (fd = 0): toda gravação ia para `send()` no descritor 0 e o arquivo ficava vazio. Agora `out.fd = -1` (`PORT_C/include/jdk_shim.h`).
2. `RandomAccessFile_new` abria qualquer modo diferente de `r` como `"wb"` (truncava, mesmo em `"rw"`). Agora `"rw"` abre `r+b` (cria `w+b` se não existir) e não trunca.
3. `Utility_writeDataFile__0/__1/__2` reescritas: `.write()`/`.flush()` eram `J2C_TODO` (expandem para 0), o `__2` passava string onde o shim espera `File*`; não abrem (nem truncam) o destino quando os dados são NULL; criam a pasta pai.
4. `Utility_readDataFile__0`: o `.exists()` do Java se perdeu (`!File_new2(...)` era sempre falso), então o `save.bin`/`.png`/`.bin` padrão nunca era copiado dos assets; `Context_getFilesDir` (const char*) era usado como `File*`.
5. Tradutor (`Tools/j2c.py`): `FileOutputStream`/`FileInputStream` ligados a `OutputStream`/`InputStream` em `ANDROID_PARENT`; `.write/.flush/.read` deixam de virar `J2C_TODO` na próxima regeneração. 9/9 testes de regressão do tradutor passam.
6. Mesmo `J2C_TODO` corrigido à mão em `SoundEffect_copyAssetToInternal`, `AndroidData_moverArquivoSAF`, `ImageDecoder` (frames APNG), `GameData_isZipFast`, `IndexedImageHelper_loadActPalette`, `NinePatchLoader_loadFromFile`.
7. Novo `PSP/android_psp_compat/test/test_io.c` (regressão dos itens 1 e 2; compila e roda no PC).

Validação: jogo no PC até a tela de título; `save.bin` gerado byte a byte igual ao padrão. **Não** validado no PPSSPP/PSP (sem pspdev no ambiente): refazer o build e testar.

Limpeza: removidos `PORT_J2C` (saída do tradutor v021, não compilada, substituída por `PORT_C`), artefatos de build (`host_obj`, `tcb_host`, `EBOOT.PBP`, `TCB_PSP.elf/.prx`), `__pycache__` e os `AndroidToPSP_v011..v022.patch` (histórico já está no código atual).

---
## Rodada 6

# Rodada 6 — o jogo chega na tela de título (PPSSPP e PC)

Base: handoff com projeto v030 + rodada 5. Resultado desta rodada, testado no PPSSPP 1.20.3 (headless,
GPU software, x86_64) com os assets do handoff:

- **0 acessos inválidos à memória** (antes: 100) e nenhuma instrução inválida.
- Logos de abertura com fade, intro animada e **tela de título completa**, com texto japonês.
- Captura do PPSSPP no quadro 1400: logo DRAGON BALL TAP BATTLE + Shenron + créditos.

## Ferramenta nova: o jogo inteiro roda no PC (AddressSanitizer)

`PSP/android_psp_compat/test/host_game.c` + `Makefile.game_host`: o mesmo boot do `game_main.c`, mas com
um rasterizador por software que salva capturas `.ppm`. Compilado em 32 bits (`-m32`, o C gerado assume
ponteiros de 32 bits) e com `-fsanitize=address`, cada acesso inválido sai com **arquivo:linha e pilha**.
Foi assim que todos os bugs abaixo foram achados.

    cd projeto/PSP/android_psp_compat
    make -f Makefile.game_host -j12                  # precisa de gcc-multilib
    HOST_ROOT=/pasta/com/assets HOST_FRAMES=900 HOST_SHOT_EVERY=100 ./tcb_host

Variáveis: `HOST_SHOT_DIR` (capturas), `HOST_TRACE_GL=<quadro>` (lista os draws daquele quadro),
`HOST_TRACE_STATE=1` (fade/objetos ativos), `HOST_DUMP_TEX=1` (salva as texturas), `HOST_LOCALE`.
Sem ASan (para medir heap): `make -f Makefile.game_host SAN= OUT=tcb_host_plain OBJD=host_obj_plain`.

No PSP: se existir `ms0:/PSP/GAME/TCB/emushot.txt` com um número de quadro, o `game_main` pede uma
captura ao PPSSPP nesse quadro (`sceIoDevctl("kemulator:", 0x20)`); numa PSP real não faz nada.

## Causas da tela preta / dos acessos inválidos (corrigidas)

1. **`onCreate()` nunca rodava no PSP** → `ConfigData` e os arrays por personagem (`bCardLevelBuf`,
   `bCharIndex`...) ficavam com tamanho 0. Novo `touhouflowerstap_pspCreate()` (chamado no boot).
2. **`Graphics2D_flash`/`flashFixed` não copiavam os vértices** (`_vertexBuffer[0].put(_vertex[0])`), nem
   cores/UV no caminho de shader → todos os sprites com tamanho zero. Novo `ShortBuffer_putArray`.
3. **javalang perdia o unário dentro de parênteses**: `(short)(-y)` virava `(short)(y)` (e `(i++)`
   perdia o `++`) → imagens de cabeça para baixo. Correção no tradutor (patch do parser) + PORT_C.
4. **`glEnable(GL_BLEND)`, `glBlendFunc`, `glViewport`... descartados** (`GL10.glX` sem `GL10_glX` na
   camada). O tradutor agora cai nas funções GL globais; constantes GL de blend adicionadas.
5. **Alfa premultiplicado**: no Android `GLUtils.texImage2D` sobe o Bitmap premultiplicado e o jogo
   usa `GL_ONE, GL_ONE_MINUS_SRC_ALPHA` (drawMode 3). A camada subia alfa "reto" → transparente = branco.
6. **`SpriteData_Init`**: `isTextureEntry` ficou `J2C_TODO` (=0) → texturas dos sprites (título)
   nunca carregavam. Agora usa `GameData_isTextureEntry`.
7. **Literais `char` não-ASCII** (`'ꀀ'` → `'ꀀ'` em C = 0xEA8080): máscaras de flags da animação
   erradas. 142 literais corrigidos; o tradutor agora emite número (`0xa000`).
8. **`new String(bytes, ...)` virava NULL** (J2C_TODO) → `GetString` sempre NULL → tela de erro 77.
   Novos `Str_fromBytes*`, `J2C_strFromBytesCS` e conversor **Shift_JIS→UTF-8** (`PORT_C/j2c_sjis.c`,
   os textos do jogo são Shift_JIS). `decodeWithFallback` = UTF-8 se válido, senão Shift_JIS.
9. **`List.toArray()` devolvia a própria lista** (NewMenu, CharStore, PreBattle...). Novo
   `J2CList_toArray`; `CharStore_mergeCatalogs` reescrito.
10. **`AssetManager_list(..., NULL)`** derreferenciava o contador NULL e o resultado não era array Java.
    Novo `AssetManager_listJ`.
11. **`"gdgohan".getBytes()`** saía como literal C cru (sem tamanho) → leitura fora do array.
12. **`Arrays.copyOf` pendentes** em touhouflowerstap (punham NULL nos arrays de personagem), Utility,
    PacSpriteReader, NinePatchLoader, SoundEffect, ImageDecoder.

## Memória da PSP

- `Utility_getBytes` e `Stream_readAll` liam com buffer que dobra de tamanho (pico ~4x o arquivo).
  Agora leem arquivo comum direto no tamanho exato.
- Texturas no backend GU em **RGBA4444** (metade da RAM; `TEX_32BIT=1` em `gles_psp.c` volta a 8888).
- **`PSP_LARGE_MEMORY = 1`** e `PARAM.SFO` sempre regenerado: o SDK atual gera `MEMSIZE=2`, que o
  PPSSPP ignora, e o `PARAM.SFO` antigo da pasta não era refeito → heap de só ~18 MB.
- Pico medido até a tela de título: ~44 MB de heap (com uma fonte de 9 MB). **Não cabe na PSP-1000**
  (24 MB); precisa PSP-2000/3000/Go ou PPSSPP.

## Fluxo offline

O caso 60 pedia "初回データをダウンロードします。" (baixar dados iniciais) e as consultas HTTP de boot.
No port (`TCBManajer_pspOffline = true`) ele marca `ConfigData[12533]=1`, salva e vai direto ao título
(693), como o caso 99 faz após a descarga. Os dados já estão em `assets/`.

## Fonte (necessária para o texto japonês)

O jogo só tem textos em japonês. A camada carrega `ms0:/PSP/GAME/TCB/font.ttf` (ou `.ttc`/`.otf`, ou
dentro de `assets/`) como fonte padrão; sem ela, os caracteres japoneses saem como `?`.
Incluída: **M PLUS 1p Regular** (SIL OFL, 1,7 MB, TrueType) em `paquete_psp/PSP/GAME/TCB/font.ttf`,
com a licença ao lado. Cobre 100% dos 452 caracteres de `text00.pac`. Com ela o pico de heap até o
título fica em ~37 MB. O log mostra `[4/Typeface] fonte padrao: ms0:/PSP/GAME/TCB/font.ttf`.

## Tradutor (Tools/j2c.py)

Correções 3, 4, 7, 8, 9, 10, 11 também no tradutor; `Tools/templates/` atualizado (runtime + j2c_sjis.c).
`test_j2c_regressions.py`: 9 testes (1 novo cobrindo esta rodada), todos OK.

## Pendências

- Entrada: a tela de título espera toque; testar o cursor/emulação de toque com os botões na PSP real.
- Escolha de personagem/batalha ainda não exercitadas (só até a tela de título).
- ~3.900 `J2C_TODO` restantes (muitos em Bluetooth/Views Android, não usados no PSP).
- Sem coletor de lixo: monitorar o heap (`log.txt` mostra "heap usado" em cada SetLoad).

---
## Rodada 5

# Rodada 5 - projeto v030_86c734 (upload) + java_4ee696 + game_resources_1

Estado do upload: ja trazia as correcoes da rodada anterior (clinit, arraycopy, AssetManager_openIS).
Faltavam e foram reaplicadas/adicionadas:
1. jdk_shim.h: InputStream_readBuf devolve -1 no fim do arquivo (fread/recv devolviam 0 -> laco infinito
   em Utility_getBytes). InputStream_readArray devolve -1 para buffer sem tamanho.
2. Utility.c: Utility_getBytes(NULL) -> NULL (guarda reaplicada; a regeneracao a havia perdido);
   alocacao preguicosa de Utility_bo/Utility_arr.
3. Tradutor: AssetManager.open -> InputStream (AssetManager_openIS) no indice EXT; sites de
   Utility/GameData/MenuSkin/Screen/SoundEffect/StringTexture ajustados.
4. Arrays.copyOf / copyOfRange: novos helpers J2C_arrcopyOf / J2C_arrcopyRange (runtime template e PORT_C),
   mapeamento no tradutor (arrays_call). TCBManajer: 15 sites de copyOf substituidos (expandSlots/expandSlots2).
   Restam placeholders de copyOf em outros arquivos (ver grep 'Arrays.copyOf').

Resultado (fixup ligado, 90 s no PPSSPP): sem instrucoes invalidas; sem laco infinito; 18 quadros;
100 acessos invalidos a memoria; tela preta.
Diagnostico: task 686 chama SetLoad; o laco de SetLoad completa as 33 iteracoes com ponteiros validos.
Os acessos invalidos ocorrem depois de SetLoad (restante de 686 ou laco seguinte). Proximo passo:
instrumentar TCBManajer_Run depois de Game(686) e o retorno de SetLoad.

---
## v022

# CHANGES v021 -> v022
- PSP/android_psp_compat/src/video_core.{h,c}: vc_read_packs (leitura de N packs do PMF por posicao).
- PSP/android_psp_compat/src/video_psp.c: PMF por arquivo (sem buffer inteiro); writeback de cache no ring e apos sceMpegAvcDecode; include psputils.h (PSP).
- PSP/android_psp_compat/test/test_pmf_stream.c (novo): PC; compara leitura por pack com o arquivo inteiro (sintetico e real).
- PSP/android_psp_compat/Makefile.host: alvo test_pmf_stream; VIDEO_MS.
- DOCUMENTATION: PROGRESS, DECISIONS (D-048..D-050), ERRORS (E-011).
Verificacao: host 8 suites / 318 verificacoes OK com fhgb (PMF/mascara/OGG); MIPS: camada inteira compila com headers do PSPSDK.

---
## v021

# CHANGES v020 -> v021
- Tools/j2c.py v3: rotulos Java (goto), sobrecargas (Cls_nome__k), campo static x metodo sem clash (Cls_m_nome), typedefs do AST (E-009), concatenacao J2C_CONCAT/J2C_CONCAT_I, j2c_externs.h para campos estaticos de classes nao traduzidas.
- PORT_J2C/: regenerado (TCBManajer 34 erros de C, antes 304); j2c_runtime.h com helpers de String (D-045).
- Tools/video_converter.py: extract-audio com qualidade padrao 4 (D-013 atualizada).
- DOCUMENTATION: PROGRESS, DECISIONS (D-013, D-045..D-047), ERRORS (E-009, E-010), TODO.
Nao alterado: PSP/android_psp_compat (ja verificado na v020).

---
## v020

# CHANGES v019 -> v020
- PSP/android_psp_compat/test/test_video.c: duracao esperada do audio vira parametro (argv[2]); sem parametro exige apenas > 0. (E-008)
- PSP/android_psp_compat/Makefile.host: VIDEO_MS (duracao em ms) passado ao test_video.
- Tools/mips_syntax_check.sh (novo): compila src/*.c da camada com mipsel-linux-gnu-gcc e headers do PSPSDK.
- DOCUMENTATION: PROGRESS, ERRORS (E-008), DECISIONS (D-043, D-044).
Verificacao: host 7 suites / 307 verificacoes OK com fhgb.pmf/.mask/.ogg; MIPS 25/25 objetos OK.
Nao incluido no zip: fhgb.pmf (7,6 MB) e fhgb.ogg — gerados por pmftools/ffmpeg (comandos em PROGRESS).

---
## v019

# CHANGES v018 -> v019
Base: AndroidToPSP_v018 (ASSETS sem alteracoes). Entrada: respostas do usuario ao questionario + 003.png, 002.png, fhgb.mp4.

## Tools/j2c.py v2
- Cada expressao devolve (codigo C, tipo Java estimado) (expr_ct).
- Indice INDEX de campos/metodos/estaticos/tipos de retorno de todas as classes do --known-dir (index_file).
- Chamadas e campos encadeados (a.b().c, this.m().f, a.x[i].y()) resolvidos pelo tipo; sem tipo -> TODO com motivo exato.
- Novos motivos explicitos: campo/metodo de primitivo, length de array, metodo de array, inexistente no indice.
- Medicao (TCBManajer, 333 metodos): TODO de "seletor MethodInvocation" 4096 -> 0; completos 113 -> 199; erros C 304 -> 153.

## PORT_J2C/
- Regenerado com j2c v2 (6 classes + extras do mesmo projeto). README atualizado.

## Entradas analisadas (nao entram no build)
- fhgb.mp4: 854x480, 30 fps, 108,09 s, H.264 + Opus; contem cabecalho EBML (Matroska/WebM), nao MP4 (ver DECISIONS D-036). Alpha: nao. Precisa reduzir para 480x272.
- 002.png: 512x512 RGBA (cabe no limite de textura do PSP, sem tiles).
- 003.png: 960x324 RGBA (mesmo tamanho do 005.webm; excede 512, usa tiles v012).

## Pendente (nao feito nesta versao)
- Helper de concatenacao de String; struct de array com tamanho; try/catch real.
- Build PSP (psp-gcc) continua nao validado.

---
## v018

# CHANGES v017 -> v018
Base: AndroidToPSP_v017.zip (ASSETS/apk sem alteracoes). Entrada: java__1_.zip.
Criados:
- PSP/android_psp_compat/src/bgm.{h,c}: player de BGM sobre o MediaPlayer/mixer existente. Bgm_control = MPControl(i) (se toca: pausa; senao agenda start em i s); Bgm_stopForVideo = sequencia do STOPBGM:1 (pausa se toca e entao MPControl); Bgm_update dispara o start agendado.
- PSP/android_psp_compat/test/test_bgm.c: 8 verificacoes com 005.ogg, incluindo o gancho do video (STOPBGM:1).
- Tools/j2c.py: tradutor Java -> C (javalang). Subconjunto: campos, metodos, controle de fluxo, arrays primitivos, chamadas, try/catch aproximado (J2C_REVIEW), TODO para o resto. Relatorio por metodo e por motivo.
- PORT_J2C/: saida gerada do TCBManajer, GlobalWork, ObjReq, TCB, GameData e Controller, com README. Nao entra no build do PSP.
Modificados:
- src/game_video.{h,c}: GvBgmHook (GameVideo_setBgmHook); STOPBGM e lido por regra e disparado no mesmo ponto do Java (MPControlNonStaticSlow).
- Makefile (bgm.o), Makefile.host (test_bgm), DOCUMENTATION/DECISIONS.md.
Verificacao: suite do host 0 falhas; test_bgm 8 verificacoes; test_game_video 27.
Estado do TCBManajer (tradutor): 324 metodos -> 108 completos, 19 com try/catch aproximado, 197 com TODO. Erros de checagem C: 2570 -> 299 apos ajustes do tradutor (restantes listados em PORT_J2C/README.md).

---
## v017

# CHANGES v016 -> v017
Base: AndroidToPSP_v016.zip (ASSETS/apk sem alteracoes). Entrada: java__1_.zip (codigo Java do jogo).
Modificados:
- PSP/android_psp_compat/src/game_video.{h,c}: estado de pausa como no Java: dialogisshow (sobe so em PAUSE 1/3 quando o overlay abre), pausegm e VideoTimeFS (armados pelo SoundEffect ao tocar SE/BG com regra PAUSE 1/3). Novas funcoes: beginSE/beginBG/beginBGSE (armam, UMA vez por SE/BG), canPlay (checagem repetida, equivale ao while(pausegm) do Java), afterSE (Video.Video + VideoBGSE) e afterBG (VideoBG + VideoBGSE). Removido dialogshow (sem leitor no codigo Java: ver D-027).
- PSP/android_psp_compat/test/test_game_video.c: 27 verificacoes (inclui cadeia completa de pausa de SE com o video real).
- DOCUMENTATION/DECISIONS.md.
Verificacao: suite do host 0 falhas; test_game_video com /mnt/user-data/uploads: 27 verificacoes, 0 falhas.
Ainda NAO portado: SoundEffect (player de BGM, STOPBGM/MPControl), BackDestruction, TCBManajer (PlayerType, iBackNo, fila de SE/PlaySE2), VideoTexture (rota 2). O loop do jogo precisa respeitar canPlay (o Java bloqueia a thread).
Arquivos Java lidos: Video.java, SoundEffect.java (playSE, MPControlNonStatic*, MPControl, playBgm), TCBManajer.java (PlaySE2Impl, PushSE).

---
## v016

# CHANGES v015 -> v016
Base: AndroidToPSP_v015.zip (ASSETS/apk sem alteracoes). Entrada: java__1_.zip (codigo Java do jogo, 142 arquivos).
Criados:
- PSP/android_psp_compat/src/game_video.{h,c}: port de Video.java (rota 1, sobreposicao). Le Config/Video.dac, casa regras de SEPV (SE), BGPV (fundo) e BGPV+SEPV, replica o casamento PLAYER/CPU/BACKNO (com curingas -1) e os modos PAUSE 0..3, e o prazo TIME (segundos). Usa resolve + VideoPlayer da v015.
- PSP/android_psp_compat/test/test_game_video.c: 24 verificacoes (casamentos, prazos, toque nos modos 2 e 3, arquivo ausente, PAUSE invalido) com os arquivos reais copiados para uma pasta temporaria.
- CHANGES_v016.md, AndroidToPSP_v016.patch.
Modificados: PSP/android_psp_compat/Makefile (game_video.o); Makefile.host (test_game_video); DOCUMENTATION/DECISIONS.md.
Verificacao: suite do host 0 falhas; test_game_video com /mnt/user-data/uploads 24 verificacoes, 0 falhas.
Divergencias documentadas: um gatilho inicia so a primeira regra valida (o Java empilhava); novo gatilho substitui o ativo; TIME invalido ignora a linha (o Java aborta o arquivo).
Ainda NAO portado: ligacao com TCBManajer.PushSE/PlayerType/iBackNo (o estado GvState ainda e passado pelo chamador), VideoTimeFS, VideoTexture (rota 2).

---
## v015

# CHANGES v014 -> v015
Base: AndroidToPSP_v014.zip (ASSETS/apk sem alteracoes).
Modificados:
- PSP/android_psp_compat/src/video_psp.c: decodificacao sceMpeg implementada (ring buffer com callback sobre o PMF em RAM, sceMpegCreate, registro do stream de video, decodificacao AVC em 8888 com 512 de largura, paceamento pelo PTS de 90 kHz contra o relogio do audio, fim do video quando o stream acaba). sceMpegInit/Finish contados por player. Desenho com sprites GU por span da mascara usa o quadro decodificado.
- DOCUMENTATION/DECISIONS.md, DOCUMENTATION/VIDEO_STRATEGY.md (§15).
Verificacao:
- Assinaturas sceMpeg* conferidas contra o pspmpeg.h do PSPSDK (pspdev/pspsdk master, baixado do GitHub).
- video_psp.c compilado em modo PSP com os headers reais do PSPSDK (syntax + warnings com -Wall -Wextra): sem erros nem avisos do proprio codigo.
- Suite do host: 0 falhas; test_video com os arquivos reais: 21 verificacoes.
Limitacoes:
- Nao linkado nem executado no PSP: falta validar no PPSSPP (E3). Premissas a confirmar: a ordem dos bytes do sceMpegAvcDecode em 8888 coincide com GU_PSM_8888 (ABGR); RING de 128 packs e suficiente.
- Caminho de falha no PSP libera parcialmente (nao testado em hardware).
- Rota 2 (textura com loop) e ligacao ao jogo (Video.java/StoryMode) ainda nao feitas.
Aplicar o patch: cd <raiz com AndroidToPSP/> ; patch -p1 < AndroidToPSP/AndroidToPSP_v015.patch

---
## v014

# CHANGES v013 -> v014
Base: AndroidToPSP_v013.zip (ASSETS/apk sem alteracoes).
Criados:
- PSP/android_psp_compat/src/video_player.h: interface do player (OpenGame/update/draw/done/close).
- CHANGES_v014.md, AndroidToPSP_v014.patch.
Modificados:
- src/video_core.{h,c}: vc_resolve (ordem: caminho .pmf; caminho com cabecalho PSMF validado por conteudo; troca direta stem.pmf; mascara e audio opcionais ao lado do PMF); vc_fs_stdio; vc_fullscreen_spans (sem mascara = tela cheia).
- src/video_psp.c: VideoPlayer_openGame(caminho do jogo) resolve os arquivos, valida o PMF, monta spans, abre o OGG no MediaPlayer e inicia; relogio mestre = posicao do audio (senao, tempo de parede); termina quando o audio para ou a duracao passa; sem loop (D-012). Decodificacao sceMpeg continua TODO(E3).
- test/test_video.c: resolucao com sistema de arquivos falso (6 casos), PMF/mascara/audio reais (64321 ms), player abre no PC.
- Makefile.host: test_video compila com SRC completo (MediaPlayer), argumento VIDEO_DIR.
- DOCUMENTATION/DECISIONS.md, DOCUMENTATION/VIDEO_STRATEGY.md (§14).
Verificacao no PC: suite completa 0 falhas; test_video com /mnt/user-data/uploads: 21 verificacoes, 0 falhas.
Limitacoes: sem psp-gcc; sceMpeg nao validado; ligacao do VideoPlayer ao jogo (chamada a partir de Video.java/StoryMode) ainda nao feita; rota 2 nao implementada.
Aplicar o patch: cd <raiz com AndroidToPSP/> ; patch -p1 < AndroidToPSP/AndroidToPSP_v014.patch

---
## v013

# CHANGES v012 -> v013
Base: AndroidToPSP_v012.zip (inclui ASSETS/apk, extraido do APK; sem alteracoes nesta versao).
Criados:
- PSP/android_psp_compat/src/video_core.{h,c}: logica portavel de video (testavel no PC): validacao do PMF (PSMF + packs de 2048 bytes), stem do caminho (Story/fhgb.mp4 -> Story/fhgb), mascara -> spans por linha (limiar 128), relogio de quadros (29,97 fps).
- PSP/android_psp_compat/src/video_psp.c: player PSP (sceMpeg) - ESQUELETO. Abre stem.pmf/.mask, desenha a cor em sprites GU por span da mascara. No PC e um stub. NAO COMPILADO com psp-gcc; os TODO(E3) marcam o que falta (ring buffer, sceMpegCreate, decodificacao AVC, CSC YCbCr->RGBA, audio via MediaPlayer).
- PSP/android_psp_compat/test/test_video.c: testes sinteticos + com 005.pmf/005.mask reais (argumentos).
- CHANGES_v013.md, AndroidToPSP_v013.patch.
Modificados: PSP/android_psp_compat/Makefile (video_core.o, video_psp.o, -lpspmpeg); Makefile.host (test_video, VIDEO_PMF/VIDEO_MASK opcionais); DOCUMENTATION/DECISIONS.md; DOCUMENTATION/VIDEO_STRATEGY.md (§13).
Verificacao no PC: suite completa 0 falhas + test_video com 005.pmf (2618 packs, cabecalho @12 confere) e 005.mask (445 spans, cobertura = 103544 pixels, igual a contagem direta).
Limitacoes: sem psp-gcc aqui; a parte sceMpeg nao foi validada; audio do video (OGG) ainda nao ligado ao VideoPlayer; rota 2 (textura com loop) nao implementada.
Aplicar o patch: cd <raiz com AndroidToPSP/> ; patch -p1 < AndroidToPSP/AndroidToPSP_v013.patch

---
## v012

# CHANGES v011 -> v012
Criados: PSP/android_psp_compat/src/gles_tiles.{h,c} (texturas > 512 divididas em tiles no runtime); PSP/android_psp_compat/test/test_tiles.c; CHANGES_v012.md; AndroidToPSP_v012.patch.
Modificados: PSP/android_psp_compat/src/gles_core.c (tex_release; glTexImage2D cria grade de tiles para texturas > 512; submit desenha tiles com recorte de triangulos); PSP/android_psp_compat/Makefile (gles_tiles.o); PSP/android_psp_compat/Makefile.host (test_tiles); PSP/android_psp_compat/test/test_all.c (teste de textura 1024x600 = 6 draws; contagem de draws do GL10 ajustada para 8); DOCUMENTATION/DECISIONS.md.
Decisao: a divisao e feita pelo codigo, sem alterar os arquivos do jogo (sem 000_part1/_part2).
Limitacoes: GU_REPEAT nao funciona em textura tiled (so clamp); linhas/pontos desenhados com textura tiled sao ignorados; um tile = 510 texels + 1 de borda de cada lado.
Verificacao: host (gcc): 108 + 57 + 31 + 55 verificacoes + test_tiles, 0 falhas. NAO compilado com psp-gcc.
Aplicar o patch: cd <raiz com AndroidToPSP/> ; patch -p1 < AndroidToPSP/AndroidToPSP_v012.patch (patch gerado de v011 -> v012, somente texto; ASSETS/ vao no zip).

---
## v011

# CHANGES v010_2 (usuario) -> v011
Criados: Tools/alpha_stability.py; DOCUMENTATION/data/video_005_alpha_stability.json; CHANGES_v011.md; AndroidToPSP_v011.patch.
Modificados (so docs): DOCUMENTATION/{VIDEO_STRATEGY,AUDIT_PHASE1,DECISIONS,ERRORS,PROGRESS,TODO,CHECKPOINT}.md.
Removido: AndroidToPSP_v010.patch. Tools/pmftools e codigo C: inalterados (identicos ao v010_2).

---
## v010

# CHANGES v009 -> v010
Criados: PSP/android_psp_compat/test/manual_video_audio_ogg.c; CHANGES_v010.md; AndroidToPSP_v010.patch.
Modificados: Tools/video_converter.py (extract-audio + autoteste); DOCUMENTATION/{VIDEO_STRATEGY (§8),MEDIA_CONVERSION,DECISIONS (D-013,D-014),ERRORS (E-005),PROGRESS,TODO,CHECKPOINT (010)}.md.
Removido: AndroidToPSP_v009.patch. Codigo C da camada (src/include): inalterado.

---
## v009

# CHANGES v008 -> v009
Somente documentação: DOCUMENTATION/{VIDEO_STRATEGY (§7),MEDIA_CONVERSION,DECISIONS (D-012),PROGRESS,TODO,CHECKPOINT (009)}.md; CHANGES_v009.md; AndroidToPSP_v009.patch. Código inalterado (idêntico à v008).

---
## v008

# CHANGES v007 -> v008
Criados: DOCUMENTATION/data/video_005_probe.json, video_005_alpha.json, video_005_alpha_matte_frame0.png; AndroidToPSP_v008.patch (diff de texto v007->v008).
Modificados: Tools/video_converter.py (subcomando alpha + autoteste); DOCUMENTATION/{VIDEO_STRATEGY,MEDIA_CONVERSION,DECISIONS,PROGRESS,TODO,CHECKPOINT}.md.
Removido: AndroidToPSP_v007.patch. Código C da camada: inalterado (idêntico à v007).

---
## v007

# CHANGES v006 -> v007
Criados: Tools/video_converter.py; PSP/android_psp_compat/src/demo_main.c; DOCUMENTATION/VIDEO_STRATEGY.md; DOCUMENTATION/PSP_PACKAGE_ASSETS.md;
ASSETS/PSP_PACKAGE/{ICON0.PNG,ICON1.PMF,PIC0.PNG,PIC1.PNG,SND0.AT3,SAVE.PNG,SAVE2.PNG,MODICON.PNG} (de resources.zip, sem alteracao); AndroidToPSP_v007.patch (diff de texto).
Modificados: PSP/android_psp_compat/Makefile; .github/workflows/build.yml; DOCUMENTATION/{AUDIT_PHASE1,DECISIONS,ERRORS,MEDIA_CONVERSION,PROGRESS,TODO,CHECKPOINT}.md.
Nao alterados: todo o restante do codigo C da camada (identico a v006), SOURCE/, Tools/audit_java.py, Tools/classdump.py.
Aplicar o patch (somente texto): cd <raiz que contem AndroidToPSP/> ; patch -p1 < AndroidToPSP/AndroidToPSP_v007.patch  (os binarios de ASSETS/ vao no zip, nao no patch).

---
## Histórico de sessão (anterior)

# Sessao sobre AndroidToPSP_PROJECT_v030_1 (teste no PPSSPP x86_64 1.20.4)

Base: v030_1 enviado pelo usuario. Ja trazia: correcao do literal -1 (prefix_operators), 8 testes de regressao do tradutor (passam).

## Achados
1. Build com NO_FIXUP_IMPORTS=1 (padrao do Makefile) -> o EBOOT falha antes de main com
   "MIPSCompileOp: Invalid instruction" no PPSSPP 1.20.4 x86_64. Com NO_FIXUP_IMPORTS=0 o boot segue.
   O README do projeto diz que a variante sem fixup foi testada com PPSSPP ARM64; nao reproduzimos isso.
   Recomendacao: usar fixup por padrao at e confirmar em PPSSPP ARM64 antes de trocar.
2. Regeneracao do PORT_C trouxe de volta J2C_TODO("String.toCharArray") (em decode_B, TCBMan_2 e
   DatExtractor). Causa dos 99 acessos invalidos de 2 bytes.

## Correcoes aplicadas
- Tools/j2c.py: 'toCharArray' mapeado para Str_toCharArray(code).
- Tools/templates/j2c_runtime.h e PORT_C/j2c_runtime.h: helper Str_toCharArray.
- PORT_C/TCBManajer.c, TCBMan_2.c: chamadas trocadas por Str_toCharArray.
- PORT_C/DatExtractor.c: for-each sobre toCharArray -> laco por bytes da string.

## Resultado (fixup ligado, 60 s no PPSSPP)
- Invalid instruction: 0 (antes 9 no build sem fixup).
- Acessos invalidos: 27 (antes 99).
- Frames rodam; tela ainda preta.

## Proximo
- Ver os 27 acessos restantes (NULL + offset pequeno).
- Seguir o despacho de TCBManajer_Game para a tarefa 682 com o -1 ja correto e verificar se o
  laco de tarefas cria a tela de titulo.

## Rodada 2 (java_1.zip)
- java_1.zip = mesmos 142 .java usados antes (TCBManajer.java identico). Permite regenerar o PORT_C.
- Regeneracao com o tradutor v030_1: toCharArray agora sai como Str_toCharArray (TCBManajer, TCBMan_2, DatExtractor).
- Tools/j2c.py: for-each sobre s.toCharArray() vira laco indexado sobre um array criado uma vez
  (antes saia como J2CList e nao compilava). Testes de regressao: OK.
- Build com fixup + PPSSPP 50 s: 0 instrucoes invalidas, 27 acessos invalidos, frames rodam, tela preta.
- Nota: a regeneracao completa difere do PORT_C enviado em ~104 arquivos; nao substitui o PORT_C inteiro.

## Rodada 3 (inicializacao estatica)
- Causa do bloqueio do despacho: Java `public static int md = -1` (e md2, pending, TYPE_*, etc.) nao era
  inicializado em C: o tradutor ignorava campos static com valor (so gerava blocos static).
  Com md = 0, a tarefa 682 virava md=0 e era pulada para sempre.
- Tools/j2c.py: campos static com inicializador entram em `X__clinit()`; j2c_all.h ganha
  `j2c_clinit_all()`. Regeneracao (java_1.zip): 100 classes com clinit, 644 inicializadores de static.
  Testes de regressao: OK.
- PORT_C: 100 funcoes __clinit anexadas aos arquivos existentes (com prototipos nos headers);
  j2c_all.h recebe j2c_clinit_all() (apenas classes presentes); J2C_NULLARR -> NULL (este tradutor usa ponteiros).
- Resultado com clinit ligado: o boot passa a falhar em TCBManajer_InitGameData -> GameData_Init__0 /
  GetResData2 (99 acessos invalidos). Causa: as tabelas estaticas agora tem dados reais e o carregador
  entra num caminho que nao era alcancado antes. Esta falha e o proximo ponto a investigar.
- Por isso, em game_main.c a chamada j2c_clinit_all() ficou DESLIGADA. Com ela desligada, o build
  continua em 27 acessos invalidos e 18 quadros (estado anterior).
- Arquivos: EBOOT_v030_1_fixup_fix3.PBP (clinit desligado), v030_1_arquivos_alterados.zip (fontes alterados),
  fixes_v030_1_rodada3.diff, j2c_v030_1_clinit.py.

## Rodada 4 (carregamento de dados e despacho das tarefas) -- ESTADO ATUAL
Correcoes (todas no PORT_C e/ou tradutor):
1. jdk_shim.h: FileInputStream_new/newPath dereferenciavam NULL quando o arquivo nao existe
   (copiava memoria do endereco 0). Agora retorna NULL. Utility_getBytes(NULL) -> NULL.
2. jdk_shim.h: AssetManager_openIS(am, path) embrulha o FILE* num InputStream. Os sites que usavam
   AssetManager_open(...) como InputStream (GameData, MenuSkin, Screen, SoundEffect, StringTexture, Utility)
   passam a usar AssetManager_openIS. (Antes: FILE* lido como InputStream -> memoria errada.)
3. Tradutor: System.arraycopy saia como 'J2C_arraycopy;' sem argumentos (copia perdida). Agora gera
   J2C_arraycopy(src, sp, dst, dp, n, sizeof(*(dst))). GameData.c regenerado com o tradutor corrigido.
4. Campos static com valor (md = -1 etc.) agora em __clinit; j2c_clinit_all() chamado em game_main antes de
   TCBManajer_Init (100 classes).
Resultado: o despacho das tarefas funciona: md 682 -> 676 -> 683 ...  (antes parava em md=0).
Estado: AINDA SEM TELA. Faltam 99 acessos invalidos (enderecos 0x278, 0x0 e 0x2831), provavelmente em
desenho/objetos (TCBManajer_DrawSprite / SpriteData) ainda nao investigados.
Pendencias do tradutor: 71 sites de System.arraycopy ja existentes no PORT_C ficaram comentados como
J2C_TODO (perda de copia). Regenerar as classes ou corrigir a mao com o Java. 
Arquivos: EBOOT_v030_1_rodada4.PBP, v030_1_arquivos_alterados.zip (219 arquivos fonte alterados).


## Rodada 9
Reaplica a rodada 8 (ausente no zip v3), corrige áudio (InttoString, BGM, SoundPool), libera .pac, log em buffer, 333 MHz, swizzle/cache de bind. Detalhes: CHANGES_rodada9.md.

## Rodada 13
Câmera no cenário da luta, VR (celular, lado a lado, OpenXR, 3D do 3DS), cursor na luta em aparelhos sem toque, `Z` tocando nos menus, L/`Q` no ícone do
personagem, painéis da colisão por tipo de botão e `Alt+Enter`. Sala de música refeita (ficava preta), loja com Zeni, loja online, banner do `news.ini`, eventos com dados
ausentes marcados como indisponíveis e botão de posicionar botões removido das opções. Nos consoles e celulares ainda não foi testado. Detalhes: `platforms/CAMERA_VR.md` e o
`README.md` da raiz.

## Telas originais da loja e da sala de música; botão A nos minijogos da luta (2026-12-04)

- `PortMenu`/`OnlineStore` refazem as telas do Android (`smap_main.xml`, `musicroom.xml`, `OnlineStoreActivity`). As imagens vêm de `base/assets/Store/ui_*.png` e
  `base/assets/Config/MusicRoom/*.jpg`; sem elas o fundo é uma cor lisa.
- Com o gamepad fora da tela (`iMarkVisible == 1`), o botão A toca onde está o cursor. Na disputa de poder (tarefa 669) e nos painéis em sequência (671), cada apertada
  de A, B, X ou Y vale um toque (`Utility.panelTap`). Testado no PC com `TCB_CLASH`/`TCB_TAPS`.

## Personagens de MUGEN com os combos próprios (2026-12-04)

- `Tools/mugen_convert.py` cria o personagem em highmem e lowmem. `mugen_read.py` lê os arquivos do MUGEN, `mugen_moves.py` converte golpes e combos, `tcb_char.py` lê e grava
  os `.pac` do jogo. Uso e limites: `base/assets/info/MUGEN.md`.
- Testado no PC com dois personagens SFF v1. O SFF v2 (RLE8, RLE5, LZ5 e PNG) só foi testado com arquivos gerados. Nos consoles ainda não foi testado.
- `ComboEngine`: novas chaves `near` (distância máxima) e `flash=0` (cancela sem clarão); as linhas 9 a 12 da tabela de golpes agora entram pelo estado do supremo (923).
- Teste: `TCB_SEQ="z,,z"` aperta sequências de botões na luta, `TCB_KI=300` enche a barra.
- Os golpes do jogo também são trocados (tabela HDAT 4, golpes normais e projéteis), não só os combos.
- Teste: `TCB_MOVES=60` dispara cada golpe da tabela e mostra animação e dano.

## LAN, Mission 100 com câmera, cartas automáticas, 3DS, Wii U e Vita (2026-12-04)

- **LAN:** os objetos de conexão nasciam sem `__cls` (criadores em `overrides`), e toda chamada virtual devolvia 0: o jogo ia para a tela de erro. A leitura também
  passou a aceitar pacotes partidos. Testado com duas instâncias no PC, com e sem atraso; falta o Android.
- **Banner de novidades** ficava por cima do jogo ao sair do menu por um atalho: desligado também nos estados 272 e 765.
- **Câmera no cenário:** o segundo round não começava, porque o jogo mede o cenário (`iBackXSize`) no primeiro desenho de cada round e a câmera o escondia.
- **Cartas automáticas:** testavam todas as combinações e, com muitas cartas no save, não terminavam. Agora é um cálculo direto (`AutoCardTask.pickBest`).
- **Sala de música e loja:** as imagens vão no executável (`ui_defaults.c`, gerado por `Tools/make_ui_defaults.py`).
- **3DS:** na luta só uma tela é desenhada (`TCB_screens`). **Vita:** driver `VITA gxm`. **Wii U:** `nanosleep` com segundo argumento NULL quebrava o jogo; vídeo pela GPU.
  As correções de 3DS e Vita ainda não foram compiladas nem testadas. As do Wii U foram testadas no Cemu alterando o executável anterior.
- **Testes:** `TCB_LAN=s|c`, `TCB_EXTRA=2 TCB_WIN=1` (Mission 100 sozinho), `TCB_AUTOCARD=60`.
- **Detecção de luta:** `GameData_Init2` guardava um ponteiro para texto já descartado, e `TCB_inBattle()` errava. Era a causa de o 3DS desenhar a segunda tela na luta.

## Site e iPhone de 32 bits (2026-12-04)

- **Site:** `docs/index.html`, com funções, comparação com o original e plataformas. As imagens são capturas do port.
- **iPhone 4 a 5c:** job `ios-armv7` no CI (SDK do iOS 14.5, iOS 7 ou mais novo). Ainda não compilado nem testado.
- **iOS:** os dados são procurados na pasta Documents do app, que agora aparece no iTunes e no Arquivos.

## Transformações nos ports e lista de novidades (2026-12-04)

- **Transformações e animações XML não funcionavam nos ports:** o tradutor não entende `java.util.regex.Pattern.compile` por extenso e deixava o padrão vazio
  (`CharT.KV`, `Utility.CHAR_RE`). Use `import` e `Pattern.compile`.
- `CharT.formNodesFor` entrava em laço infinito com regras de ida e volta (0 vira 9, 9 vira 0): os conjuntos em C não usam `equals`. Agora compara por texto.
- Teste: `TCB_TRANSF=1`. No PC o personagem 0 virou o 9. A animação XML rodou sem travar, mas não foi conferida na tela.
- `NOVIDADES.md`: comparação com o código do jogo de 2013.

## Queda no PC, pasta única, menus, som do 3DS e rede do PSP (2026-12-04)

- **PC fechava ao abrir** com os arquivos padrão criados pelo `Utility`: divisão por zero em `getAspectRatio` (o `gamepad.cfg` é lido antes da primeira tela).
  Depois dela havia mais três: cor e catálogo da tela de seleção (`Color_parseColor`, `NewMenu.resolveRef`) e `Palette.slot` nunca criado.
  Teste sempre com uma pasta nova, só com `assets/`: com arquivos de `Config` vazios esses trechos não rodam.
- **Uma pasta só:** `ap_files_dir` usa `assets/`, ou `files/` se ela já existir ou se `assets/` for só leitura. A loja online guarda o arquivo trocado em `Store/Online/original`.
- **Menus de cenário e música** ligados nos ports, com a aparência do Android. Testados no PC: setas, confirmar, voltar, prévia da música e luta no cenário escolhido.
  Falta a tira de roupas e paletas (`Picker`). `TCB_KEYS` agora vale dentro dos menus; `TCB_MSTAGE=1|2` abre cada um.
- **3DS sem som:** faltava o `dspfirm.cdc`. Com um arquivo provisório o Azahar tocou. O código que o cria (`ctr_dsp.c`) ainda não foi compilado.
- **PSP em rede:** a leitura e a escrita usavam `recv`/`send` da libc numa conexão do `sceNetInet`. Além disso, no PPSSPP os sockets não bloqueiam, e as threads
  terminadas não eram apagadas (faltava memória para novas). Corrigido, ainda não compilado nem testado no PSP.
- **CI:** o job `host` falhava por `SDL_GetTicks` em `test_battle.c`.

## iOS 3, Linux ARM, JavaME, paletas e transformações (2026-12-04)

- **iOS 3:** vídeo em OpenGL ES 1.1 (`gles_es1.c`), sem SDL. Testado no PC com OpenGL 1.1. Job `ios3` ainda não rodou.
- **Linux ARM:** job `linux-arm` (64 e 32 bits, Debian 11). O programa usa o SDL2 do aparelho; na compilação entra uma biblioteca só com os nomes das funções.
- **JavaME:** versão reduzida com os golpes lidos dos `.dac`. Testada no PC: menus, luta, fim de round e quatro tamanhos de tela; 845 lutas simuladas entre CPUs sem erro.
  Os mapas de verificação do CLDC foram convertidos de volta e aceitos pela JVM.
- **Formato do cenário (`backNN.pac`):** o `cnv` tem 3 camadas de blocos de 32x32, com 96 por linha. Leitura em `recursos.py`, função `stage`.
- **Paletas:** o `Picker` funciona nos menus dos ports.
- **Transformações:** a volta à forma normal não acontecia, porque a regra comparava com o personagem registrado. Agora compara com a forma em uso. Teste: `TCB_TRANSF=1` ou `2`.
- **Wii U em OpenGL:** o mesmo arquivo funciona em Vulkan no Cemu. Provável limite da Intel HD 520.

## JavaME com M3G e música MIDI (2026-12-05)

- **JavaME com M3G:** o motor de 2013 roda em MIDP 2.1 + M3G. `Graphics2D` foi reescrito em M3G; texturas de 256 cores; texto do jogo convertido de Shift_JIS por tabela própria.
  Mudanças no motor: sem checagem de versão pela rede, controle de botões no primeiro uso, `String.split` trocado, tela de carregamento do `loading.png` atual.
  Testado no PC: abertura, menus, cartas, luta inteira até a tela de vitória. Memória medida na luta: ~3 MB do jogo + ~4 MB de texturas.
- **Música MIDI:** `javame/musica.c` acha o compasso, o tom, o baixo, a melodia, os acordes e a bateria de um `.ogg`.
  Conferido tocando o MIDI no sintetizador do Java: semelhança de notas de 0,65 a 0,82 com as originais, nas 13 músicas testadas.
- **Cabelo do Goku SSJ3 e do Gotenks (JavaME reduzido):** cabelo, cauda, asas e capa ficam presos a pontos de acerto e giram em volta deles.
- **iOS 3 e touchHLE:** funções que faltam no touchHLE, `getenv` e `setjmp` próprios. Falta rodar.
- **CI e ícone:** o job `javame` também compila, verifica e monta a versão M3G (artefato `TCB-JavaME-M3G`). A versão M3G ganhou o mesmo ícone da reduzida.
- **Torneio e Mission 100 na versão M3G:** menu antes do arcade, chave do torneio e cartão de cada luta, desenhados em M3G (`src/Modos.java`). Testado no PC até a luta do torneio.
- **Contagem de plataformas:** 15 com o mesmo código C, mais os celulares com Java (16 no site).
- **iOS 3, correção do CI:** em `ios3_rt.c`, os `\n` das strings do `__assert_rtn` e do `setjmp`/`longjmp` tinham virado quebras de linha. Em `build.sh`, os remendos dos `.tbd` agora funcionam quando o arquivo do SDK é um link.

## PacTool, Dump do gamedata e link do iOS 3 (2026-12-08)

- **PacTool.jar:** o `PacBuilder`/`RealPacBuilder`/`PacExtractor` do jogo como ferramenta (`projeto/Tools/pac_tool/`,
  comandos `build`/`pack`/`dump`/`dumpall`/`buildall`/`check`/`list`/`info`), compilada das mesmas fontes Java com stubs
  do app. Os montadores JavaME (`javame` e `javame-m3g`) passam a compilar a pasta `Dump/` de um mod em `.pac` antes de
  gerar os recursos (`Tools/pac_tool.py`, `--pac-tool`, `preparar_dump.py`); antes só `.pac` pronto funcionava.
- **Modo Dump:** `Compiler.loadSpecial` compila o Dump sempre (inclusive logo após a extração) e cai no `.pac` original
  se o Dump não carregar; `waitForExtraction` espera a pasta `Dump/<pac>` em vez do `.pac`. `BinExtractor` confere o BIN
  inteiro (não bloco a bloco) e grava tudo em `$RAW` quando o texto detalhado não volta byte a byte. Refletido no
  `PORT_C` (Compiler e BinExtractor, este com overrides).
- **iOS 3:** `_memset_pattern16` acrescentada ao `libsystem_platform.tbd` em `build.sh` e definida em `ios3_main.m`
  (erro de link armv7 do clang nos loops de preenchimento).
- **CI:** job `javame` compila o PacTool e roda `test_pac_tool.py` (PAC sintético → dump → build, e `prepare_assets`).
