# PlayStation 2: ELF com ps2sdk + SDL2 (ps2sdk-ports, pacote "sdl2").
#   cmake -S projeto/platforms/ps2 -B build-ps2 -DCMAKE_TOOLCHAIN_FILE=$PS2DEV/share/ps2dev.cmake
#   cmake --build build-ps2
# O PS2 tem 32 MB de RAM: o heap do jogo (~37 MB so ate o titulo) nao cabe sem reduzir texturas (ver README.md).
cmake_minimum_required(VERSION 3.16)
project(TapBattle C)
include(../common.cmake)
tcb_find_sdl2(TCB_SDL2)
add_executable(tapbattle.elf ${TCB_SOURCES})
target_include_directories(tapbattle.elf PRIVATE ${TCB_INCLUDES} ${TCB_SDL2_INCLUDE})
target_compile_options(tapbattle.elf PRIVATE ${TCB_CFLAGS})
target_compile_definitions(tapbattle.elf PRIVATE TCB_DEFAULT_ROOT="mass:/TapBattle" TCB_LOWMEM TCB_PS2)
# Bibliotecas que o SDL2 do ps2sdk-ports usa (video GS, DMA, audio, USB/mass, patches de libc)
# SDL2main: o SDL2 do ps2sdk-ports renomeia main -> SDL_main (SDL_main.h); o main de verdade vem de libSDL2main.a
target_link_libraries(tapbattle.elf SDL2main ${TCB_SDL2} ${TCB_FF_LIBS} gskit dmakit audsrv patches debug m)
target_link_options(tapbattle.elf PRIVATE -Wl,--wrap=fopen)   # nomes de arquivo no CD (src/ps2_cd.c)
