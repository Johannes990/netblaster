@echo off
setlocal

set "RAYLIB_INCLUDE_DIR=C:\Users\johan\RayLib\raylib\src"
set "RAYLIB_LIB_DIR=C:\Users\johan\RayLib\raylib\projects\VS2022\build\raylib\bin\x64\Release"
set "GAME_INCLUDE_DIR=C:\USers\johan\code_snippets\3d_game\include"

set "OUTPUT=%~dpn1.exe"

set EXTRA_DEFINES=/DPERF_MEASURE

cl /nologo /O2 /TP /MD /I"%RAYLIB_INCLUDE_DIR%" /I"%GAME_INCLUDE_DIR%" %EXTRA_DEFINES% ^
    "%~dp0src\main.cpp" "%~dp0src\game.cpp" "%~dp0src\net.cpp" "%~dp0src\utils.cpp" "%~dp0src\bullets.cpp" "%~dp0src\game_camera.cpp" ^
    /link /OUT:"%OUTPUT%" /LIBPATH:"%RAYLIB_LIB_DIR%" ^
    raylib.lib opengl32.lib gdi32.lib winmm.lib user32.lib shell32.lib

if errorlevel 1 exit /b %errorlevel%

"%OUTPUT%"
