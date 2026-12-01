# FFmpeg embutido (mp4 do VideoView / Story mode)
`build_ffmpeg.sh` compila um FFmpeg **minimo e estatico** (demux mov/mp3, decodificadores h264/aac/mp3; so LGPL) e o resultado entra no
binario final de cada plataforma: ninguem precisa instalar FFmpeg. O CI faz isso por plataforma (com cache) e passa
`FF_PREFIX=<pasta>` ao `Makefile.sdl` / aos CMakeLists / ao `android/assemble.sh` (`FF_ROOT`).

| Plataforma | Script | Observacao |
|---|---|---|
| Linux, macOS | `build_ffmpeg.sh <prefixo>` | nativo |
| Windows | `build_ffmpeg.sh <prefixo> --enable-cross-compile --target-os=mingw32 --arch=i686 --cross-prefix=i686-w64-mingw32-` | mingw no Linux |
| Android | `build_ffmpeg_android.sh <NDK> <saida> "<abis>"` | uma pasta por ABI |
| iOS | `build_ffmpeg_ios.sh <saida>` | precisa de Xcode |
| Switch, Wii U, 3DS, Vita, PS2 | `build_ffmpeg_console.sh <saida> <cross-prefix> <arch> [cpu]` | **melhor esforco**, nao validado |
| PSP | (nao usa) | o `VideoView` toca o PMF equivalente pelo sceMpeg |
| Dreamcast | (nao usa) | sem decodificador: o `VideoView` pula o video |

Se o FFmpeg nao compilar numa plataforma, o build continua **sem** ele e o `VideoView` apenas avisa "concluido/erro" para o jogo seguir
(`video_ffmpeg.h` tem stubs). Como a ligacao e estatica, quem distribuir o binario deve cumprir a LGPL (oferecer objetos para relink) -
veja https://ffmpeg.org/legal.html.
