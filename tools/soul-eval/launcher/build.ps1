$ErrorActionPreference = 'Stop'
$output = Join-Path $PSScriptRoot '../../../out/release/soul-server'
[void](New-Item -ItemType Directory -Force -Path $output)
$compiler = Join-Path $env:WINDIR 'Microsoft.NET/Framework64/v4.0.30319/csc.exe'
$exe = Join-Path $output 'PungunSoulServer.exe'
& $compiler /nologo /codepage:65001 /optimize+ /platform:x64 /target:winexe "/out:$exe" `
    /reference:System.Windows.Forms.dll,System.Drawing.dll,System.Net.Http.dll,System.Web.Extensions.dll,System.IO.Compression.FileSystem.dll `
    (Join-Path $PSScriptRoot 'Launcher.cs') (Join-Path $PSScriptRoot 'ServerFiles.cs')
if ($LASTEXITCODE) { throw 'Launcher build failed.' }
Compress-Archive -LiteralPath $exe -DestinationPath (Join-Path $output 'PungunSoulServer-Windows-x64.zip') -Force
