# iOS: .app sem assinatura (SDL2 compilado junto, estatico) com CMake + Xcode.
#   cmake -S projeto/platforms/ios -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 \
#         -DSDL2_SRC=/caminho/SDL2-2.30.9
#   cmake --build build-ios --config Release -- CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO
# Os dados do jogo (assets/, font.ttf) ficam na pasta Documents do app (iTunes/Arquivos); TCB_DEFAULT_ROOT nao e usado.
cmake_minimum_required(VERSION 3.16)
<<<<<<< HEAD
project(TapBattle C)
include(../common.cmake)
=======
project(TapBattle C OBJC)
include(../common.cmake)
list(APPEND TCB_SOURCES ${TCB_COMPAT}/src/cam_apple.m ${TCB_COMPAT}/src/http_apple.m)      # camera no cenario da luta; download do banner
>>>>>>> deec5fe (commit)
if(NOT SDL2_SRC)
  message(FATAL_ERROR "Defina -DSDL2_SRC=<fontes do SDL2>")
endif()
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory(${SDL2_SRC} sdl2 EXCLUDE_FROM_ALL)
# Icone: o catalogo de assets precisa ser fonte do alvo (o Xcode o compila com actool e grava CFBundleIcons no Info.plist);
# a pasta AppIcon.appiconset solta nao entrava no .app.
set(TCB_ICON_CATALOG "${CMAKE_CURRENT_LIST_DIR}/Assets.xcassets")
set_source_files_properties(${TCB_ICON_CATALOG} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
add_executable(tapbattle MACOSX_BUNDLE ${TCB_SOURCES} ${TCB_ICON_CATALOG})
target_include_directories(tapbattle PRIVATE ${TCB_INCLUDES} ${SDL2_SRC}/include)
target_compile_options(tapbattle PRIVATE ${TCB_CFLAGS})
<<<<<<< HEAD
target_link_libraries(tapbattle PRIVATE SDL2-static SDL2main ${TCB_FF_LIBS} m)
# referencias fracas a funcoes so do PSP (ap_plat_log*, em j2c_memory.c): o ld da Apple exige -U (mesmo caso do macOS)
target_link_options(tapbattle PRIVATE -Wl,-U,_ap_plat_log_flush -Wl,-U,_ap_plat_log)
set_target_properties(tapbattle PROPERTIES
=======
target_compile_definitions(tapbattle PRIVATE TCB_CAM_APPLE)
set_source_files_properties(${TCB_COMPAT}/src/cam_apple.m ${TCB_COMPAT}/src/http_apple.m PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
target_link_libraries(tapbattle PRIVATE SDL2-static SDL2main ${TCB_FF_LIBS} m "-framework AVFoundation" "-framework CoreMedia" "-framework CoreVideo" "-framework Foundation")
# referencias fracas a funcoes so do PSP (ap_plat_log*, em j2c_memory.c): o ld da Apple exige -U (mesmo caso do macOS)
target_link_options(tapbattle PRIVATE -Wl,-U,_ap_plat_log_flush -Wl,-U,_ap_plat_log)
set_target_properties(tapbattle PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_LIST_DIR}/Info.plist.in"      # o padrao do CMake + NSCameraUsageDescription
>>>>>>> deec5fe (commit)
  MACOSX_BUNDLE_BUNDLE_NAME "Tap Battle"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.gdgohan.tapbattle.port"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME "AppIcon"
  XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2")
