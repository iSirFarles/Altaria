
@echo off
cd /d "%~dp0"

set "PATH=C:\msys64\ucrt64\bin;%PATH%"

build\altaria.exe

pause
