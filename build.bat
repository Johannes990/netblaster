@echo off
setlocal

set "RAYLIB_INCLUDE_DIR=%RAYLIB_PATH%\include"
set "RAYLIB_LIB_DIR=%RAYLIB_PATH%\lib"
set "GAME_INCLUDE_DIR=C:\Users\johan\code_snippets\3d_game\include"
set "GAME_INCLUDE_DIR2=X:\projects\netblaster\include"

set "OUTPUT=%~dpn1.exe"

set EXTRA_DEFINES=/DPERF_MEASURE

set COMPILER_FLAGS=/nologo /O2 /GL /TP /MD /fp:fast /arch:AVX2

cl %COMPILER_FLAGS% /I"%RAYLIB_INCLUDE_DIR%" /I"%GAME_INCLUDE_DIR%" %EXTRA_DEFINES% ^
    "%~dp0src\main.cpp" "%~dp0src\game.cpp" "%~dp0src\net.cpp" "%~dp0src\utils.cpp" ^
    "%~dp0src\bullets.cpp" "%~dp0src\game_camera.cpp" "%~dp0src\player.cpp" "%~dp0src\overlay.cpp" ^
    /link /LTCG /OUT:"%OUTPUT%" /LIBPATH:"%RAYLIB_LIB_DIR%" ^
    raylib.lib opengl32.lib gdi32.lib winmm.lib user32.lib shell32.lib

if errorlevel 1 exit /b %errorlevel%

"%OUTPUT%"
