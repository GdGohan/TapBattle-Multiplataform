# Build PSP (PSPSDK / psp-gcc). Uso:  make   -> EBOOT.PBP
TARGET = TCB_PSP
OBJS = src/core.o src/graphics_base.o src/graphics_canvas.o src/view.o src/media.o \
<<<<<<< HEAD
       src/gles_core.o src/gles_psp.o src/platform_psp.o \
=======
       src/gles_core.o src/gles_psp.o src/gles_stereo.o src/tcb_camera.o src/tcb_http.o src/cam_psp.o src/xr_openxr.o src/platform_psp.o \
>>>>>>> deec5fe (commit)
       src/stb_impl.o src/concurrent.o src/animation.o src/system.o src/ui_view.o src/ui_draw.o src/ui_root.o src/ui_overlay.o src/net_util.o src/vorbis_impl.o src/mp3_impl.o src/gles_tiles.o src/video_core.o src/video_psp.o src/game_video.o src/tcb_video.o src/bgm.o src/game_main.o src/prof.o src/platform_net_psp.o \
       $(patsubst ../../PORT_C/%.c,../../PORT_C/%.o,$(foreach f,$(wildcard ../../PORT_C/*.c),$(if $(findstring $$,$(f)),,$(f)))) \
       src/platform_osk_psp.o
INCDIR  = include third_party src ../../PORT_C ../../PORT_C/include
# APIs Android opcionais ainda representadas por J2C_TODO podem aparecer em
# campos ponteiro de caminhos que não são usados no PSP. Mantemos o warning,
# mas não bloqueamos o build inteiro por essa conversão de fallback.
CFLAGS  = -O2 -G0 -Wall -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -std=gnu99 -MMD -MP
# A GPU do PSP e de funcao fixa: o caminho ES 1.1 (TCB_GLES1) vai direto ao GU; o ES 2.0 emula shaders na CPU (GL20.c) e e muito mais lento. GLES2=1 volta ao ES 2.0.
ifneq ($(GLES2),1)
CFLAGS += -DTCB_GLES1
endif
CFLAGS += $(EXTRA_CF)
<<<<<<< HEAD
LIBS    = -lpspgu -lpspaudio -lpspmpeg -lpsppower
=======
LIBS    = -lpspgu -lpspaudio -lpspmpeg -lpsppower -lpspusb -lpspusbcam -lpspjpeg
>>>>>>> deec5fe (commit)
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = TCB PSP
# Recursos do pacote XMB (ASSETS/PSP_PACKAGE, enviados pelo usuario). Condicional: sem o arquivo, o build segue sem o item.
PKG = ../../ASSETS/PSP_PACKAGE
ifneq ($(wildcard $(PKG)/ICON0.PNG),)
PSP_EBOOT_ICON = $(PKG)/ICON0.PNG
endif
ifneq ($(wildcard $(PKG)/ICON1.PMF),)
PSP_EBOOT_ICON1 = $(PKG)/ICON1.PMF
endif
ifneq ($(wildcard $(PKG)/PIC0.PNG),)
PSP_EBOOT_UNKPNG = $(PKG)/PIC0.PNG
endif
ifneq ($(wildcard $(PKG)/PIC1.PNG),)
PSP_EBOOT_PIC1 = $(PKG)/PIC1.PNG
endif
ifneq ($(wildcard $(PKG)/SND0.AT3),)
PSP_EBOOT_SND0 = $(PKG)/SND0.AT3
endif
BUILD_PRX = 1
# Memoria estendida (52 MB em PSP-2000/3000/Go e no PPSSPP). O SDK atual gera MEMSIZE=2 por padrao,
# que o PPSSPP ignora (so aceita 1): sem isto o heap fica em ~18 MB e as texturas/.pac nao cabem.
PSP_LARGE_MEMORY = 1
# build.mak acrescenta pspdebug, pspdisplay, pspge, pspctrl, pspnet e
# pspnet_apctl. Manter essas bibliotecas apenas no ponto padrao evita stubs
# duplicados/reordenados e permite ao psp-fixup-imports gerar codigo executavel.
NO_FIXUP_IMPORTS ?= 0
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

# Regenerar PARAM.SFO sempre (um PARAM.SFO antigo na pasta impedia o MEMSIZE correto).
.PHONY: PARAM.SFO
# dependencias de headers geradas por -MMD (build incremental confiavel)
-include $(OBJS:.o=.d)
