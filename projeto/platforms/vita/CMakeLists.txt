# PS Vita: VPK com vitasdk + SDL2 do vitasdk (pacote "sdl2" do vdpm, ja incluso na imagem docker vitasdk/vitasdk).
#   cmake -S projeto/platforms/vita -B build-vita && cmake --build build-vita    (VITASDK definido)
#
# Backend: o mesmo dos PCs (sdl_main.c + gles_soft.c + platform_host.c). O SDL2 do Vita desenha com sceGxm, le os
# botoes com sceCtrl, o toque com sceTouch e toca o audio com sceAudio. Os arquivos exclusivos do PSP (PSPSDK) ficam
# fora (ver ../common.cmake).
cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(NOT DEFINED ENV{VITASDK})
    message(FATAL_ERROR "Defina VITASDK (pasta do vitasdk)")
  endif()
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
endif()
project(TapBattle C CXX)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)
include(../common.cmake)
set(VITA_APP_NAME "Tap Battle")
set(VITA_TITLEID "TCBP00001")
set(VITA_VERSION "01.00")

tcb_find_sdl2(TCB_SDL2)
add_executable(tapbattle ${TCB_SOURCES})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${TCB_SDL2_INCLUDE})
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
# RAM curta: texturas recortadas + CLUT8 (otimizacao de memoria; os PCs nao usam)
target_compile_definitions(tapbattle PRIVATE TCB_COMPACT)
# Dados do jogo: copiar assets/ e font.ttf para ux0:data/TapBattle/ (raiz padrao do executavel).
target_compile_definitions(tapbattle PRIVATE TCB_DEFAULT_ROOT="ux0:data/TapBattle")
# Estaticas: SDL2 primeiro, depois os stubs dos modulos do sistema que ele usa (o alvo SDL2::SDL2-static ja os traz;
# repetidos aqui para o caso de libSDL2.a sem pacote CMake).
target_link_libraries(tapbattle ${TCB_SDL2} ${TCB_FF_LIBS}
  SceDisplay_stub SceCtrl_stub SceAudio_stub SceAudioIn_stub SceSysmodule_stub SceGxm_stub SceCommonDialog_stub
  SceAppMgr_stub SceTouch_stub SceHid_stub SceMotion_stub SceIme_stub SceKernelDmacMgr_stub SceAppUtil_stub
<<<<<<< HEAD
  ScePower_stub SceNet_stub SceNetCtl_stub pthread m stdc++)
=======
  SceCamera_stub ScePower_stub SceNet_stub SceNetCtl_stub pthread m stdc++)
>>>>>>> deec5fe (commit)
# O SDL2 do vitasdk puxa o libvitaGL.a (que define glGetError & cia, tambem definidos em gles_core.c) e libstdc++ (std::string do
# driver de video). Nossas funcoes gl* valem (sao as que o jogo chama): deixe o ld aceitar a duplicata.
target_link_options(tapbattle PRIVATE -Wl,--allow-multiple-definition)
# O libvitaGL.a e C++: linka com o driver C++ (g++), que poe o libstdc++/libsupc++ depois do libvitaGL na ordem certa.
set_target_properties(tapbattle PROPERTIES LINKER_LANGUAGE CXX)

vita_create_self(eboot.bin tapbattle UNSAFE)
set(S "${CMAKE_CURRENT_SOURCE_DIR}/sce_sys")
vita_create_vpk(tapbattle.vpk ${VITA_TITLEID} eboot.bin
  VERSION ${VITA_VERSION} NAME ${VITA_APP_NAME}
  FILE ${S}/icon0.png sce_sys/icon0.png
  FILE ${S}/pic0.png sce_sys/pic0.png
  FILE ${S}/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE ${S}/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE ${S}/livearea/contents/template.xml sce_sys/livearea/contents/template.xml)
