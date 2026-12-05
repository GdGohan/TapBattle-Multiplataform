# Rede local das versões JavaME

Código comum a `../javame` e `../javame-m3g` para dois jogadores. **Testado só no PC**, com duas cópias e um Bluetooth imitado; falta testar em celulares.

| Opção | Como usar |
|---|---|
| Bluetooth: criar / entrar | um cria, o outro entra e o jogo procura o aparelho (só aparece em celular com JSR-82) |
| Wi-Fi: criar / entrar | quem cria vê o endereço na tela; o outro digita esse endereço (porta 5190) |

O celular pode pedir permissão para usar o Bluetooth ou a rede. Em alguns aparelhos o Wi-Fi não é liberado para jogos Java.

Com JARs diferentes, valem só os lutadores que os dois têm. As duas versões JavaME não jogam entre si, nem com Android, PC ou PSP (veja [`../CONSOLES.md`](../CONSOLES.md)).

- `Link.java`: as telas e a conexão. `LinkBt.java`: a parte do Bluetooth.
- `pc/`: imitação do `javax.bluetooth` e das telas, para o teste no PC (no emulador, `-Dbluetooth.api.version=1.0` mostra o Bluetooth).
