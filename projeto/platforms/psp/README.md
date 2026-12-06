# PSP (EBOOT.PBP)
Usa os arquivos de `projeto/ASSETS/PSP_PACKAGE` (o Makefile do PSP os embute no EBOOT):
* `ICON0.PNG` 144x80 (icone do XMB), `ICON1.PMF` (icone animado, opcional), `PIC0.PNG` 310x180 (informacao),
  `PIC1.PNG` 480x272 (fundo), `SND0.AT3` (som do XMB). Ver `projeto/DOCUMENTATION/PSP_PACKAGE_ASSETS.md`.

## Video (VideoView do Story/Extra mode)
No PSP o `VideoView` toca o **PMF** equivalente: `Story/x.mp4` -> `Story/x.pmf` (o mesmo player de `Video.dac`: `video_psp.c`/sceMpeg, com
`x.ogg` de audio opcional ao lado; converta com `Tools/video_converter.py`). Sem PMF, o `VideoView` pula o video (onError/onCompletion).
Nas demais plataformas SDL o mp4 e decodificado pelo FFmpeg quando compilado com `-DTCB_FFMPEG` (`Makefile.sdl FFMPEG=1`, CI Linux/macOS).

## Controles

X toca nos menus e ataca, bola é o ki, L toca no ícone do personagem. O cursor aparece na luta quando os botões somem da tela. Tabela completa no `README.md` da raiz.

Câmera e VR: Go!Cam. Ver `../CAMERA_VR.md`.

## Mods
Com `Mods/<nome>/` ao lado de `Config/` (no PSP: `assets/Mods/`), o jogo mostra a tela de mods antes de carregar (fundo `Config/ModLoader/bg.jpg`, ícone `mod_icon.png`). As setas e o botão de confirmar funcionam como nos diálogos do jogo. Formato do mod: [`base/assets/info/README.md`](../../../base/assets/info/README.md#carregador-de-mods).
