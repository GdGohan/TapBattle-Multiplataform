# Fontes e opcoes comuns aos builds SDL2 com CMake (Vita, Switch, Wii U...). Incluido pelos CMakeLists de cada plataforma.
get_filename_component(TCB_PROJ "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(TCB_COMPAT "${TCB_PROJ}/PSP/android_psp_compat")
file(GLOB TCB_COMPAT_SRC "${TCB_COMPAT}/src/*.c")
list(FILTER TCB_COMPAT_SRC EXCLUDE REGEX "(demo_main|game_main)\\.c$")
file(GLOB TCB_PORT_SRC "${TCB_PROJ}/PORT_C/*.c")
list(FILTER TCB_PORT_SRC EXCLUDE REGEX "\\$")          # touhouflowerstap$1... nao entram no build
set(TCB_SOURCES ${TCB_COMPAT_SRC} ${TCB_PORT_SRC})
set(TCB_INCLUDES "${TCB_COMPAT}/include" "${TCB_COMPAT}/third_party" "${TCB_COMPAT}/src"
                 "${TCB_PROJ}/PORT_C" "${TCB_PROJ}/PORT_C/include")
set(TCB_CFLAGS -std=gnu99 -O2 -w -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -D_GNU_SOURCE -DAP_SDL)
