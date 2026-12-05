# iOS (Xcode + SDL2)

**Status:** experimental.

| Aparelho | Arquivo do CI | Sistema |
|---|---|---|
| iPhone 5s em diante | `TCB-iOS-unsigned-gles2` | iOS 12 ou mais novo |
| iPhone 4, 4S, 5 e 5c | `TCB-iOS-armv7-unsigned` | iOS 7 ou mais novo |

A versão de 32 bits (`ios-armv7` no CI) compila, mas ainda não foi testada em aparelho. No touchHLE ela não abre janela. O Xcode atual não traz um SDK com armv7,
então o CI baixa o do iOS 14.5 do repositório `theos/sdks`. Nela não há vídeos, e os dados do jogo devem ser os de lowmem.
Para iOS 3 a 6, ver `../ios3`.

* Ícones **sem transparência** (a App Store recusa o canal alfa): 1024, 180, 120. `LaunchImage.png` paisagem.
* Build sem assinatura (ver `CMakeLists.txt`):

      cmake -S projeto/platforms/ios -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=12.0 \
            -DSDL2_SRC=/caminho/SDL2-2.30.9
      cmake --build build-ios --config Release -- CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO

* Os dados do jogo (`assets/`, `font.ttf`) ficam na pasta Documents do app (pelo iTunes/Arquivos). Para instalar num
  aparelho, assine o `.app` ou empacote como `.ipa` (AltStore/Sideloadly). O CI gera `TapBattle-unsigned.ipa`.

## Controles

Toque na tela ou controle Bluetooth (A toca nos menus e ataca, B é o ki, L toca no ícone do personagem). Tabela completa no `README.md` da raiz.

Câmera e VR: câmera traseira ou frontal e VR de celular. Ver `../CAMERA_VR.md`.
