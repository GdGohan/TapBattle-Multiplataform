# PROJECT — AndroidToPSP

Objetivo: versão nativa (C + PSPSDK/PSPDEV, MIPS Allegrex 32 bits) do jogo Android `com.gdgohan.tapbattle.apk`. Não é emulador Android; Java/ART/JNI não estão disponíveis no console.

Entregas planejadas:
- executável PSP nativo;
- conversores independentes de imagem, áudio e vídeo (`media_converter.py`, `audio_converter.py`, `video_converter.py`);
- `resource_converter.py` como orquestrador dos três conversores;
- controles físicos sem opção de modo de toque;
- seleção de múltiplos mods;
- Savedata do jogador para `save.bin`;
- `tmptmptmp.data` somente como temporário/cache do fluxo SMAP associado a `mk.bin`, nunca como save independente.

Vídeo: preservar os formatos reconhecidos pelo jogo (MP4 e WebM), incluindo transparência de WebM VP8/VP9. A conversão final dependerá da estratégia de reprodução implementada e validada no PSP.
