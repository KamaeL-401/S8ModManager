@echo off
setlocal
cd /d "%~dp0..\.."
for /f "usebackq tokens=*" %%P in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%P"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
set O=out\wind-travel\wind67
set OBJ=out\obj\S8.Pungun.Cities\x64\Release
set C=src\mods\S8.Pungun.Cities
python -c "import zlib,pathlib as p; d=zlib.decompress(p.Path('out/scheme-battle-test/game/0010_PK/fixdata.bin').read_bytes()[20:]); p.Path(r'%O%/neighbours.bin').write_bytes(b''.join(d[k:k+6] for k in range(136980,136980+51*29,29)))"
if errorlevel 1 exit /b 1
cl /nologo /utf-8 /std:c++20 /EHsc /Gy /O2 /MT /Ithird_party\minhook\include /Fo%O%\check.obj tools\wind-travel\check-wind67.cpp /Fe%O%\check.exe /link /OPT:REF %OBJ%\mid_hook.obj %OBJ%\city_expansion.obj %OBJ%\hook.obj %OBJ%\trampoline.obj %OBJ%\buffer.obj %OBJ%\hde64.obj
if errorlevel 1 exit /b 1
%O%\check.exe %C% %O%\neighbours.bin %O%\travel\roads.bin
exit /b %errorlevel%
