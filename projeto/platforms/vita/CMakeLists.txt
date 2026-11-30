# PS Vita: VPK com vitasdk + SDL2.
#   cmake -S projeto/platforms/vita -B build-vita && cmake --build build-vita    (VITASDK definido)
cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
endif()
project(TapBattle C)
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)
include(../common.cmake)
set(VITA_APP_NAME "Tap Battle")
set(VITA_TITLEID "TCBP00001")
set(VITA_VERSION "01.00")
add_executable(tapbattle ${TCB_SOURCES})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES})
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
target_link_libraries(tapbattle SDL2 SceDisplay_stub SceCtrl_stub SceAudio_stub SceAudioIn_stub SceSysmodule_stub
  SceGxm_stub SceCommonDialog_stub SceAppMgr_stub SceTouch_stub SceHid_stub SceMotion_stub SceIme_stub
  SceNet_stub SceNetCtl_stub SceAppUtil_stub ScePower_stub pthread m)
vita_create_self(eboot.bin tapbattle UNSAFE)
vita_create_vpk(tapbattle.vpk ${VITA_TITLEID} eboot.bin
  VERSION ${VITA_VERSION} NAME ${VITA_APP_NAME}
  FILE sce_sys/icon0.png sce_sys/icon0.png
  FILE sce_sys/pic0.png sce_sys/pic0.png
  FILE sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml)
# Dados do jogo: copiar assets/ e font.ttf para ux0:data/TapBattle/ (TCB_ROOT padrao do executavel abaixo).
target_compile_definitions(tapbattle PRIVATE TCB_DEFAULT_ROOT="ux0:data/TapBattle")
