@echo off
setlocal enabledelayedexpansion

set "FF=tools\ffmpeg.exe"
set "PD=tools\psmfdump.exe"
set "PY=python"
set "PYMUX=tools\mp4_to_pmf.py"
set "TEMPLATE=tools\template.pmf"
set "FFFLAGS=-hide_banner -loglevel error -y"
set "FIT=crop"

call :check_tools
if errorlevel 1 (
    echo.
    pause
    exit /b 1
)
call :ensure_dirs

:menu
cls
echo.
echo  ============================================================
echo   PSP PMF Toolkit
echo  ============================================================
echo.
echo    1.  Video (mp4, avi, webm) --^> PMF
echo    2.  PMF --^> MP4
echo    F.  Fit: %FIT%  (crop fills the screen, letterbox keeps all the image)
echo    X.  Exit
echo.
set "CHOICE="
set /p CHOICE=   Choose: 
if "%CHOICE%"=="1" goto video2pmf
if "%CHOICE%"=="2" goto pmf2mp4
if /i "%CHOICE%"=="F" goto toggle_fit
if /i "%CHOICE%"=="X" exit /b 0
goto menu

:toggle_fit
if /i "%FIT%"=="crop" (set "FIT=letterbox") else (set "FIT=crop")
goto menu

:check_tools
set "MISSING="
exit /b 0

:set_vf
if /i "%FIT%"=="crop" set "VF=scale=480:272:force_original_aspect_ratio=increase,crop=480:272,fps=30000/1001,format=yuv420p"
if /i not "%FIT%"=="crop" set "VF=scale=480:272:force_original_aspect_ratio=decrease,pad=480:272:(ow-iw)/2:(oh-ih)/2:black,fps=30000/1001,format=yuv420p"
if /i "%FIT%"=="crop" set "MASKFIT=scale=480:272:force_original_aspect_ratio=increase,crop=480:272"
if /i not "%FIT%"=="crop" set "MASKFIT=scale=480:272:force_original_aspect_ratio=decrease,pad=480:272:(ow-iw)/2:(oh-ih)/2:black"
exit /b 0

:ensure_dirs
md input\video 2>nul
md input\pmf 2>nul
md output\pmf 2>nul
md output\mp4 2>nul
md output\transparency 2>nul
md obj 2>nul
exit /b 0

rem ==========================================
rem Option 1: video -> PMF
rem ==========================================

:video2pmf
dir /b input\video\*.mp4 input\video\*.avi input\video\*.webm >nul 2>&1
if errorlevel 1 (
    echo No mp4, avi or webm files in input\video\
    pause
    goto menu
)
for %%f in (input\video\*.mp4 input\video\*.avi input\video\*.webm) do call :convert_video "%%~f"
echo.
echo Done.
pause
goto menu

:convert_video
set "SRC=%~1"
set "NAME=%~n1"
set "EXT=%~x1"
set "JOB=obj\%NAME%"
set "VSRC=%SRC%"
set "WEBM_MP4="
set "WEBM_FAIL="
call :set_vf
md "%JOB%" 2>nul
if exist "%JOB%\audio.wav" del "%JOB%\audio.wav"
echo.
echo --- %NAME%%EXT%

if /i "%EXT%"==".webm" call :webm_prepare "%SRC%"
if defined WEBM_FAIL (
    echo   Skipped: WEBM step failed.
    exit /b 1
)
if defined WEBM_MP4 set "VSRC=%WEBM_MP4%"

rem H.264 baseline 480x272 MP4. The PSP path needs baseline, no B-frames.
rem Mask and video share this geometry: scale and pad are the same for both.
%FF% %FFFLAGS% -i "%VSRC%" -an -vf "%VF%" -c:v libx264 -profile:v baseline -level 3.0 -bf 0 -refs 1 -movflags +faststart "%JOB%\video.mp4"
if not exist "%JOB%\video.mp4" (
    echo   ERROR: video conversion failed.
    exit /b 1
)

rem OGG for the game (its own Vorbis decoder). Video-only sources just skip this.
%FF% %FFFLAGS% -i "%SRC%" -vn -map 0:a:0 -c:a libvorbis -q:a 4 "output\pmf\%NAME%.ogg" >nul 2>&1
if not exist "output\pmf\%NAME%.ogg" echo   Note: no audio exported for this file.

rem PMF packaging in pure Python: reads the MP4 and writes the PMF with the template header.
"%PY%" "%PYMUX%" "%JOB%\video.mp4" -o "output\pmf\%NAME%.pmf" -t "%TEMPLATE%"
if not exist "output\pmf\%NAME%.pmf" (
    echo   ERROR: mp4_to_pmf failed.
    exit /b 1
)
echo   [OK] output\pmf\%NAME%.pmf
exit /b 0

rem Alpha mask: first frame of the WEBM alpha, scaled and padded exactly like the video,
rem saved as raw 8-bit gray (480x272 = 130560 bytes) next to the PMF. No MKV is kept.
:webm_prepare
set "WSRC=%~1"
set "ALPHA_FILE=output\pmf\%~n1.mask"
set "WEBM_MP4=output\transparency\%~n1.mp4"
set "PROBE=%JOB%\probe.txt"
set "VPDEC=libvpx"
set "HAS_ALPHA=0"

%FF% -hide_banner -i "%WSRC%" 2> "%PROBE%"
for /f "usebackq delims=" %%l in ("%PROBE%") do call :scan_vp9 "%%l"

%FF% -hide_banner -c:v %VPDEC% -i "%WSRC%" 2> "%PROBE%"
for /f "usebackq delims=" %%l in ("%PROBE%") do call :scan_alpha "%%l"

echo   Decoder: %VPDEC%  Alpha detected: %HAS_ALPHA%

if "%HAS_ALPHA%"=="1" call :webm_mask
if defined WEBM_FAIL exit /b 0

%FF% %FFFLAGS% -c:v %VPDEC% -i "%WSRC%" -map 0:v:0 -an -vf "pad=ceil(iw/2)*2:ceil(ih/2)*2,format=yuv420p" -c:v libx264 -preset medium -crf 18 -movflags +faststart "%WEBM_MP4%"
if errorlevel 1 set "WEBM_FAIL=1"
if not exist "%WEBM_MP4%" set "WEBM_FAIL=1"
exit /b 0

:webm_mask
if exist "%ALPHA_FILE%" del "%ALPHA_FILE%"
%FF% %FFFLAGS% -c:v %VPDEC% -i "%WSRC%" -map 0:v:0 -an -vf "alphaextract,%MASKFIT%,format=gray" -frames:v 1 -f rawvideo -pix_fmt gray "%ALPHA_FILE%" >nul 2>&1
if errorlevel 1 (
    if exist "%ALPHA_FILE%" del "%ALPHA_FILE%"
    echo   ERROR: alpha mask extraction failed.
    set "WEBM_FAIL=1"
    exit /b 0
)
if not exist "%ALPHA_FILE%" (
    echo   ERROR: alpha mask was not created.
    set "WEBM_FAIL=1"
    exit /b 0
)
for %%A in ("%ALPHA_FILE%") do set "MASK_SIZE=%%~zA"
if not "%MASK_SIZE%"=="130560" (
    echo   ERROR: mask size is %MASK_SIZE% bytes, expected 130560.
    del "%ALPHA_FILE%"
    set "WEBM_FAIL=1"
    exit /b 0
)
echo   [OK] mask saved: %ALPHA_FILE%
exit /b 0

:scan_vp9
set "PL=%~1"
if not "!PL:Video: vp9=!"=="!PL!" set "VPDEC=libvpx-vp9"
exit /b 0

:scan_alpha
set "PL=%~1"
if not "!PL:yuva=!"=="!PL!" set "HAS_ALPHA=1"
exit /b 0

rem ==========================================
rem Option 2: PMF -> MP4
rem ==========================================

:pmf2mp4
dir /b input\pmf\*.pmf >nul 2>&1
if errorlevel 1 (
    echo No .pmf files in input\pmf\
    pause
    goto menu
)
for %%f in (input\pmf\*.pmf) do call :convert_pmf "%%~f"
echo.
echo Done.
pause
goto menu

:convert_pmf
set "PSRC=%~1"
set "NAME=%~n1"
set "PJOB=obj\pmf_%NAME%"
md "%PJOB%" 2>nul
if exist "%PJOB%\%NAME%.264" del "%PJOB%\%NAME%.264"
if exist "%PJOB%\%NAME%.oma" del "%PJOB%\%NAME%.oma"
echo.
echo --- %NAME%.pmf

"%PD%" "%PSRC%" -a "%PJOB%\%NAME%.oma" -v "%PJOB%\%NAME%.264" >nul 2>&1
if not exist "%PJOB%\%NAME%.264" (
    echo   ERROR: psmfdump failed.
    exit /b 1
)

if exist "%PJOB%\%NAME%.oma" goto pmf_with_audio
%FF% %FFFLAGS% -r 30000/1001 -i "%PJOB%\%NAME%.264" -c:v copy -movflags +faststart "output\mp4\%NAME%.mp4"
goto pmf_check

:pmf_with_audio
%FF% %FFFLAGS% -r 30000/1001 -i "%PJOB%\%NAME%.264" -i "%PJOB%\%NAME%.oma" -map 0:v:0 -map 1:a:0 -c:v copy -c:a aac -b:a 192k -movflags +faststart "output\mp4\%NAME%.mp4"

:pmf_check
if not exist "output\mp4\%NAME%.mp4" (
    echo   ERROR: MP4 was not created.
    exit /b 1
)
echo   [OK] output\mp4\%NAME%.mp4
exit /b 0
