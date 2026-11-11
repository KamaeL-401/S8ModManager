# Builds S8.LuaHost (with MoonSharp) into lua/ and packages the extension into out/.
$ErrorActionPreference = 'Stop'
$root = Resolve-Path "$PSScriptRoot\..\.."
$lua = Join-Path $PSScriptRoot 'lua'
if (Test-Path $lua) { Remove-Item $lua -Recurse }
dotnet build "$root\src\scripting\managed\S8.LuaHost\S8.LuaHost.csproj" -c Release -o "$lua\build" --nologo -v q
if ($LASTEXITCODE) { throw 'S8.LuaHost 빌드 실패' }
foreach ($file in 'S8.LuaHost.dll', 'S8.LuaHost.deps.json', 'MoonSharp.Interpreter.dll') { Copy-Item "$lua\build\$file" $lua }
Copy-Item "$root\third_party\moonsharp\LICENSE" "$lua\MoonSharp-LICENSE.txt"
Remove-Item "$lua\build" -Recurse
Push-Location $PSScriptRoot
try { npx --yes @vscode/vsce package --no-dependencies --allow-missing-repository --out "$root\out" }
finally { Pop-Location }
