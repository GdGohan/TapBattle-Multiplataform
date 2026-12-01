# Wii U: RPX/WUHB com devkitPPC + wut + SDL2 (pacotes wut e wiiu-sdl2 do devkitPro).
#   cmake -S projeto/platforms/wiiu -B build-wiiu -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/WiiU.cmake
#   cmake --build build-wiiu
# O Wii U e big-endian: ver README.md (leitura dos .pac e portavel; o resto da camada ainda nao foi auditado).
cmake_minimum_required(VERSION 3.16)
project(TapBattle C)
include(../common.cmake)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
add_executable(tapbattle ${TCB_SOURCES})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${SDL2_INCLUDE_DIRS})
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
target_compile_definitions(tapbattle PRIVATE TCB_DEFAULT_ROOT="fs:/vol/external01/wiiu/apps/TapBattle")
target_link_libraries(tapbattle ${SDL2_LIBRARIES} ${TCB_FF_LIBS} pthread m)
wut_create_rpx(tapbattle)
wut_create_wuhb(tapbattle
  NAME "Tap Battle"
  SHORTNAME "Tap Battle"
  AUTHOR "port"
  ICON "${CMAKE_CURRENT_SOURCE_DIR}/icon.png"
  TVSPLASH "${CMAKE_CURRENT_SOURCE_DIR}/splash_tv.png"
  DRCSPLASH "${CMAKE_CURRENT_SOURCE_DIR}/splash_drc.png")
