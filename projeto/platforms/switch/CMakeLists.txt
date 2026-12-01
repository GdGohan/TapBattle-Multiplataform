# Nintendo Switch: NRO com devkitA64 + libnx + SDL2 (pacote switch-sdl2 do devkitPro).
#   cmake -S projeto/platforms/switch -B build-switch -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake
#   cmake --build build-switch
cmake_minimum_required(VERSION 3.16)
project(TapBattle C)
include(../common.cmake)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
add_executable(tapbattle ${TCB_SOURCES})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${SDL2_INCLUDE_DIRS})
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
target_link_libraries(tapbattle ${SDL2_LIBRARIES} ${TCB_FF_LIBS} pthread m)
target_compile_definitions(tapbattle PRIVATE TCB_DEFAULT_ROOT="sdmc:/switch/TapBattle")
nx_generate_nacp(tapbattle.nacp NAME "Tap Battle" AUTHOR "port" VERSION "1.0")
nx_create_nro(tapbattle NACP tapbattle.nacp ICON "${CMAKE_CURRENT_SOURCE_DIR}/icon.jpg")
