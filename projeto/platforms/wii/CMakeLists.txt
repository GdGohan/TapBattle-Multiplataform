# Wii: boot.dol (devkitPPC + libogc + SDL2, pacote wii-sdl2 do devkitPro).
#   cmake -S projeto/platforms/wii -B build-wii -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Wii.cmake
#   cmake --build build-wii
cmake_minimum_required(VERSION 3.16)
project(TapBattle C)
include(../common.cmake)
tcb_find_sdl2(SDL2_LIB)
add_executable(tapbattle ${TCB_SOURCES})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${TCB_SDL2_INCLUDE})
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
# Wii tem 88 MB: usa o modo de baixo consumo e os dados leves (assets-lowmem).
# SDL_MAIN_HANDLED: o SDL2 do Wii renomeia main para SDL_main e o crt0 do libogc nao o chama (erro "undefined reference to main").
target_compile_definitions(tapbattle PRIVATE TCB_LOWMEM SDL_MAIN_HANDLED TCB_DEFAULT_ROOT="sd:/apps/TapBattle")
target_link_libraries(tapbattle ${SDL2_LIB} fat wiiuse bte m)
ogc_create_dol(tapbattle)
