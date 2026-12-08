# Nintendo DS / DSi: tapbattle.nds (devkitARM + libnds). Rodar pelo PowerShell com TMP gravavel (veja ../../PENDENTE.txt):
#   make -C projeto/platforms/nds DEVKITPRO=/d/devkitPro DEVKITARM=/d/devkitPro/devkitARM -j8
# Usa o jogo inteiro traduzido (PORT_C) + a camada android_psp_compat. Desenha no MOTOR 3D do DS (gles_nds.c + nds_hw.c):
# texturas 8 bpp com paleta na VRAM, sem quadro por software em RAM (o antigo gastava 480x272x4 = 510 KB).
# DS original tem 4 MB: so roda em modo DSi (16 MB). Veja ../CONSOLES.md.
TOP      := $(abspath $(CURDIR)/../..)
COMPAT   := $(TOP)/PSP/android_psp_compat
PORT     := $(TOP)/PORT_C
DEVKITPRO ?= /d/devkitPro
DEVKITARM ?= $(DEVKITPRO)/devkitARM
CALICO   := $(DEVKITPRO)/calico
LIBNDS   := $(DEVKITPRO)/libnds
CC       := $(DEVKITARM)/bin/arm-none-eabi-gcc
NDSTOOL  := $(DEVKITPRO)/tools/bin/ndstool
ARCH     := -mcpu=arm946e-s -mthumb -mthumb-interwork
OBJD     := build
EXCL     := sdl_main gles_sdlr demo_main game_main platform_psp platform_net_psp platform_osk_psp gles_soft
COMPAT_SRC := $(filter-out $(addprefix $(COMPAT)/src/,$(addsuffix .c,$(EXCL))),$(wildcard $(COMPAT)/src/*.c))
PORT_SRC := $(foreach f,$(wildcard $(PORT)/*.c),$(if $(findstring $$,$(f)),,$(f)))
SRCS     := $(COMPAT_SRC) $(PORT_SRC) $(CURDIR)/nds_main.c $(CURDIR)/nds_glue.c $(CURDIR)/nds_hw.c $(CURDIR)/gles_nds.c $(CURDIR)/nds_soft_stub.c
OBJS     := $(patsubst %.c,$(OBJD)/%.o,$(notdir $(SRCS)))
CFLAGS   := $(ARCH) -Os -ffunction-sections -fdata-sections -w -std=gnu99 -D_GNU_SOURCE -D__NDS__ -DARM9 -DAP_SDL -DTCB_LOWMEM -DTCB_NDS -DAP_PROF_OFF -DTCB_TEXCACHE_KB=384 -DMAX_BATCH=1024 -DTCB_NO_CAMTEST $(NDS_EXTRA) \
            -I$(LIBNDS)/include -I$(CALICO)/include -I$(CURDIR) -I$(COMPAT)/include -I$(COMPAT)/third_party -I$(COMPAT)/src -I$(PORT) -I$(PORT)/include \
            -Wno-error=int-conversion -Wno-error=incompatible-pointer-types
# gles_core.c implementa glGenTextures/glBindTexture/glTexImage2D/glDeleteTextures (a API GL do jogo), com os mesmos
# nomes que o videoGL do libnds: renomeia so nas fontes do jogo (nds_hw.c, que fala com o libnds, fica com os nomes originais).
GLREN    := -DglGenTextures=core_glGenTextures -DglDeleteTextures=core_glDeleteTextures -DglBindTexture=core_glBindTexture -DglTexImage2D=core_glTexImage2D
LDFLAGS  := -Wl,--wrap=malloc -Wl,--wrap=realloc -Wl,--wrap=calloc -specs=$(CALICO)/share/ds9.specs $(ARCH) -Wl,--gc-sections -L$(CALICO)/lib -L$(LIBNDS)/lib
LIBS     := -lfilesystem -lfat -ldswifi9 -lnds9 -lcalico_ds9 -lm
VPATH    := $(COMPAT)/src $(PORT) $(CURDIR)

all: tapbattle.nds
$(OBJD):
	mkdir -p $(OBJD)
$(OBJD)/nds_main.o $(OBJD)/nds_glue.o $(OBJD)/nds_hw.o $(OBJD)/gles_nds.o $(OBJD)/nds_soft_stub.o: GLREN :=
$(OBJD)/%.o: %.c | $(OBJD)
	$(CC) $(CFLAGS) $(GLREN) -c $< -o $@
tapbattle.elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LIBS) -o $@
# DATA=pasta (com assets/ e font.ttf): vai para dentro da ROM (NitroFS), como a imagem de disco do PS2/Dreamcast. Sem DATA, os dados vem do cartao (fat:/TapBattle).
tapbattle.nds: tapbattle.elf
	$(NDSTOOL) -c $@ -t TapBattle -9 $< -7 $(CALICO)/bin/ds7_maine.elf -b $(CALICO)/share/nds-icon.bmp "Tap Battle;Dragon Ball Tap Battle;GdGohan" $(if $(DATA),-d $(DATA))
clean:
	rm -rf $(OBJD) tapbattle.elf tapbattle.nds
