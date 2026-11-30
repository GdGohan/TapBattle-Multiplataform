# MEDIA_CONVERSION — escopo e arquitetura

## Formatos de origem confirmados
O código `FormatDetector.java` identifica:
- imagens estáticas: PNG, JPEG e WebP;
- imagens animadas: GIF e APNG;
- vídeo: MP4 e WebM.

O jogo implementa transparência de vídeo especificamente para WebM com alpha VP8/VP9, por meio de `WebmAlpha` e `AlphaDecoder`. O projeto também contém áudio WAV, OGG e MP3.

Não presumir suporte do jogo a AVI, MKV genérico, MOV independente ou outros formatos sem nova evidência.

## Ferramentas planejadas
- `media_converter.py`: imagens estáticas/animadas; preservar canais alfa.
- `audio_converter.py`: áudio isolado e, se necessário, faixas extraídas de vídeo.
- `video_converter.py`: MP4 e WebM; detectar codec/container, duração, dimensões, taxa de quadros e presença de alpha; preservar transparência WebM VP8/VP9.
- `resource_converter.py`: percorrer `Dump/`, encaminhar cada arquivo à ferramenta correspondente e preservar a estrutura relativa em `Output/`.

Cada conversor deverá funcionar isoladamente. O orquestrador deverá reutilizar os módulos, sem duplicar lógica.

## Estratégia de vídeo — decisão técnica pendente
O PSP não oferece equivalência direta a `MediaCodec`/`VideoView` Android. Antes de escolher a saída, comparar sequência de quadros com temporização explícita e reprodução por formato nativo do PSP, caso a cadeia de ferramentas e o backend realmente suportem o formato.

Para WebM com alpha, a ferramenta não pode descartar o canal alfa nem achatar o vídeo sobre um fundo arbitrário. Se a saída não representar alpha, deverá gerar quadros com alpha em fluxo auxiliar sincronizado ou declarar a limitação e preservar o original.

## Dependências e integridade
FFmpeg poderá ser utilizado como ferramenta externa para demux/decodificação quando disponível. Verificar código de saída, existência e integridade dos arquivos gerados. Não alterar extensões sem transcodificação real. Arquivos não suportados ou corrompidos devem permanecer preservados e aparecer no relatório.

## Estado
Documento de planejamento; nenhum conversor multimídia foi implementado nesta etapa. A compatibilidade final depende do backend de vídeo para PSP e de testes de sincronização, desempenho e memória.

## Atualização v007 — evidências e ferramenta
* `resources.zip` (pacote XMB): **ICON1.PMF** = PSMF com H.264 480×272 @29,97 fps (ffprobe); **SND0.AT3** = ATRAC3plus 44,1 kHz estéreo 128 kb/s. Isto mostra *formatos nativos do PSP já usados pelo usuário*; **não** prova reprodução in-game (ver VIDEO_STRATEGY.md).
* `Tools/video_converter.py` (novo): subcomandos `probe` e `selftest`. **Só analisa** (detecção por assinatura espelhando `FormatDetector.java`; codec, WxH, fps, duração, alpha via `alpha_mode`, áudio; estimativa de RAM da opção "sequência de quadros"). Requer `ffprobe`. **Conversão não implementada** (aguarda D-010).
* Testado no PC: `selftest` gera mp4/h264, webm VP8 e VP9 com e sem alpha (e um webm com extensão `.bin`) e confere a detecção → OK (contagem original "5/5" era imprecisa; ver ERRORS E-006). Não foi executado sobre vídeos reais do jogo (não enviados).
* Nota técnica: o decodificador nativo do FFmpeg descarta o alpha do WebM; para extraí-lo use o decodificador `libvpx`/`libvpx-vp9` (presentes neste ambiente).

## Atualização v008 — primeiro vídeo real (`005.webm`)
* `video_converter.py` ganhou o subcomando **`alpha`** (amostra N quadros com o decodificador libvpx e mede se o alpha varia). Autoteste ampliado (alpha estático × animado): OK no PC (contagem original "6/6" imprecisa; ver E-006).
* `005.webm`: VP8+alpha 960×324 @29,97, 64,3 s, Opus 48 kHz estéreo, 14,5 MB; alpha ≈ máscara fixa (≤0,17 % de variação em 8 quadros). Detalhes e consequências em VIDEO_STRATEGY.md §6.

## Atualização v009 — contexto do `005.webm`
Confirmado pelo usuário: roda durante a **seleção de personagem, como fundo**, com **alpha fixo por design**. No código: modo BGPV via `playBgm` → `VideoBG`; volume 1.0 e *audio focus* (o áudio do vídeo é usado); sem loop (`onCompletion` remove a camada). Ver VIDEO_STRATEGY.md §7.

## Atualização v010 — áudio do vídeo e duas rotas
* Novo `video_converter.py extract-audio ENTRADA SAIDA.ogg [--rate 44100] [--quality 3]` (ffmpeg+libvorbis): Opus/AAC → OGG Vorbis. Autoteste atual: 6 casos impressos (4 de detecção mp4/webm, 1 de alpha estático×animado, 1 de extract-audio) + 3 verificações internas, todos OK (inclui extração e o caso sem áudio → código 1).
* Teste manual `PSP/android_psp_compat/test/manual_video_audio_ogg.c` com o áudio real do `005.webm`: duração 64 321 ms, conclusão disparada, correlação 0,953 vs referência.
* Duas rotas de vídeo (overlay `Video.dac` sem loop × textura via loader de imagens com loop): ver VIDEO_STRATEGY.md §8.
