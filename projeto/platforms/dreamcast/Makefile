# Sega Dreamcast: ELF com KallistiOS (KOS) + SDL.  make -C projeto/platforms/dreamcast   (KOS_BASE definido, `source environ.sh`)
# 16 MB de RAM + 8 MB de VRAM: usa -DTCB_LOWMEM (texturas CLUT8 mantidas assim no rasterizador) e a camada SDL 1.2
# (src/sdl12_compat.h, -DTCB_SDL12).
TARGET = tapbattle.elf
COMPAT = ../../PSP/android_psp_compat
PORTC  = ../../PORT_C
PSP_ONLY = demo_main.c game_main.c platform_psp.c platform_net_psp.c platform_osk_psp.c
SRCS = $(filter-out $(addprefix $(COMPAT)/src/,$(PSP_ONLY)),$(wildcard $(COMPAT)/src/*.c)) \
       $(foreach f,$(wildcard $(PORTC)/*.c),$(if $(findstring $$,$(f)),,$(f)))
OBJS = $(SRCS:.c=.o)
ifdef TCB_GLES1
KOS_CFLAGS += -DTCB_GLES1
endif
KOS_CFLAGS += -std=gnu99 -O2 -w -fpermissive -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -Wno-error=implicit-function-declaration -D_GNU_SOURCE -DAP_SDL -DTCB_SDL12 -DTCB_LOWMEM -DTCB_DC=1 \
              -I$(COMPAT)/include -I$(COMPAT)/third_party -I$(COMPAT)/src -I$(PORTC) -I$(PORTC)/include
all: rm-elf $(TARGET)
include $(KOS_BASE)/Makefile.rules
clean: rm-elf
	-rm -f $(OBJS)
rm-elf:
	-rm -f $(TARGET)
$(TARGET): $(OBJS)
	kos-cc -o $(TARGET) $(OBJS) -Wl,--allow-multiple-definition -Wl,--start-group -lSDL -lGL -lpthread -lm -Wl,--end-group
