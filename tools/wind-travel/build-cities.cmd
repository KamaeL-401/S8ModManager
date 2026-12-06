@echo off
setlocal
cd /d "%~dp0..\.."
for /f "usebackq tokens=*" %%P in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%P"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
msbuild src\mods\S8.Pungun.Cities\S8.Pungun.Cities.vcxproj /nologo /v:minimal /p:Configuration=%1 /p:Platform=x64 /p:VCToolsVersion=%VCToolsVersion%
