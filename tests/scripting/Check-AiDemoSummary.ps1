$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../..'))
$output = Join-Path $root 'out/ai-summary-check'
[IO.Directory]::CreateDirectory($output) | Out-Null
$rows = @()
foreach ($month in 4..7) {
    $owners = @(1) * 51
    if ($month -ge 5) { $owners[0] = 2 }
    if ($month -eq 7) { $owners[1] = 2 }
    $rows += (@{ event = 'ai-demo-month'; date = @(198, $month); owners = $owners } | ConvertTo-Json -Compress)
}
$complete = Join-Path $output 'complete.tsv'
$missing = Join-Path $output 'missing.tsv'
[IO.File]::WriteAllLines($complete, [string[]]$rows)
[IO.File]::WriteAllLines($missing, [string[]]@($rows[0], $rows[2], $rows[3]))
$result = @(& (Join-Path $root 'tools/ai-test/Summarize-S8AiDemo.ps1') -Path $complete,$missing -StartYear 198 -StartMonth 4 -EndYear 198 -EndMonth 6)
if ($result.Count -ne 2 -or $result[0].상태 -ne '집계 완료' -or $result[0].주인변경 -ne 1 -or $result[0].소멸세력 -ne 0) {
    throw '정확한 종료 월 이후 관측을 제외하는 검사 실패'
}
if ($result[1].상태 -ne '월 관측 누락' -or $null -ne $result[1].주인변경 -or $result[1].누락월 -ne '198/5') {
    throw '중간 월 누락 검사 실패'
}
$result = & (Join-Path $root 'tools/ai-test/Summarize-S8AiDemo.ps1') -Path $complete -StartYear 198 -StartMonth 4 -EndYear 198 -EndMonth 8
if ($result.상태 -ne '월 관측 누락' -or $result.누락월 -ne '198/8') { throw '종료 월 누락 검사 실패' }
'월별 집계 행동 검사 세 가지 통과'
