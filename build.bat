@echo off

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

mkdir .\build
pushd .\build

cl.exe -Zi ..\code\win32_handmade.cpp user32.lib gdi32.lib

popd
