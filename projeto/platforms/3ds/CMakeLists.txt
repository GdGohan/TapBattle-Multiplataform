# Nintendo 3DS: 3DSX com devkitARM + libctru + SDL2 (pacote 3ds-sdl2 do devkitPro, SDL 2.26+ tem o driver N3DS).
#   cmake -S projeto/platforms/3ds -B build-3ds -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/3DS.cmake
#   cmake --build build-3ds
# O New 3DS tem 256 MB; o 3DS antigo, 128 MB (sem o heap de ~40 MB de texturas, ver README.md).
cmake_minimum_required(VERSION 3.16)
project(TapBattle C)
include(../common.cmake)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
add_executable(tapbattle ${TCB_SOURCES} ${CMAKE_CURRENT_SOURCE_DIR}/ctr_dsp.c)
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${SDL2_INCLUDE_DIRS} ${DEVKITPRO}/libctru/include)
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS} -O3 -ffast-math -fno-math-errno)
# RAM curta: texturas recortadas + CLUT8 (otimizacao de memoria; os PCs nao usam)
target_compile_definitions(tapbattle PRIVATE TCB_COMPACT)
target_compile_definitions(tapbattle PRIVATE TCB_DEFAULT_ROOT="sdmc:/3ds/TapBattle")
target_link_libraries(tapbattle ${SDL2_LIBRARIES} ${TCB_FF_LIBS} pthread m)
ctr_generate_smdh(tapbattle.smdh NAME "Tap Battle" DESCRIPTION "Tap Battle (port)" AUTHOR "port"
                  ICON "${CMAKE_CURRENT_SOURCE_DIR}/icon.png")
ctr_create_3dsx(tapbattle SMDH tapbattle.smdh)
