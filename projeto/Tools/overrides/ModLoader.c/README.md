# ModLoader: resolução do Dump e Config nos mods

`ModLoader_dataDir` seleciona a raiz de `Mods/<id>/` quando existem `Dump/` e `assets/` como irmãs. Isso permite ao `Compiler` achar `Dump/<pack>` sem perder os PACs e recursos em `assets/`.

`ModLoader_redirect` procura primeiro o arquivo na raiz selecionada, depois em `assets/` e, por fim, na base. Para `Config/`, um arquivo do mod prevalece; se não existir, a resolução usa o arquivo da base. Assim, `Config/Dump.sav` com `Dump=true` na base não é substituído por um `Dump=false` recém-criado no mod.

A fonte correspondente está em `java/ModLoader.java`. Estes overrides precisam continuar alinhados à fonte após uma regeneração J2C.
