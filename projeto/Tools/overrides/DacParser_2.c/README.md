# DacParser_2 C: cabeçalhos ANO/MPT do Dump legado

O migrador C usa `DacParser_2` para converter `.dac.txt` antigos. Os handlers agora interpretam diretamente o número depois de `$ANO_` e `$MPT_`, e o leitor retira um BOM UTF-8 inicial. Isso evita depender das regex Java no port C durante a migração.
