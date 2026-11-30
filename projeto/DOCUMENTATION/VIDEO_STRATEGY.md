# VIDEO_STRATEGY — vídeo no PSP (PROPOSTA; nada implementado nem validado em PSP)

> **v011:** pipeline PMF do usuário (`Tools/pmftools`) reproduzido e verificado no PC; estabilidade do alpha medida em todos os quadros; enquadramento e E3 em §9. **v010:** o jogo tem **duas rotas** de vídeo e o áudio pode usar o decodificador OGG existente (§8). **v009:** o usuário confirmou o contexto de uso e que o alpha fixo é intencional (§7). **v008:** primeiro vídeo real recebido (`005.webm`) — ver §6; **muda a recomendação** (a opção C "sequência de quadros" é inviável para ele).

## 1. Evidências
**No código Android (lido):** o jogo reconhece **MP4** e **WebM** por assinatura (`FormatDetector.java`). Os vídeos são ligados a regras do arquivo-texto `Config/Video.dac`
(`SEPV:` disparado por efeito sonoro, `BGPV:` por fundo, com `PLAYER:/CPU:/BACKNO:/VIDEO:/TIME:`) e tocados por cima do jogo (`Video.java` → `VideoView`; `VideoTexture.java` copia quadros
para uma textura GL). **WebM com alpha VP8/VP9**: `WebmAlpha` indexa os blocos de alpha e `AlphaDecoder` decodifica à parte; o shader combina cor + alpha.
**Nos arquivos fornecidos:** `resources.zip/ICON1.PMF` é um **PSMF** (cabeçalho `PSMF0012`) com **H.264 480×272, 29,97 fps, yuvj420p, 53,7 s, ~436 kb/s, 2,9 MB** (ffprobe) — prova de que existe
um PMF/H.264 nessa especificação na posse do usuário (suponho que de um pacote funcional: **confirmar**). **Não foram enviados vídeos do jogo** (`apkResources.zip` não contém mp4/webm), então
resolução, duração, quantidade e se há áudio nos vídeos reais são **desconhecidos**.

## 2. Restrições do PSP (a validar)
RAM útil ~32 MB (PSP-1000); textura ≤512×512, potência de 2; sem shader (alpha de WebM precisa ser tratado fora do shader); PMF/H.264 **não carrega canal alpha**.

## 3. Opções
| | Como | Alpha | Custo/risco |
|---|---|---|---|
| A | PMF (PSMF + H.264) tocado com `sceMpeg` (`pspmpeg.h`) | **não** | decodificação em hardware; precisa de uma ferramenta que **gere PSMF** (o FFmpeg **não** tem muxer PSMF — a identificar/validar); áudio em ATRAC3+ no PMF; nunca testado aqui |
| B | decodificação por software (ex.: MPEG-1 com pl_mpeg) | via plano extra | CPU do Allegrex a 480×272 é o gargalo; não medido |
| C | **sequência de quadros** (texturas CLUT/4444, resolução/fps reduzidos) com temporização explícita | **sim** | RAM/armazenamento: a ferramenta já estima (`frame_sequence_estimate`); bom para efeitos curtos |
| D | omitir o vídeo no PSP | — | perde funcionalidade |

## 4. Recomendação provisória (a confirmar com dados reais)
* **MP4 opaco (fundos/BGPV longos): A.** **WebM com alpha (efeitos/SEPV curtos): C.** Evitar dois decodificadores simultâneos (cor + alpha) por custo.
* Manter **intacto** o parser de `Video.dac` (texto, independente do decodificador); o backend expõe uma interface equivalente a `VideoTexture`:
  `VideoPlayer_open/update(now_ms)/getTexture/close`, sincronizando por relógio único (`SystemClock_uptimeMillis`).
* Se os vídeos tiverem áudio: extraí-lo (AT3/WAV) e tocar pelo mixer, ou usar o áudio do PMF — decidir após o `probe`.

## 5. Experimentos necessários antes de implementar o conversor
E1. Usuário roda `Tools/video_converter.py probe <pasta_dos_vídeos> --report videos.json` e envia o relatório (resolução, fps, duração, alpha, áudio, tamanho total).
E2. Identificar/validar uma ferramenta que gere PSMF a partir de H.264 (e como o `ICON1.PMF` foi gerado).
E3. Compilar um player mínimo `sceMpeg` com PSPDEV e rodar no PPSSPP/hardware com o `ICON1.PMF`.
E4. Medir RAM de uma sequência de quadros real (efeito WebM) e decidir resolução/fps/formato.
Decisão final registrada como **D-010** em DECISIONS.md (hoje: PROPOSTA).

## 6. Evidência real: `005.webm` (v008) — dados em `data/video_005_probe.json` e `data/video_005_alpha.json`
| Item | Valor medido (ffprobe / ffmpeg com decodificador libvpx) |
|---|---|
| Container/codec | WebM, **VP8** com `ALPHA_MODE=1` |
| Resolução / fps / duração | **960×324**, 29,97 fps, **64,3 s** (~1927 quadros) |
| Áudio | **Opus**, 48 kHz, estéreo (o vídeo **tem som próprio**) |
| Tamanho / taxa | 14,5 MB, ~1,89 Mb/s |
| Alpha | **quase estático**: em 8 quadros espalhados (0…1926) só **≤0,17 %** dos pixels mudam; 45,5 % totalmente transparente, 54,3 % opaco, 0,2 % parcial; região não-transparente = x 124..704, y 0..324 (580×324) com borda curva diagonal (ver `data/video_005_alpha_matte_frame0.png`) |
| Conteúdo (quadro 500) | cena escura/cinematográfica (criatura entre nuvens) recortada pela máscara |

**Limites das conclusões:** é UM arquivo; o alpha foi amostrado em 8 quadros (hipótese "máscara fixa", não prova para todos); não sei **em que contexto** o jogo o usa (regra do `Video.dac`? `StoryMode`?).

### Consequências
1. **Opção C (quadros em RAM) está descartada para este vídeo**: a estimativa da ferramenta é ~286 MB em RGBA4444 (~893 % dos 32 MB). Só caberia *streaming do Memory Stick*, não avaliado.
2. Como o alpha é (quase) uma **máscara fixa**, não precisa de decodificação de alpha por quadro. Caminho candidato **A′**: converter só a **cor** para H.264/PMF (recortando para a caixa 580×324 e reduzindo a ≤480×272) + aplicar a **máscara estática** na renderização (malha de triângulos gerada na conversão cobrindo a região opaca, ou estêncil/teste de alpha com a máscara como textura). **Não validado**: depende de E2 (muxer PSMF), E3 (player `sceMpeg`) e de medir o custo da máscara no GU.
3. **Áudio**: Opus 48 kHz não é nativo do PSP → extrair e converter (AT3/WAV/OGG) para o mixer, sincronizando pelo relógio do vídeo, ou usar o áudio do PMF.
4. Desenho de runtime candidato: `VideoPlayer` (cor via sceMpeg) + `AlphaMask` (estática) + `AudioTrack` por relógio.

Perguntas ao usuário: em que cena/regra o `005.webm` é usado; todos os WebM têm esse perfil (alpha estático, ~60 s, com áudio)? Rodar `probe` e `alpha` em **todos** os vídeos.

## 7. Contexto confirmado pelo usuário e lido no código (v009)
**Informado pelo usuário:** o alpha tem de ficar *exatamente nas mesmas posições/pixels* (máscara fixa **por design**, não só por amostragem) e o `005.webm` roda **durante a seleção de personagem, como fundo**.
**Lido em `Video.java` / `SoundEffect.java` (modo BGPV):**
* O vídeo é disparado por `SoundEffect.playBgm(...)` → `Video.VideoBG(nome_da_BGM, ctx)`: a regra `BGPV:` de `Config/Video.dac` associa **a música de fundo** ao vídeo (e `BGPV`+`SEPV` juntos em `VideoBGSE`).
* No `onPrepared`: `setVolume(1f, 1f)`, pede *audio focus* (STREAM_MUSIC) → **o áudio do vídeo é audível** (é a trilha desse momento).
* A regra aceita `PAUSE:` e `STOPBGM:` (o jogo pode pausar/parar a BGM enquanto o vídeo toca).
* `onCompletion` **só remove o layout** do vídeo (não há `setLooping`): **toca uma vez (~64 s) e some**; a seleção de personagem pode durar mais ou menos que isso — comportamento a reproduzir como está.
**Consequências para o PSP:** (1) a máscara pode ser tratada como dado **fixo** gerado uma vez na conversão (não precisa checar por quadro em runtime); (2) o áudio do vídeo precisa existir no PSP (converter Opus 48 kHz → formato do mixer/AT3) e respeitar `PAUSE:/STOPBGM:`; (3) como é fundo da tela de seleção, o custo de CPU do decodificador compete com UI/animações da seleção — medir (E3).
**Ainda desconhecido:** se *todos* os vídeos BGPV têm esse mesmo recorte; quantos vídeos existem; se há vídeos SEPV com perfil diferente.

## 8. Duas rotas de leitura de vídeo no jogo + rota de áudio (v010)
**Observação do usuário (confirmada no código):** o jogo lê vídeo por dois caminhos.
| Rota | Onde | Como lê | Comportamento |
|---|---|---|---|
| **1. Sobreposição (`VideoView`)** | `Video.java` (+ `SoundEffect.playBgm`) | arquivo em disco: `Path + videoName`; regras em `Config/Video.dac` (`BGPV:`/`SEPV:`/`PAUSE:`/`STOPBGM:`) | camada por cima do jogo; **toca 1 vez**, volume 1.0, `onCompletion` remove a camada. É a rota do `005.webm` (seleção de personagem). |
| **2. Textura de vídeo** | `AndroidGLTexture` → `VideoTexture` | **os mesmos bytes/loader das imagens** (`FormatDetector.detect` decide GIF/APNG/**mp4/webm**/imagem; os bytes vêm do carregador de recursos do jogo — `GameData`/`PrivGameData`, que ainda **não auditei em detalhe**) | vira textura 2D comum atualizada a cada quadro; `player.setLooping(true)` (**faz loop**); alpha de WebM combinado no shader (textura de luminância na unidade 1). |
**Rota 2 + "Extras":** `Extras/ExtrasParser|Builder|Extractor` definem a função **VID** (largura, altura, `skip`, flags `FIXO=1, FULLSCREEN=8, STOP=16, HAS_STOP_POINT=32, MUTE_BGM=64, MUTE_SE=128, MUTE_VIDEO=256, HAS_NEW_BGM=512, END_ANO=1024`, ponto de STOP `ano/mpt`, `newBgmId`). **Lacuna:** o lado que *lê* isso no jogo (`ExtrasReader`, `VideoRequest`, `VideoTexture.playFromDac()`, citados nos comentários) **não existe neste snapshot do código** — só builder/parser/extrator. Preciso desses arquivos (ou saber que foram removidos) para especificar a rota 2.
**Implicação:** o backend de vídeo do PSP precisa expor **duas** interfaces: (a) *overlay* temporizado por regra `Video.dac` (sem loop) e (b) *textura* com loop, desenhada pelo `Graphics2D`/GLES. A máscara fixa vale para a rota 1 (informado); para a rota 2 **não sei**.

### Áudio do vídeo → decodificador OGG que já existe
`media.c` decodifica **WAV, OGG Vorbis (stb_vorbis) e MP3 (minimp3)**; **não** decodifica Opus (o `005.webm` usa Opus). Logo: **transcodificar Opus → OGG Vorbis** e tocar pelo `MediaPlayer` do mixer.
Medido no PC com o áudio real do `005.webm` (comando novo `video_converter.py extract-audio`, 44,1 kHz, q3): OGG de **743 KB** (~112 kb/s) para 64,3 s; o `MediaPlayer` da camada reporta **duração 64 321 ms**, toca até o fim e **dispara `onCompletion`** (renderizado 64,40 s); comparado à decodificação de referência do ffmpeg nos primeiros 10 s: **deslocamento 0 amostras, correlação 0,953, RMS 1965 vs 2040 (−0,3 dB)** (duas compressões com perda + resampler linear: diferença esperada). **Isto valida só a lógica do mixer no PC**; o custo de CPU do Allegrex (decodificar Vorbis estéreo em tempo real junto com vídeo e UI) **não foi medido**. Pré-converter para 44,1 kHz (feito) evita reamostragem em tempo real.

## 9. Pipeline PMF (`Tools/pmftools`) — reprodução independente (v011)
**O que foi adicionado pelo usuário:** `pmf_toolkit.bat` (menu), `tools/mp4_to_pmf.py` (empacotador PSMF em Python puro, base TeamPBCN/pmftools) e `tools/template.pmf` (cabeçalho do `ICON1.PMF`). Saídas por vídeo: `NOME.pmf` (H.264 baseline 480×272, **sem áudio**), `NOME.ogg` (Vorbis), `NOME.mask` (alpha 8 bits 480×272, 130 560 bytes).
**Reprodução (Linux, mesmos comandos ffmpeg do `.bat`, no `005.webm` real):**
| Verificação | Resultado |
|---|---|
| `005.pmf` | 5 283 840 B (≈0,66 Mb/s; o WebM original tem 14,5 MB) = cabeçalho 2048 + **2579 packs de 2048**; todos os packs começam com `00 00 01 BA`; campo de tamanho @12 = 5 281 792 (confere) |
| ffprobe no PMF | H.264 *Constrained Baseline*, level 3.0, 480×272, 29,97 fps, `yuv420p`, 64,30 s |
| Integridade | `framemd5` dos 1927 quadros do **PMF = MP4 de origem** (md5 agregado idêntico) → o empacotamento não altera o fluxo H.264 |
| Cabeçalho | só mudam os bytes 13–14 (tamanho) e 93–94 / 119–120 (duração) em relação ao template |
**Não prova nada sobre o PSP:** o `ffmpeg` lê o MPEG-PS, mas **o `sceMpeg` ainda não leu este PMF (E3)**.
**Achado a validar em E3 (E-007):** o campo de duração do cabeçalho (@92 e @118) fica **6 912 000** (= 64 s × **108 000**, fórmula copiada de `mps2pmf.cpp`, com segundos truncados) enquanto a duração real é 64,30 s (= 5 786 781 ticks de 90 kHz): o cabeçalho diz ≈**76,8 s**. No `ICON1.PMF` (referência feita por outra ferramenta) o campo vale 4 933 839 contra 4 834 830 esperados a 90 kHz (≈ +2 %), ou seja, **não** segue a fórmula 108 000. Provável que o `sceMpeg` use o fim do fluxo, não esse campo — **não sei**; se o player parar/estender errado, é aqui.

## 10. Estabilidade do alpha em TODOS os quadros (fecha a pendência do AUDIT §11)
Medido com `Tools/alpha_stability.py` (novo; libvpx, limiar 128, **1927 quadros**; dados em `data/video_005_alpha_stability.json`):
* **Não é bit-idêntico**: 506 pixels (**0,163 %**) mudam de estado em algum quadro; **458 deles estão na borda da máscara** (ruído de codificação nas bordas anti-aliased); 99,84 % dos pixels nunca mudam.
* Divergência por quadro vs **quadro 0**: média 76,7 px, máx. 156; vs **máscara majoritária** (por pixel): média **37,9** px, máx. 185 (0,012 % do quadro em média).
* Conclusão: "máscara fixa" vale na prática; **usar a máscara majoritária** (em vez do quadro 0, como o `.bat` faz hoje) **reduz o erro médio pela metade** (custa uma passada de decodificação a mais). Para o PSP a diferença é de ~38 pixels de borda por quadro — **desprezível**; decisão D-016.
* Ferramenta validada em amostras sintéticas: alpha fixo → `bit_identical=True`; alpha animado → 96 % de pixels instáveis.

## 11. Enquadramento (decisão do usuário pendente — D-015) com números do `005.webm`
| Modo | Operação (ffmpeg) | Perda / observação |
|---|---|---|
| **crop** (padrão do `.bat`) | `scale=…increase, crop=480:272` | corta 70 px (≈12 %) da região opaca à esquerda (x 124…194 do original); conteúdo fora da tela |
| **letterbox** | `scale=…decrease, pad=480:272` | mantém tudo; 960×324 → 480×162 com ~55 px de barra em cima e embaixo (usa só 60 % da altura) |
| **bbox** (proposta) | `crop=580:324:124:0, scale=480:268, pad=480:272:0:2` | **não perde conteúdo opaco**; fator 0,828 (contra 0,840 do crop: −1,4 %); 1 px de barra em cima/embaixo. Exige detectar a caixa do alpha (`video_converter.py alpha` já a imprime: `[124,0,704,324]`) |
Recomendação: **bbox** para vídeos com alpha de fundo (o recorte é a própria forma do conteúdo). Para a máscara usar a **mesma** cadeia (`crop+scale+pad`) com `alphaextract`.

## 12. E3 — próximo passo (proposta de escopo)
Player mínimo `sceMpeg` + máscara + áudio, numa tela de teste, para rodar no PPSSPP: (1) abrir `005.pmf` (anel de leitura do `sceMpeg`, decodificação AVC, conversão YCbCr→textura); (2) construir **spans por linha** a partir de `005.mask` (limiar 128) e desenhar o quadro só nos spans (GU sprites); (3) tocar `005.ogg` pelo `MediaPlayer` do mixer, sincronizando pelo relógio; (4) log de tempos (decodificação/quadro) para decidir D-010/D-013. **Só consigo escrever e compilar-checar com stubs aqui; a validação é via CI (PSPDEV) + PPSSPP pelo usuário.**

## 13. Progresso v013 (E3, esqueleto)
- Implementado: `video_core.c` (PMF/PSMF, stem do caminho, spans da mascara, relogio) com testes no PC; `video_psp.c` com a estrutura do player sceMpeg (nao compilado).
- Medido com o `005.pmf` enviado na v013: 5 363 712 bytes, **2618 packs** (o v011 registrava 2579; ver D-018). Todos os packs comecam com `00 00 01 BA`.
- Medido com o `005.mask`: **445 spans**, 103 544 pixels opacos (limiar 128). A soma das larguras dos spans bate com a contagem direta.
- APK (ASSETS/apk): referencias a `Story/fhgb.mp4` (story ini) e `fhgb.mp4` (charXX.xml, duracao 108000). Sem arquivos de video nem Video.dac no APK extraido.
- Pendente (E3 em PPSSPP/hardware): assinaturas sceMpeg contra o pspmpeg.h do PSPSDK no CI; ring buffer; CSC YCbCr->ABGR; sincronizacao do OGG com o relogio; medicao de CPU.

## 14. Progresso v014
- Resolucao do caminho pedido pelo jogo: procura o proprio arquivo pela extensao .pmf ou pelo cabecalho PSMF; senao troca .mp4/.webm por .pmf (D-020). Testado com sistema de arquivos falso e com os arquivos reais.
- Audio: `005.ogg` abre no MediaPlayer com duracao 64 321 ms; e o relogio mestre do video (D-021).
- Player `VideoPlayer_openGame` abre PMF, mascara e audio tambem no PC; falta apenas a decodificacao sceMpeg (E3).
- Pendente: ligar o player a Video.java/StoryMode (rota 1) e confirmar o formato do `Video.dac`.

## 15. Progresso v015 (decodificacao sceMpeg)
- Assinaturas conferidas no pspmpeg.h oficial (pspdev/pspsdk). Nao ha sceMpegAvcCsc: o decodificador entrega 8888 direto (D-022).
- Fluxo implementado: sceMpegInit -> QueryMemSize -> RingbufferQueryMemSize/Construct (callback copia packs do PMF) -> sceMpegCreate -> RegistStream(0) -> AvcDecodeMode(8888) -> loop GetAvcAu/AvcDecode guiado pelo PTS -> Delete/Destruct/Finish.
- Syntax-check PSP com headers reais: OK. Falta link e execucao no PPSSPP (E3 final).
