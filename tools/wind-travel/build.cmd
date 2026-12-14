@echo off
setlocal
cd /d "%~dp0..\.."
for /f "usebackq tokens=*" %%P in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%P"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
set T=src\mods\S8.Pungun.Travel
set C=src\mods\S8.Pungun.Cities
set O=out\wind-travel
if not exist "%O%" mkdir "%O%"
set flags=/nologo /utf-8 /std:c++20 /EHsc /O2 /W4 /MT /DUNICODE /D_UNICODE /Fo%O%\
cl %flags% /LD %T%\view.cpp %T%\entry.cpp %C%\mid_hook.cpp %C%\city_expansion.cpp /Fe%O%\S8.Pungun.Travel.dll user32.lib

