# PacBuilder C: contar `$ANO_` por varredura literal

`PacBuilder_descobrirAnoCount` era um override incompleto que chamava `J2C_TODO("matcher")`. O construtor então contava zero mesmo em `.dac.txt` com `$ANO_0:` e emitia `DAC sem $ANO_: <arquivo>`, impedindo carregar slots e mods no PC. A função agora percorre o texto diretamente, lê os índices decimais e ignora índices fora do limite do formato.
