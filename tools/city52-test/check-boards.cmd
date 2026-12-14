@echo off
setlocal
cd /d "%~dp0..\.."
for /f "usebackq tokens=*" %%P in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%P"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
if not exist out\city52 mkdir out\city52
cl /nologo /utf-8 /std:c++20 /EHsc /O2 /MT /Foout\city52\check-boards.obj tools\city52-test\check-boards.cpp /Feout\city52\check-boards.exe
if errorlevel 1 exit /b 1
out\city52\check-boards.exe src\mods\S8.Pungun.Cities out\spy-check\game-image.bin
exit /b %errorlevel%
