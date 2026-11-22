[CmdletBinding()]
param(
    [Parameter(Mandatory)][string[]]$Path,
    [int]$StartYear = 198,
    [ValidateRange(1, 12)][int]$StartMonth = 4,
    [int]$EndYear = 199,
    [ValidateRange(1, 12)][int]$EndMonth = 2
)

$ErrorActionPreference = 'Stop'
$start = $StartYear * 12 + $StartMonth
$end = $EndYear * 12 + $EndMonth
if ($end -le $start) { throw '종료 월은 시작 월보다 뒤여야 합니다.' }

foreach ($file in Get-Item -Path $Path) {
    $snapshots = @{}
    foreach ($line in [IO.File]::ReadLines($file.FullName)) {
        $at = $line.IndexOf('{')
        if ($at -lt 0) { continue }
        $event = $line.Substring($at) | ConvertFrom-Json
        if ($event.event -ne 'ai-demo-month') { continue }
        if ($event.date.Count -ne 2 -or $event.owners.Count -ne 51) {
            throw "도시 관측 형식이 다릅니다: $($file.Name)"
        }
        $month = [int]$event.date[0] * 12 + [int]$event.date[1]
        if ($month -ge $start -and $month -le $end) { $snapshots[$month] = $event }
    }
    $missing = @($start..$end | Where-Object { -not $snapshots.ContainsKey($_) })
    if ($missing.Count) {
        [pscustomobject]@{
            파일 = $file.Name; 상태 = '월 관측 누락'; 시작 = "$StartYear/$StartMonth"; 종료 = "$EndYear/$EndMonth"
            주인변경 = $null; 소멸세력 = $null
            누락월 = ($missing | ForEach-Object { '{0}/{1}' -f [Math]::Floor(($_ - 1) / 12), (($_ - 1) % 12 + 1) }) -join ', '
        }
        continue
    }
    $moves = 0
    $previous = $snapshots[$start].owners
    foreach ($month in ($start + 1)..$end) {
        $current = $snapshots[$month].owners
        for ($city = 0; $city -lt 51; ++$city) {
            if ($previous[$city] -ne $current[$city]) { ++$moves }
        }
        $previous = $current
    }
    $initial = @($snapshots[$start].owners | Where-Object { $_ -ne 0 } | Sort-Object -Unique)
    $remaining = @($snapshots[$end].owners | Where-Object { $_ -ne 0 } | Sort-Object -Unique)
    [pscustomobject]@{
        파일 = $file.Name; 상태 = '집계 완료'; 시작 = "$StartYear/$StartMonth"; 종료 = "$EndYear/$EndMonth"
        주인변경 = $moves; 소멸세력 = @($initial | Where-Object { $_ -notin $remaining }).Count; 누락월 = ''
    }
}
