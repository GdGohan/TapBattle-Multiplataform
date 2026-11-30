# APK_RESOURCES — análise de apkResources.zip

## mk.bin e tmptmptmp.data
`mk.bin` contém uma chave pública RSA em formato X.509 SubjectPublicKeyInfo, após inversão dos bytes e decodificação Base64. O código SMAP utiliza essa chave no contexto de verificação de assinatura.

**Correção confirmada pelo usuário:** `tmptmptmp.data` está relacionado exclusivamente ao fluxo associado a `mk.bin`/SMAP. Não é arquivo de configuração de áudio, não contém o progresso do jogador e não deve receber uma entrada independente no Savedata do PSP. No código examinado, `HttpControl.connectGetBinary` grava nele temporariamente a resposta baixada; o fluxo SMAP utiliza a chave pública de `mk.bin` para a verificação pertinente.

No porte, manter o arquivo como dado temporário/cache do módulo SMAP, se esse fluxo for preservado. Não o tratar como save do jogador.

## save.bin
O arquivo analisado tem 12.906 bytes. O código associa os bytes 2 e 3 aos volumes BGM/SE; o arquivo também contém dados de configuração/progresso. O Savedata nativo do PSP deverá preservar `save.bin`, sem misturá-lo com o cache SMAP.

## Vídeo — formatos efetivamente reconhecidos pelo jogo
O `FormatDetector.java` identifica vídeo por assinatura binária em dois grupos:
- **MP4** (container ISO-BMFF; cabeçalhos MOV reconhecidos também são classificados como MP4).
- **WebM** (cabeçalho EBML).

A transparência está implementada especificamente para **WebM com alpha VP8/VP9**: `WebmAlpha` indexa os blocos adicionais de alpha e `AlphaDecoder` os decodifica separadamente. A conversão deve preservar imagem e canal alfa. Não ampliar a lista de formatos sem evidência de que o jogo os reconhece.

## Outros recursos
Os WAVs analisados são PCM 16 bits, mono, 24 kHz. Há PNGs maiores que 512 px, que exigirão estratégia de tiles ou redução controlada para as texturas do PSP. `assets/info/` contém documentação técnica útil para a Fase 2.
