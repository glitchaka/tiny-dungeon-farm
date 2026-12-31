@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
nasm -f win64 -I src/ src/main.asm -o build/game.obj
if errorlevel 1 exit /b 1
link /nologo /subsystem:windows /entry:start /machine:x64 /out:build/tiny-dungeon-farm.exe build/game.obj kernel32.lib user32.lib gdi32.lib
if errorlevel 1 exit /b 1
echo Build complete.
