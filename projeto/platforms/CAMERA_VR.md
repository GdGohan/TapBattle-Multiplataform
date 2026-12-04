# Câmera no cenário da luta e VR

As duas opções ficam em **Modos de Jogo** e são gravadas em `files/Config/CameraVR.ini`. Vêm desligadas.
No PC: `F6` troca a câmera e `F7` troca o modo VR.

```ini
Camera=off
VR=off
VRDepth=8
```

- `Camera`: `off`, `back` (traseira) ou `front` (frontal).
- `VR`: `off`, `phone` (celular em óculos), `sbs` (lado a lado) ou `openxr` (visor ligado ao PC).
- `VRDepth`: força do efeito 3D, de 0 a 20.
- A câmera só abre durante a luta. Até a imagem chegar (ou se ela falhar), o cenário normal continua na tela.
- Ligar o VR de celular já escolhe a câmera traseira.
- O menu só oferece as câmeras que existem. Num notebook só com a câmera frontal, a opção "traseira" não aparece e o jogo usa a frontal. Uma
  webcam USB conta como traseira, porque pode apontar para qualquer lado. No Linux, no navegador, no PSP, no 3DS e no Vita as duas opções
  aparecem sempre.

| Plataforma | Câmera | VR / 3D |
|---|---|---|
| Windows | Media Foundation (`cam_win.c`) | phone, sbs, openxr (`xr_openxr.c`, Direct3D 11) |
| Linux | V4L2 (`cam_linux.c`) | phone, sbs |
| macOS, iOS | AVFoundation (`cam_apple.m`) | phone, sbs |
| Android | `cam_android.c` + `android/java/TcbCamera.java` | phone, sbs |
| HTML5 | getUserMedia, exige HTTPS ou localhost (`cam_web.c`) | phone, sbs |
| 3DS (GPU) | câmeras do aparelho (`cam_3ds.c`) | tela 3D, pelo controle deslizante |
| PS Vita | câmeras do aparelho (`cam_vita.c`) | não |
| Wii U | câmera do GamePad (`cam_wiiu.c`) | não |
| PSP | Go!Cam (`cam_psp.c`) | não |
| Switch, PS2, Dreamcast | sem câmera | não |

O OpenXR usa o renderizador por software, escolhido quando o jogo abre com `VR=openxr`. Se a opção for ligada com o jogo aberto, reinicie
para ter a câmera do próprio visor (passthrough) no lugar do cenário.

Testes no PC: `TCB_CAMTEST=1` (imagem gerada no lugar da câmera), `TCB_CAMERA=back`, `TCB_STEREO=phone|sbs|openxr`, `TCB_STEREO_PX=<força>`.
