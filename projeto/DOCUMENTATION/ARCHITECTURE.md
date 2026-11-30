# ARCHITECTURE (provisória — Fase 1; será fechada na Fase 2)
## Fluxo original (Android)
`touhouflowerstap(Activity)` → `AndroidGLView(GLSurfaceView)` → `AndroidGLRender.onDrawFrame` → `TCBManajer.Run(GlobalWork)` →
`Draw/DrawExec` → `Graphics2D` (GLES20) ; entrada `Controller/KeyData/GamepadInput` ; som `SoundEffect` ; dados `Utility.read/writeDataFile`.
## Alvo (PSP)
```
main() ─ init (sceGu, sceCtrl, sceAudio, ms0:/) ─ seleção de MOD ─ loop { Input_poll → Game_run (porte de TCBManajer.Run) → Draw → sceGuSync/vblank }
```
Camadas: `PSP/` (Graphics, Audio, Input, System, Storage) ← `ANDROID_API/` (camada de compatibilidade existente, reaproveitada onde útil)
← `CORE/` (Engine, Memory, Scheduler) ← `GAME/` (porte de TCBManajer e módulos) ; `Tools/` (Python, offline).
## Camada existente (android_psp_compat.zip) — reaproveitamento
core, graphics_base/canvas, view (input), media (mixer), concurrent, animation, system, ui_*, gles_core/gles_psp, platform_psp/host.
Estado: testada no PC (gcc); **não compilada com psp-gcc**. Lacunas conhecidas: VideoView/MediaCodec, iluminação GL, java.* (coleções, regex, buffers), todo o código do jogo.
Decisão pendente: reaproveitar a emulação de GLES20 (`gles_*`) ou ir direto a sceGu no porte (DECISIONS.md D-002).
