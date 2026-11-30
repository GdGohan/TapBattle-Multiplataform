# SMAP / jp.co.bandainamcogames — mk.bin e tmptmptmp.data

## Relação entre os arquivos
- `mk.bin`: contém a chave pública RSA usada no contexto de verificação de assinatura do módulo SMAP.
- `tmptmptmp.data`: arquivo temporário gravado por `HttpControl.connectGetBinary` para armazenar a resposta baixada. Sua utilização pertence ao fluxo SMAP associado à validação que utiliza `mk.bin`.
- **Correção confirmada pelo usuário:** essa relação é exclusiva do contexto `mk.bin`/SMAP. `tmptmptmp.data` não representa configurações de áudio, não é progresso do jogo e não deve ser cadastrado como um segundo Savedata independente.

## Fluxo observado
`SignatureActivity` monta uma solicitação, consulta `SmapaCommon.smapAccess`, recebe dados de resposta e chama `HttpControl.connectGetBinary(url)`. O conteúdo baixado é então submetido às verificações previstas no fluxo, incluindo verificação RSA com a chave pública quando aplicável.

O manifest recebido não registra `SignatureActivity` nem os componentes de Billing citados no código. O gatilho do fluxo completo no APK funcional ainda não foi localizado. O porte não pode presumir que o serviço remoto esteja disponível.

## Estratégia para PSP
1. Manter `mk.bin` como recurso de dados do módulo SMAP.
2. Se o fluxo de download for mantido, gravar `tmptmptmp.data` somente como temporário/cache do SMAP.
3. Não expor `tmptmptmp.data` no menu Savedata do PSP.
4. Não associar esse arquivo a preferências ou volumes de áudio.
5. Documentar separadamente dependências de rede, TLS e disponibilidade do endpoint.
