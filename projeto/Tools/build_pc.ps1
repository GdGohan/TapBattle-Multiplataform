# Build do PC no Windows com o w64devkit portatil em psp/toolchain (sem instalar nada no sistema).
#   powershell -File Tools/build_pc.ps1 host      -> tcb_host.exe (sem janela; capturas .ppm, testes)
#   powershell -File Tools/build_pc.ps1 win       -> tcb_pc.exe   (janela GDI + waveOut, jogavel)
#   powershell -File Tools/build_pc.ps1 tests     -> testes da camada (Makefile.host)
# Saida: log em $env:BUILD_LOG (padrao: build_<alvo>.log na pasta android_psp_compat).
param([string]$Target = 'host', [string]$Extra = '')
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)          # .../projeto
$tool = Join-Path (Split-Path -Parent $root) 'toolchain\w64devkit\bin'
if (-not (Test-Path (Join-Path $tool 'gcc.exe'))) { throw "w64devkit nao encontrado em $tool" }
$env:PATH = "$tool;$env:PATH"
$compat = Join-Path $root 'PSP\android_psp_compat'
Set-Location $compat
$n = [Environment]::ProcessorCount
$log = if ($env:BUILD_LOG) { $env:BUILD_LOG } else { Join-Path $compat "build_$Target.log" }
$logU = $log -replace '\\', '/'
switch ($Target) {
  'host'  { $cmd = "make -f Makefile.game_host MINGW=1 -j$n $Extra" }
  'win'   { $cmd = "make -f Makefile.win CC=gcc WINDRES=windres -j$n $Extra" }
  'tests' { $cmd = "make -f Makefile.host CC=gcc $Extra" }
  'sdl'   {
    $sdl = Get-ChildItem (Join-Path (Split-Path -Parent $root) 'toolchain') -Directory -Filter 'SDL2-*' | Select-Object -First 1
    if (-not $sdl) { throw "SDL2 (mingw) nao encontrado em toolchain/" }
    $sdlU = (Join-Path $sdl.FullName 'i686-w64-mingw32') -replace '\\', '/'
    $cmd = "make -f Makefile.sdl MINGW=1 SDL2='$sdlU' -j$n $Extra && cp '$sdlU/bin/SDL2.dll' ."
  }
  default { throw "alvo desconhecido: $Target" }
}
$t0 = Get-Date
& sh -c "$cmd > '$logU' 2>&1; echo `$? > '$logU.rc'"
$rc = [int](Get-Content "$log.rc")
$errs = @(Select-String -Path $log -Pattern 'error:|undefined reference' | ForEach-Object { $_.Line })
"alvo=$Target rc=$rc segundos=$([int]((Get-Date) - $t0).TotalSeconds) erros=$($errs.Count) log=$log"
$errs | Select-Object -First 40
exit $rc
