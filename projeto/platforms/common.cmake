# Fontes e opcoes comuns aos builds SDL2 com CMake (Vita, Switch, Wii U...). Incluido pelos CMakeLists de cada plataforma.
#
# Selecao de arquivos (a mesma do Makefile.sdl):
#   * camada android_psp_compat inteira, MENOS o que e exclusivo do PSP (PSPSDK: sceGu, sceMpeg, sceUtility...) e os
#     pontos de entrada do PSP (game_main.c, demo_main.c). gles_psp.c e video_psp.c ficam: tem o caminho nao-PSP
#     (VideoPlayer so com relogio, backend GU nulo). O backend SDL2 entra por sdl_main.c (-DAP_SDL) +
#     game_boot.c + gles_soft.c (rasterizador em software) + platform_host.c (pthread).
#   * PORT_C inteira, menos os arquivos "Classe$N.c" (anonimas antigas; hoje viram funcoes dentro da classe externa).
# Os arquivos PSP tambem tem #ifdef __PSP__ no corpo; a exclusao aqui so evita compilar unidades vazias e deixa claro
# o que cada plataforma usa.
get_filename_component(TCB_PROJ "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(TCB_COMPAT "${TCB_PROJ}/PSP/android_psp_compat")
file(GLOB TCB_COMPAT_SRC "${TCB_COMPAT}/src/*.c")
list(FILTER TCB_COMPAT_SRC EXCLUDE REGEX
     "/(demo_main|game_main|platform_psp|platform_net_psp|platform_osk_psp)\\.c$")
file(GLOB TCB_PORT_SRC "${TCB_PROJ}/PORT_C/*.c")
list(FILTER TCB_PORT_SRC EXCLUDE REGEX "\\$")
set(TCB_SOURCES ${TCB_COMPAT_SRC} ${TCB_PORT_SRC})
set(TCB_INCLUDES "${TCB_COMPAT}/include" "${TCB_COMPAT}/third_party" "${TCB_COMPAT}/src"
                 "${TCB_PROJ}/PORT_C" "${TCB_PROJ}/PORT_C/include")
set(TCB_CFLAGS -std=gnu99 -O2 -w -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -D_GNU_SOURCE -DAP_SDL)
# TCB_LOWMEM=ON: modo de baixo consumo de memoria (PS2, Dreamcast). TCB_FFMPEG=ON: mp4 pelo FFmpeg (plataformas que o tenham).
option(TCB_LOWMEM "modo de baixo consumo" OFF)
option(TCB_GLES1 "renderer GL ES 1.1 (pipeline fixo) em vez de ES 2.0" OFF)
if(TCB_GLES1)
  list(APPEND TCB_CFLAGS -DTCB_GLES1)
endif()
option(TCB_FFMPEG "decodificar mp4 com FFmpeg" OFF)
if(TCB_LOWMEM)
  list(APPEND TCB_CFLAGS -DTCB_LOWMEM)
endif()
# FF_PREFIX: FFmpeg minimo estatico (platforms/ffmpeg/build_ffmpeg.sh); sem ele (ou se o build do FFmpeg falhar) o VideoView so pula o video.
set(TCB_FF_LIBS "")
if(FF_PREFIX AND EXISTS "${FF_PREFIX}/lib/libavcodec.a")
  list(APPEND TCB_CFLAGS -DTCB_FFMPEG)
  list(APPEND TCB_INCLUDES "${FF_PREFIX}/include")
  set(TCB_FF_LIBS ${FF_PREFIX}/lib/libavformat.a ${FF_PREFIX}/lib/libavcodec.a ${FF_PREFIX}/lib/libswscale.a
                  ${FF_PREFIX}/lib/libswresample.a ${FF_PREFIX}/lib/libavutil.a)
  message(STATUS "FFmpeg estatico: ${FF_PREFIX}")
elseif(TCB_FFMPEG)
  list(APPEND TCB_CFLAGS -DTCB_FFMPEG)
endif()

# tcb_find_sdl2(<var>): SDL2 DO PROPRIO SDK da plataforma (nunca o do PC). Procura primeiro o pacote CMake exportado
# pelo SDL2 (SDL2Config.cmake, alvo SDL2::SDL2-static ou SDL2::SDL2); senao, cabecalho SDL.h + libSDL2.a dentro do
# CMAKE_FIND_ROOT_PATH que o toolchain do SDK define. Devolve em <var> o que passar para target_link_libraries e define
# TCB_SDL2_INCLUDE (pasta que contem SDL.h, pois sdl_main.c faz #include <SDL.h>).
function(tcb_find_sdl2 out)
  find_package(SDL2 CONFIG QUIET)
  if(TARGET SDL2::SDL2-static)
    set(lib SDL2::SDL2-static)
  elseif(TARGET SDL2::SDL2)
    set(lib SDL2::SDL2)
  endif()
  find_path(TCB_SDL2_INCLUDE SDL.h PATH_SUFFIXES SDL2 include/SDL2)
  if(NOT TCB_SDL2_INCLUDE)
    message(FATAL_ERROR "SDL.h nao encontrado no SDK desta plataforma (instale o SDL2 do SDK: vdpm sdl2 / dkp-pacman ...)")
  endif()
  if(NOT lib)
    find_library(TCB_SDL2_LIB SDL2)
    if(NOT TCB_SDL2_LIB)
      message(FATAL_ERROR "libSDL2 nao encontrada no SDK desta plataforma")
    endif()
    set(lib ${TCB_SDL2_LIB})
  endif()
  message(STATUS "SDL2: ${lib} (SDL.h em ${TCB_SDL2_INCLUDE})")
  set(${out} ${lib} PARENT_SCOPE)
  set(TCB_SDL2_INCLUDE ${TCB_SDL2_INCLUDE} PARENT_SCOPE)
endfunction()
