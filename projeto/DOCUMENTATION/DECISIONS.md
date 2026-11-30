# DECISIONS

- D-001 (aceita): reaproveitar `android_psp_compat` como base, após validar com psp-gcc.
- D-002 (pendente): manter a emulação GLES20→sceGu ou escrever backend 2D/3D direto em sceGu.
- D-003 (ACEITA — esclarecimento do usuário): `tmptmptmp.data` pertence exclusivamente ao fluxo SMAP associado a `mk.bin`. É temporário/cache de download e não é configuração de áudio nem save independente. O Savedata do jogador deve preservar `save.bin`; `tmptmptmp.data` não terá registro próprio.
- D-004 (REVISADA): o jogo reconhece vídeo MP4 e WebM. WebM com alpha VP8/VP9 exige preservação do canal alfa. Planejar `video_converter.py` como ferramenta independente; atualizar `resource_converter.py` para encaminhar MP4/WebM ao conversor de vídeo, além de imagens e áudio. Não converter para formato sem comprovar compatibilidade com o backend PSP.
- D-005 (pendente): estratégia do `TCBManajer`: tradutor semiautomático Java→C vs. reescrita por fatias do `Run()`.
- D-006 (aceita): manter Wi-Fi local (TCP direto, porta 5000, protocolo 1v1) no PSP via modo infraestrutura.
- D-007 (aceita): ramos privados desativados no build recebido; não portar esses ramos.
- D-008 (aceita): não excluir código `jp.co.bandainamcogames`; manter o módulo `GAME/Smap`.
- D-009 (aceita): `mk.bin` é chave pública RSA (inversão + Base64); o porte não deve depender da disponibilidade do servidor remoto.
- D-010 (PROPOSTA REVISTA v008, ainda pendente): vídeo — cor via PMF/H.264 (`sceMpeg`) + alpha tratado à parte; para o `005.webm` (alpha ≈ máscara fixa) usar máscara estática (A′); "sequência de quadros" só para efeitos curtos e pequenos. Ver VIDEO_STRATEGY.md §6. Não converter nada antes de E1–E4.
- D-011 (aplicada, não validada): adicionar `src/demo_main.c` (smoke test) ao build para que o CI de PSPDEV compile/linke a camada de verdade; ligar os recursos do pacote XMB (`ASSETS/PSP_PACKAGE`) ao `Makefile`.
- D-012 (informado pelo usuário, v009): o alpha dos vídeos de fundo (ex.: `005.webm`, seleção de personagem) é uma máscara FIXA por design. Pode ser tratada como dado estático gerado na conversão. Vídeo toca 1 vez (sem loop) e carrega áudio próprio (volume 1.0).
- D-013 (PROPOSTA, v010): áudio de vídeo = **OGG Vorbis 44,1 kHz estéreo (q≈3)** tocado pelo mixer existente (`media.c`), sincronizado pelo relógio do vídeo; Opus não é decodificado pela camada. Custo de CPU no PSP ainda não medido.
- D-014 (observação do usuário, v010): o jogo lê vídeo por **duas rotas** (overlay `Video.dac`; textura via loader de imagens/GameData). O backend PSP deve cobrir as duas; rota 2 depende dos arquivos Extras-reader ausentes.
- D-015 (PENDENTE — decisão do usuário, v011): enquadramento do vídeo no PSP = crop (hoje), letterbox ou **bbox** (recomendado para fundos com alpha; ver VIDEO_STRATEGY §11).
- D-016 (PROPOSTA, v011): máscara = **majoritária por pixel** em vez do quadro 0 (erro médio 38 vs 77 px/quadro; ambos desprezíveis). Custo: uma passada extra de decodificação na conversão.
- D-010 (atualização v011): caminho **A′** agora tem pipeline concreto (`Tools/pmftools`: cor→PMF baseline, alpha→`.mask`, áudio→`.ogg`), reproduzido no PC; continua PROPOSTA até o E3 (`sceMpeg` no PPSSPP).


## v012 — texturas maiores que 512 (tiles)
- Texturas acima de 512 sao divididas em tiles de ate 512x512 dentro da camada (gles_tiles.c). O jogo nao precisa de arquivos separados.
- Cada tile tem 1 texel de borda para o filtro linear nao vazar entre tiles; triangulos sao recortados por tile em UV.
- Pendente: GU_REPEAT em tiles; memoria (RGBA grande ocupa muita RAM dos 32 MB) — avaliar formatos menores ou carga sob demanda.

## v013 — player de video (E3, esqueleto)
- D-017 (aplicada no codigo, nao validada em PSP): a logica de video fica em video_core.c (PC-testavel); o decodificador sceMpeg fica em video_psp.c. Mascara convertida em spans por linha (limiar 128) e desenhada como sprites GU sobre o quadro.
- D-018 (observacao): o 005.pmf enviado na v013 tem 2618 packs (5 363 712 bytes), nao os 2579 registrados no v011. O cabecalho confere com o tamanho do arquivo. Pendente confirmar se o arquivo foi regenerado.
- D-019 (achado no APK, ASSETS/apk): o jogo referencia Story/fhgb.mp4 (example_StoryMode.ini, frame=) e <video file="fhgb.mp4" duration="108000"/> (charXX.xml). Regra proposta: o caminho .mp4/.webm vira stem e o player procura stem.pmf, stem.mask e stem.ogg ao lado. O Video.dac nao esta no APK extraido, entao as regras BGPV/SEPV seguem desconhecidas.

## v014 — resolucao de arquivos e relogio do video
- D-020 (aplicada, testada no PC): ordem de resolucao do caminho pedido pelo jogo (ex.: Story/fhgb.mp4): (1) o proprio caminho se a extensao for .pmf; (2) o proprio caminho se o cabecalho for PSMF (validado por conteudo, nao pelo nome); (3) troca direta para <stem>.pmf. Mascara (.mask) e audio (.ogg) sao opcionais e vem do stem do PMF escolhido. Sem PMF, o video nao toca (NOTFOUND).
- D-021 (aplicada, testada no PC): relogio mestre do video = posicao do audio (MediaPlayer); sem audio, tempo de parede. O video termina quando o audio para (ou quando a duracao conhecida passa).

## v015 — decodificacao sceMpeg (E3, PSP)
- D-022 (aplicada, syntax-check com headers reais do PSPSDK): assinaturas sceMpeg* conferidas em pspmpeg.h do pspdev/pspsdk (master). Corrige a premissa anterior: NAO e preciso CSC YCbCr->RGBA, porque sceMpegAvcDecodeMode com SCE_MPEG_AVC_FORMAT_8888 entrega o quadro em RGBA direto.
- D-023 (aplicada, nao validada em PSP): quadros sao decodificados no tempo do PTS (90 kHz) contra o relogio do audio; AU lida e guardada ate o PTS chegar. Premissa a validar no PPSSPP: ordem de bytes 8888 = ABGR.
- D-024: ring buffer de 128 packs (2048 bytes cada) alimentado por callback a partir do PMF inteiro na RAM (~5 MB para o 005).

## v016 — port de Video.java (rota 1)
- D-025 (aplicada, testada no PC): regras do Video.dac replicadas do Java: chave SE = texto entre SEPV: e PLAYER: (sem PLAYER: a regra nunca casa); chave BG = texto entre BGPV: e PLAYER:; curingas -1 so valem no ramo PLAYER==-1 (no ramo PLAYER==jogador, CPU e BACKNO precisam casar ou ser -1 apenas no BACKNO).
- D-026 (divergencia): um gatilho inicia so a primeira regra valida; o Java iniciava um overlay por linha casada. Novo gatilho substitui o ativo.
- D-027 (ACHADO A VERIFICAR NO JOGO): no Java, dialogshow = true ao casar a regra, mesmo sem o arquivo de video; sem arquivo nao ha prazo, entao dialogshow pode ficar true para sempre. Pode travar algo que depende de dialogshow. Replicado, nao corrigido. Confirmar o uso de dialogshow antes do port de TCBManajer.
- D-028: TIME invalido ignora a linha (o Java aborta a leitura do arquivo).

## v017 — pausa de SE/BG (SoundEffect) e port do fluxo de PlaySE2
- D-027 (RESOLVIDA): dialogshow nao tem leitor fora de Video.java (verificado por grep em todo o codigo). Nao causa travamento; removido do port.
- D-029 (aplicada): o jogo espera por dialogisshow && pausegm. pausegm e armado por SoundEffect.MPControlNonStaticSlow (chave casa, PAUSE 1/3, independente de jogador/CPU e de o arquivo existir) e liberado por VideoTimeFS (TIME s) ou pelo toque no modo 3. dialogisshow sobe quando o overlay de PAUSE 1/3 abre e cai com VideoTimeFS ou toque no modo 3.
- D-030 (decisao de port): o Java bloqueia a thread que toca o SE. Aqui, beginX arma uma vez e o loop do jogo deve repetir canPlay enquanto ele for falso (nao bloquear a thread).
- D-031 (pendente): STOPBGM:1 pausa/retoma o player de BGM (SoundEffect.mp). Ainda nao portado; depende da decisao de audio de BGM no PSP.

## v018 — BGM no mixer e tradutor j2c
- D-031 (RESOLVIDA): BGM usa o MediaPlayer/mixer existente (media.c). STOPBGM: pausa e agenda o retorno em TIME s (bgm.c).
- D-033: TCBManajer nao e puro: 280 de 333 metodos usam GlobalWork (estado compartilhado). O port por metodo so compila depois que as classes de dados (GlobalWork, ObjReq, TCB, GameData, Controller) estiverem traduzidas e com tipos resolvidos.
- D-034: tradutor j2c.py gera TODO explicito (nunca chuta); try/catch vira aproximacao marcada (J2C_REVIEW). Metrica atual no TCBManajer: 108 completos, 19 para revisar, 197 com TODO.
- D-035 (RESOLVIDA v019): tipos de expressoes + indice de classes do projeto no j2c; encadeamentos viram codigo tipado. Restam length de array, break fora de laco (15 erros) e metodos externos.

## v019 — decisoes do usuario (questionario) e entradas
- D-002 (ACEITA): sceGu direto, sem emulacao GLES20.
- D-005 (ACEITA): TCBManajer por tradutor j2c + revisao manual.
- D-006/D-008 (ACEITAS): Wi-Fi somente local (infraestrutura, sem lobby online); modulo SMAP mantido.
- D-010/D-013/D-016 (ACEITAS): caminho sceMpeg + mascara .mask (maioria por pixel) + OGG Vorbis 44,1 kHz.
- D-015 (ACEITA): enquadramento = o do pmf_toolkit (crop por padrao; letterbox via tecla F).
- D-036 (NOVA, achado): fhgb.mp4 tem assinatura EBML (Matroska/WebM) com H.264 + Opus, nao e MP4. O jogo classifica pela assinatura (FormatDetector), entao o caminho WebM e que sera usado. Precisa validar no PPSSPP se o player aceita H.264 dentro do stem.pmf (a conversao para PMF torna isso irrelevante para o PSP).
- D-037 (ACEITA): controles = mapeamento do gamepad fisico existente, adaptado ao PSP; sem modo de toque.
- D-038 (ACEITA): mods em pasta propria por mod (com icone), selecao multipla; hoje o jogo le so TFTB.
- D-039 (ACEITA): resolucao nativa 480x272; textos do porte em ingles.
- D-040 (ACEITA): modo privado (libabc.so, AndroidData) descartado.
- D-041 (ACEITA): SAVE2.PNG reserva; SAVE.PNG = icone do save.bin; ICON0/PIC0 mantidos como estao.
- D-042 (ACEITA): ordem de prioridade = j2c TCBManajer -> player E3 -> media/audio converters.

## v020 — camada android_psp_compat
- D-043 (aplicada): verificacao de PSP sem PSPDEV completo = gcc cruzado mipsel + headers do pspsdk (Tools/mips_syntax_check.sh). Limite: so compila objetos; link e execucao exigem o toolchain e PPSSPP.
- D-044 (observacao): o fhgb usa o mesmo caminho do pmf_toolkit (-i direto, sem webm_prepare, pois nao tem alpha). Audio pelo .bat usa libvorbis -q:a 4; D-013 falava em q3. Escolher um valor: sugestao q4 (o .bat).

## v021 — tradutor j2c v3 e audio do video
- D-013 (ATUALIZADA, aprovada pelo usuario): audio do video = OGG Vorbis 44,1 kHz, qualidade 4 (era 3). Mesmo valor do pmf_toolkit.bat.
- D-045 (aplicada, LIMITACAO): J2C_CONCAT/J2C_CONCAT_I devolvem ponteiros de um anel de 16 buffers de 512 bytes; o resultado vale para as 16 concatenacoes seguintes. Quem guardar a String deve copiar. Revisar antes do porte de HUD/textos.
- D-046 (aplicada): sobrecargas Java viram Cls_nome__k; a chamada escolhe pela aridade e, em empate, pelos tipos dos argumentos (nao e equivalencia total de Java; casos ambiguos caem no primeiro candidato).
- D-047 (aplicada): rotulos Java viram goto (225 usos no TCBManajer).

## v022 — E3 (player sceMpeg)
- D-048 (aplicada, testada no PC): PMF nao e mais carregado inteiro; o callback do ring le packs do arquivo (vc_read_packs). Valida 'PSMF' e tamanho multiplo de 2048 no open; a checagem de cada pack (vc_pmf_check) so roda no teste do PC. Motivo: 32 MB de RAM do PSP.
- D-049 (aplicada, nao validada em PSP): writeback de cache (sceKernelDcacheWritebackInvalidateRange) no trecho copiado para o ring e no quadro decodificado (VC_H x 512 x 4 bytes). Premissa: Media Engine escreve direto na RAM. Confirmar no hardware/PPSSPP se for necessario remover ou trocar por Invalidate.
- D-050 (decisao de processo, do usuario): testes de PSP/PPSSPP ficam para o fim. Ate la, cada entrega passa por: testes do host (com os arquivos reais) e compilacao MIPS da camada.
