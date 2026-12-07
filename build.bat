@echo off
setlocal

set "RAYLIB_INCLUDE_DIR=C:\Users\johan\RayLib\raylib\src"
set "RAYLIB_LIB_DIR=C:\Users\johan\RayLib\raylib\projects\VS2022\build\raylib\bin\x64\Release"
set "GAME_INCLUDE_DIR=C:\USers\johan\code_snippets\3d_game\include"

if "%~1"=="" (
    echo Usage: %~nx0 path\to\source.cpp
    exit /b 1
)

set "SOURCE=%~f1"
set "OUTPUT=%~dpn1.exe"

if not exist "%SOURCE%" (
    echo Source file not found: "%SOURCE%"
    exit /b 1
)

cl /nologo /O2 /TP /MD /I"%RAYLIB_INCLUDE_DIR%" /I"%GAME_INCLUDE_DIR%" "%SOURCE%" "%~dp0src\game.cpp" ^
    /link /OUT:"%OUTPUT%" /LIBPATH:"%RAYLIB_LIB_DIR%" ^
    raylib.lib opengl32.lib gdi32.lib winmm.lib user32.lib shell32.lib

if errorlevel 1 exit /b %errorlevel%

"%OUTPUT%"
