# iOS (Xcode + SDL2)

**Status:** experimental. Compila no CI com CMake para iOS moderno. **iOS antigo (iPhone OS 2.x, 3.x e 4.0.x, 32 bits) não é
suportado:** o SDL2 2.30.9 não gera ARMv6, o CMake usa `DEPLOYMENT_TARGET 12.0` e o ES 2.0 não existe nesses sistemas.

* Ícones **sem transparência** (a App Store recusa o canal alfa): 1024, 180, 120. `LaunchImage.png` paisagem.
* Build sem assinatura (ver `CMakeLists.txt`):

      cmake -S projeto/platforms/ios -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 \
            -DSDL2_SRC=/caminho/SDL2-2.30.9
      cmake --build build-ios --config Release -- CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO

* Os dados do jogo (`assets/`, `font.ttf`) ficam na pasta Documents do app (pelo iTunes/Arquivos). Para instalar num
  aparelho, assine o `.app` ou empacote como `.ipa` (AltStore/Sideloadly). O CI gera `TapBattle-unsigned.ipa`.
<<<<<<< HEAD
=======

## Controles

Toque na tela ou controle Bluetooth (A toca nos menus e ataca, B é o ki, L toca no ícone do personagem). Tabela completa no `README.md` da raiz.

Câmera e VR: câmera traseira ou frontal e VR de celular. Ver `../CAMERA_VR.md`.
>>>>>>> deec5fe (commit)
