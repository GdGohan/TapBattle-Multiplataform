# Nintendo 3DS com GPU (citro3d/PICA200): mesmo jogo, backend gles_c3d.c em vez do rasterizador por software. Entrada propria
# (ctr_main.c): nao usa o video do SDL; SDL so para audio. Compilar como o build 3ds (mesmo SDL2 estatico + devkitPro 3ds-cmake).
cmake_minimum_required(VERSION 3.16)
project(TapBattleGPU C ASM)   # ASM: vshader_shbin.s (bin2s) precisa ser montado
include(../common.cmake)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
list(FILTER TCB_SOURCES EXCLUDE REGEX "/sdl_main[.]c$")      # sem o video do SDL
list(APPEND TCB_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/ctr_main.c ${CMAKE_CURRENT_SOURCE_DIR}/ctr_hw.c ${CMAKE_CURRENT_SOURCE_DIR}/../3ds/ctr_dsp.c)
# shader: picasso -> vshader.shbin -> embutido por vshader_blob.S (.incbin; define vshader_shbin e vshader_shbin_size)
add_custom_command(OUTPUT vshader.shbin COMMAND ${DEVKITPRO}/tools/bin/picasso -o vshader.shbin ${CMAKE_CURRENT_SOURCE_DIR}/vshader.v.pica
                   DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/vshader.v.pica)
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/vshader_blob.S PROPERTIES
                            OBJECT_DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/vshader.shbin COMPILE_FLAGS "-I${CMAKE_CURRENT_BINARY_DIR}")
add_executable(tapbattle ${TCB_SOURCES} ${CMAKE_CURRENT_SOURCE_DIR}/vshader_blob.S)
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${SDL2_INCLUDE_DIRS} ${CMAKE_CURRENT_BINARY_DIR} ${DEVKITPRO}/libctru/include ${DEVKITPRO}/portlibs/3ds/include)
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS} -O3 -ffast-math -fno-math-errno)
target_compile_definitions(tapbattle PRIVATE TCB_COMPACT TCB_C3D TCB_GLES1 TCB_DEFAULT_ROOT="sdmc:/3ds/TapBattle")
target_link_libraries(tapbattle ${SDL2_LIBRARIES} ${TCB_FF_LIBS} citro3d ctru pthread m)
ctr_generate_smdh(tapbattle.smdh NAME "Tap Battle GPU" DESCRIPTION "Tap Battle (port, GPU)" AUTHOR "port"
                  ICON "${CMAKE_CURRENT_SOURCE_DIR}/icon.png")
ctr_create_3dsx(tapbattle SMDH tapbattle.smdh)
