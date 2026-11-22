[CmdletBinding()]
param(
    # The manager's level for the run: basic, hard or extreme.
    [ValidateSet('basic', 'hard', 'extreme')][string]$Level = 'basic',
    # hid.dll's own AI patches for the run.
    [ValidateSet('on', 'off')][string]$Hid = 'off',
    [int]$Runs = 1,
    # 0 keeps the scenario's own date (inside the quiet months).
    [int]$Year = 198,
    [string]$Out = '',
    # Another scenario's number, 0 for the 195 one; the run's events list the numbers.
    [int]$Scenario = 0,
    # Months of demo play to watch instead: the game runs every force, battles included.
    [int]$Demo = 0,
    # Report every step, to find where a run stops.
    [switch]$Trace,
    # Extra lines for scripts\ai_settings.txt, such as 'value.4=15' or 'item.schemes=off'.
    [string[]]$Settings = @(),
    [string]$GameDirectory = 'C:\Program Files (x86)\Steam\steamapps\common\SAN8R',
    [string]$ReaDirectory = "$env:USERPROFILE\Downloads\rea"
)

# Measures one month of the computer forces' strategy on a fresh 195 scenario, in a
# disposable game instance, under one combination of the manager's level and
# hid.dll's AI patches. The two settings files it changes are put back at the end.
$ErrorActionPreference = 'Stop'
$node = (Get-Command node -CommandType Application | Select-Object -First 1).Source
$rea = (Resolve-Path -LiteralPath $ReaDirectory).Path
$settingsFile = Join-Path $GameDirectory 'scripts\ai_settings.txt'
$kept = Join-Path $GameDirectory 'scripts\ai_hid_choices.txt'
$hidConfig = Join-Path $GameDirectory 'S8RPK_cheat_config.json'
$latin = [Text.Encoding]::Latin1

$savedSettings = if (Test-Path -LiteralPath $settingsFile) { [IO.File]::ReadAllBytes($settingsFile) } else { $null }
$savedKept = if (Test-Path -LiteralPath $kept) { [IO.File]::ReadAllBytes($kept) } else { $null }
$savedHid = if (Test-Path -LiteralPath $hidConfig) { [IO.File]::ReadAllBytes($hidConfig) } else { $null }
$results = @()
try {
    [IO.File]::WriteAllLines($settingsFile, [string[]](@("level=$(@{ basic = 0; hard = 1; extreme = 2 }[$Level])") + $Settings))
    # The manager must not rewrite hid.dll's choices during the run.
    if ($savedKept) { Remove-Item -LiteralPath $kept }
    if ($savedHid) {
        $word = if ($Hid -eq 'on') { 'true' } else { 'false' }
        $text = [regex]::Replace($latin.GetString($savedHid), '("ai_combat_(?!legacy_)[a-z_]+"\s*:\s*)(true|false)', "`${1}$word")
        [IO.File]::WriteAllBytes($hidConfig, $latin.GetBytes($text))
    }
    for ($run = 1; $run -le $Runs; ++$run) {
        $gameId = & (Join-Path $PSScriptRoot '..\battle-test\Start-S8WithoutLauncher.ps1') -GameDirectory $GameDirectory
        try {
            # The live file shows a run's events while it is still going.
            $lines = & $node (Join-Path $PSScriptRoot 'run-ai-test.mjs') $gameId $rea $Year $(if ($Trace) { 'trace' } else { 'quiet' }) $Scenario $Demo |
                Tee-Object -FilePath $(if ($Out) { "$Out.live" } else { Join-Path $env:TEMP 's8-ai-test.live' }) -Append
        } finally {
            Stop-Process -Id $gameId -Force -ErrorAction SilentlyContinue
            Wait-Process -Id $gameId -Timeout 30 -ErrorAction SilentlyContinue
        }
        foreach ($line in $lines) {
            $line
            $results += [pscustomobject]@{ level = $Level; hid = $Hid; year = $Year; run = $run; line = $line }
        }
        Start-Sleep -Seconds 3
    }
} finally {
    if ($savedSettings) { [IO.File]::WriteAllBytes($settingsFile, $savedSettings) } else { Remove-Item -LiteralPath $settingsFile -ErrorAction SilentlyContinue }
    if ($savedKept) { [IO.File]::WriteAllBytes($kept, $savedKept) }
    if ($savedHid) { [IO.File]::WriteAllBytes($hidConfig, $savedHid) }
}
if ($Out) {
    $results | ForEach-Object { "$($_.level)`t$($_.hid)`t$($_.year)`t$($_.run)`t$($_.line)" } | Add-Content -LiteralPath $Out -Encoding utf8
}
