# iOS (Xcode + SDL2)
* Icones **sem transparencia** (a App Store recusa canal alfa): 1024, 180, 120. `LaunchImage.png` paisagem.
* Build sem assinatura: ver `CMakeLists.txt` (Xcode + SDL2 estatico). Para instalar num aparelho, assine o `.app`
  (ou empacote como `.ipa` e use AltStore/Sideloadly). O CI gera `TapBattle-unsigned.ipa`.
