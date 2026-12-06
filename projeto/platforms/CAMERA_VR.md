# Câmera no cenário da luta e VR

## Arena no mundo

Em **Modos de Jogo**, "Arena no mundo": desligada, distante, média ou grande (`Anchor=off|far|medium|large`; no PC, `F8`). **Distante** deixa os lutadores longe da câmera (arena a 55% do tamanho, com o cenário real em volta); média e grande aproximam. Sem câmera vale a colisão normal; detectar objetos do cenário não foi feito (precisa de profundidade).
O cenário, os lutadores e os efeitos ficam maiores que a tela, e você escolhe a parte que vê **girando o aparelho** (giroscópio). O placar e os
botões continuam presos na tela. A vista começa centralizada em cada luta e vai só até as bordas da arena. Combina com a câmera no cenário.

- **Sem giroscópio** (ex.: Galaxy A05s), usa o acelerômetro: vire o aparelho como um volante para olhar para os lados e incline a tela para
  olhar para cima ou para baixo. Girar o corpo não é percebido, porque a gravidade não muda. Ainda não testado em aparelho.
- Aparece nas versões SDL em aparelho com giroscópio ou acelerômetro (Android e iOS) e no PC com visor OpenXR. Não existe no iOS 3, nos consoles nem no navegador.
- No visor OpenXR, a tela virtual fica maior (1,6 ou 2,2 vezes) e você acompanha a luta com a cabeça. No Meta Quest 3 isso vale **pelo Link**, com o
  jogo rodando no PC; um app próprio do Quest ainda não existe (veja [`CONSOLES.md`](CONSOLES.md)).
- Testado só no PC, com o giro simulado (`TCB_ANCHOR_TEST=x,y`, em fração da tela). Falta confirmar num celular o sentido do giro e num visor o tamanho da tela.

## Câmera e VR

As duas opções ficam em **Modos de Jogo** e são gravadas em `Config/CameraVR.ini` (na pasta de dados). Vêm desligadas.
No PC: `F6` troca a câmera e `F7` troca o modo VR.

```ini
Camera=off
VR=off
VRDepth=8
Anchor=off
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
