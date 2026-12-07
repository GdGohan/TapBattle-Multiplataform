# Nintendo DS / DSi: tapbattle.nds (devkitARM + libnds). Rodar pelo PowerShell com TMP gravavel (veja ../../PENDENTE.txt):
#   make -C projeto/platforms/nds DEVKITPRO=/d/devkitPro DEVKITARM=/d/devkitPro/devkitARM -j8
# Usa o jogo inteiro traduzido (PORT_C) + a camada android_psp_compat com o rasterizador por software e platform_host.c (pthread do calico).
# DS original tem 4 MB: so roda em modo DSi (16 MB). Veja ../CONSOLES.md.
TOP      := $(abspath $(CURDIR)/../..)
COMPAT   := $(TOP)/PSP/android_psp_compat
PORT     := $(TOP)/PORT_C
DEVKITPRO ?= /d/devkitPro
CALICO   := $(DEVKITPRO)/calico
LIBNDS   := $(DEVKITPRO)/libnds
CC       := arm-none-eabi-gcc
ARCH     := -mcpu=arm946e-s -mthumb -mthumb-interwork
OBJD     := build
EXCL     := sdl_main gles_sdlr demo_main game_main platform_psp platform_net_psp platform_osk_psp
COMPAT_SRC := $(filter-out $(addprefix $(COMPAT)/src/,$(addsuffix .c,$(EXCL))),$(wildcard $(COMPAT)/src/*.c))
PORT_SRC := $(foreach f,$(wildcard $(PORT)/*.c),$(if $(findstring $$,$(f)),,$(f)))
SRCS     := $(COMPAT_SRC) $(PORT_SRC) $(CURDIR)/nds_main.c $(CURDIR)/nds_glue.c
OBJS     := $(patsubst %.c,$(OBJD)/%.o,$(notdir $(SRCS)))
CFLAGS   := $(ARCH) -Os -ffunction-sections -fdata-sections -w -std=gnu99 -D_GNU_SOURCE -D__NDS__ -DARM9 -DAP_SDL -DTCB_LOWMEM -DTCB_NDS -DAP_PROF_OFF -DTCB_TEXCACHE_KB=1536 $(NDS_EXTRA) \
            -I$(LIBNDS)/include -I$(CALICO)/include -I$(COMPAT)/include -I$(COMPAT)/third_party -I$(COMPAT)/src -I$(PORT) -I$(PORT)/include \
            -Wno-error=int-conversion -Wno-error=incompatible-pointer-types
LDFLAGS  := -Wl,--wrap=malloc -Wl,--wrap=realloc -Wl,--wrap=calloc -specs=$(CALICO)/share/ds9.specs $(ARCH) -Wl,--gc-sections -L$(CALICO)/lib -L$(LIBNDS)/lib
LIBS     := -lfilesystem -lfat -ldswifi9 -lnds9 -lcalico_ds9 -lm
VPATH    := $(COMPAT)/src $(PORT) $(CURDIR)

all: tapbattle.nds
$(OBJD):
	mkdir -p $(OBJD)
$(OBJD)/%.o: %.c | $(OBJD)
	$(CC) $(CFLAGS) -c $< -o $@
tapbattle.elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LIBS) -o $@
# DATA=pasta (com assets/ e font.ttf): vai para dentro da ROM (NitroFS), como a imagem de disco do PS2/Dreamcast. Sem DATA, os dados vem do cartao (fat:/TapBattle).
tapbattle.nds: tapbattle.elf
	ndstool -c $@ -9 $< -7 $(CALICO)/bin/ds7_maine.elf -b $(CALICO)/share/nds-icon.bmp "Tap Battle;Dragon Ball Tap Battle;GdGohan" $(if $(DATA),-d $(DATA))
clean:
	rm -rf $(OBJD) tapbattle.elf tapbattle.nds
