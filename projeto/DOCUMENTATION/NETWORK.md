# NETWORK — Wi‑Fi local no PSP (TCP implementado; validação final pendente)

## Protocolo original

`WifiSearch` usa TCP na porta **5000**. O servidor aceita `ServerSocket.accept()`; o cliente usa `Socket.connect(IP, port)`. `ConnectionManajer` mantém a conexão e roda lockstep por quadro: envia um buffer de **90 bytes**, espera a resposta com polling curto e entrega os dados. Não há cabeçalho próprio; os blocos são enviados diretamente pelo TCP.

O modo Bluetooth usa outra parte do mesmo gerenciador e continua fora do escopo portável. `OnlineLobbyClient` usa TCP texto para um lobby externo e permanece separado do modo Wi‑Fi local.

## Implementação PSP

A camada PSP agora inicializa `sceNetInit` e `sceNetInetInit` de forma idempotente antes do boot do jogo e encerra as bibliotecas no shutdown. Os sockets usam `sceNetInetSocket`, `Bind`, `Listen`, `Accept`, `Connect`, `Send`, `Recv` e `Select`. O Makefile liga `pspnet`, `pspnet_inet`, `pspnet_apctl` e `pspnet_resolver`.

O boot não tenta conectar automaticamente ao access point, para não bloquear o jogo quando não existe perfil Wi‑Fi configurado. Ainda falta ligar o menu ao perfil salvo via `sceNetApctlConnect` e obter o IP via `sceNetApctlGetInfo`. Também faltam os callbacks finais de seleção de papel, entrada de IP e cancelamento em `WifiSearch`.

O link PSP final usa `NO_FIXUP_IMPORTS=1`. O `psp-fixup-imports` disponível no SDK emitia “stubs out of order” e, no PPSSPP, fazia NIDs de `sceUtility` aparecerem como pertencentes a `sceNetInet`. Sem esse pós-processamento, os módulos aparecem separados e os imports desconhecidos desaparecem.

## Viabilidade e limites

O protocolo é portável para PSP↔PSP ou PSP↔Android na mesma rede de infraestrutura, mantendo porta 5000 e blocos de 90 bytes. Isso ainda não foi validado entre dois jogadores. O PSP tem limitações de hardware e segurança Wi‑Fi; redes somente 5 GHz ou configurações incompatíveis podem falhar.

A execução real do EBOOT no PPSSPP ARM64 foi feita com os recursos externos montados. O PPSSPP carregou o PRX final sem os imports desconhecidos, mas a tela permaneceu preta antes do primeiro `log.txt` do jogo. Portanto, a equivalência funcional do Wi‑Fi e os fluxos de menu ainda não podem ser declarados concluídos.
