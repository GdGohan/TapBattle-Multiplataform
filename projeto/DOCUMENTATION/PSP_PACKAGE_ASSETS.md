# PSP_PACKAGE_ASSETS — recursos de `resources.zip` (copiados para `ASSETS/PSP_PACKAGE/`)
| Arquivo | Verificado (file/ffprobe) | Uso proposto | Certeza |
|---|---|---|---|
| ICON0.PNG | PNG 142×80 RGBA | ícone do jogo no XMB (`PSP_EBOOT_ICON`) | nome padrão do PSP; tamanho difere do 144×80 que conheço — confirmar |
| ICON1.PMF | PSMF, H.264 480×272 29,97 fps, 53,7 s, 2,9 MB | ícone animado (`PSP_EBOOT_ICON1`) | nome padrão |
| PIC0.PNG | PNG 142×80 RGBA | `PSP_EBOOT_UNKPNG` (PIC0) | tamanho incomum (o PIC0 usual é 310×180?) — confirmar |
| PIC1.PNG | PNG 480×272 RGBA | fundo do XMB (`PSP_EBOOT_PIC1`) | ok |
| SND0.AT3 | ATRAC3plus 44,1 kHz estéreo 128 kb/s, 30,9 s (RIFF/WAVE) | som do XMB (`PSP_EBOOT_SND0`) | nome padrão |
| SAVE.PNG | PNG 80×80 RGBA | **provável** ícone do Savedata de `save.bin` | **inferido pelo nome — confirmar** |
| SAVE2.PNG | PNG 80×80 RGBA | ? (o prompt atual não prevê 2º Savedata) | **desconhecido — perguntar** |
| MODICON.PNG | PNG 80×80 RGBA | **provável** ícone padrão de mod sem `ICON0.PNG` | **inferido pelo nome — confirmar** |
O `Makefile` de `PSP/android_psp_compat` passa ICON0/ICON1/PIC0/PIC1/SND0 ao `build.mak` (condicional; **não validado**: sem toolchain aqui).
Ícones de Savedata (`SAVE*.PNG`) só serão usados na etapa Savedata (`save.bin`; ver D-003).
