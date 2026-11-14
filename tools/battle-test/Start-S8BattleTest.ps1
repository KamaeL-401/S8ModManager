[CmdletBinding()]
param(
    [string]$GameDirectory = 'C:\Program Files (x86)\Steam\steamapps\common\SAN8R',
    [string]$ReaDirectory = "$env:USERPROFILE\Downloads\rea",
    [string]$Config = (Join-Path $PSScriptRoot 'treatment.json')
)

$ErrorActionPreference = 'Stop'
$node = (Get-Command node -CommandType Application | Select-Object -First 1).Source
$rea = (Resolve-Path -LiteralPath $ReaDirectory).Path
$fixture = (Resolve-Path -LiteralPath $Config).Path
$gameId = & (Join-Path $PSScriptRoot 'Start-S8WithoutLauncher.ps1') -GameDirectory $GameDirectory
& $node (Join-Path $PSScriptRoot 'run-battle-test.mjs') $gameId $rea $fixture
if ($LASTEXITCODE) { exit $LASTEXITCODE }
