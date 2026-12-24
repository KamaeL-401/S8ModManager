param(
    [ValidatePattern('^\d+\.\d+\.\d+$')][string]$EditorVersion = '1.0.0',
    [switch]$SkipIce
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$payload = Join-Path $root 'out\PungunEditor'
foreach ($project in 'PungunEditor','PungunAgent') {
    dotnet publish (Join-Path $root "src\$project\$project.csproj") -c Release -o $payload --self-contained false -p:PublishSingleFile=true -p:EnableSingleFileAnalyzer=false "-p:Version=$EditorVersion"
    if ($LASTEXITCODE -ne 0) { throw "Failed to publish $project" }
}
$manual = '풍운 에디터 사용법.md'
Copy-Item -LiteralPath (Join-Path $root 'src\PungunEditor\README.md') -Destination (Join-Path $payload $manual)
dotnet build (Join-Path $PSScriptRoot 'PungunEditor.wixproj') -c Release -p:Platform=x64 "-p:EditorVersion=$EditorVersion" "-p:SuppressValidation=$($SkipIce.IsPresent)" -o (Join-Path $root 'out\editor-msi')
if ($LASTEXITCODE -ne 0) { throw 'Failed to package PungunEditor' }
