[CmdletBinding()]
param(
    [string]$GameDirectory = 'C:\Program Files (x86)\Steam\steamapps\common\SAN8R'
)

$ErrorActionPreference = 'Stop'
$directory = (Resolve-Path -LiteralPath $GameDirectory).Path
$game = Get-Item -LiteralPath (Join-Path $directory 'SAN8RPK.exe')

if (!(Get-Process steam -ErrorAction SilentlyContinue)) {
    throw '스팀을 먼저 실행해 주세요.'
}
if (Get-Process SAN8RPK, SAN8R, S8R_Launcher -ErrorAction SilentlyContinue) {
    throw '열려 있는 삼국지 8 게임과 실행 창을 닫아 주세요.'
}

$start = [Diagnostics.ProcessStartInfo]::new($game.FullName)
$start.WorkingDirectory = $directory
$start.UseShellExecute = $false
$start.EnvironmentVariables['SteamAppId'] = '2288150'
$start.EnvironmentVariables['SteamGameId'] = '2288150'
$process = [Diagnostics.Process]::Start($start)
if ($process.WaitForExit(7000)) {
    throw "게임 실행 직후 종료됐습니다 ($($process.ExitCode))."
}
$process.Id
